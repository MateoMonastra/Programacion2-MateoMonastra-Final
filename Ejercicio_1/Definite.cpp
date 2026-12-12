#include "Definite.h"

#include <conio.h>
#include <chrono>
#include <thread>
#include <algorithm>
#include <sstream>
#include <cctype>

using namespace DefiniteData;
using namespace utility::conversions;

static const utility::string_t WORD_API_HOST = U("https://random-word-api.herokuapp.com");
static const utility::string_t DEFINITION_API_HOST = U("https://api.dictionaryapi.dev");
static const utility::string_t TRANSLATION_API_HOST = U("https://api.mymemory.translated.net");

static http_client_config MakeClientConfig()
{
	http_client_config config;
	config.set_timeout(chrono::seconds(10));
	return config;
}

Definite::Definite(ConsoleHandler* consoleData, int rounds)
{
	this->consoleData = consoleData;
	this->rounds = max(rounds, 1);
	language = languages[0];
}

Definite::~Definite()
{
	cancelRequested = true;

	for (auto& future : loadFutures)
	{
		if (future.valid())
		{
			future.wait();
		}
	}
}

void Definite::StartGame()
{
	if (!SelectLanguage())
	{
		return;
	}

	LoadDefinitions();

	bool completed = ShowLoadingAnimation();

	for (auto& future : loadFutures)
	{
		future.get();
	}

	loadFutures.clear();

	if (!completed)
	{
		return;
	}

	words.erase(remove_if(words.begin(), words.end(), [](const WordData& data) { return !data.loaded; }), words.end());

	if (words.empty())
	{
		string message = connectionError;

		lock_guard<mutex> lock(errorMutex);

		if (!lastError.empty())
		{
			message += " (" + lastError + ")";
		}

		ShowMessageAndWait(message);
		return;
	}

	if (static_cast<int>(words.size()) < rounds)
	{
		ShowMessageAndWait(partialLoad);
	}

	GameLoop();

	ShowResults(static_cast<int>(words.size()));
}

bool Definite::SelectLanguage()
{
	consoleData->ClearConsole();

	Vector2<int> center = consoleData->GetConsoleCenterV2();

	consoleData->PrintText(selectLanguage, Vector2<int>(center.x - static_cast<int>(selectLanguage.length()) / 2, 6));

	for (int i = 0; i < static_cast<int>(languages.size()); i++)
	{
		consoleData->PrintText(to_string(i + 1) + "- " + languages[i].name, Vector2<int>(center.x - 6, 10 + i * 2));
	}

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(exitText, Vector2<int>(center.x - 6, 11 + static_cast<int>(languages.size()) * 2));

	while (true)
	{
		char input = _getch();

		if (input == 27)
		{
			return false;
		}

		int index = input - '1';

		if (index >= 0 && index < static_cast<int>(languages.size()))
		{
			language = languages[index];
			return true;
		}
	}
}

void Definite::LoadDefinitions()
{
	words.clear();
	words.resize(rounds);

	loadedCount = 0;
	finishedCount = 0;
	cancelRequested = false;

	for (int i = 0; i < rounds; i++)
	{
		WordData* wordData = &words[i];

		loadFutures.push_back(async(launch::async, [this, wordData]
			{
				FetchWordAndDefinition(*wordData);
				finishedCount++;
			}));
	}
}

void Definite::FetchWordAndDefinition(WordData& wordData)
{
	for (int attempt = 0; attempt < maxAttemptsPerWord && !cancelRequested; attempt++)
	{
		try
		{
			string word = GetRandomWord();

			if (word.empty())
			{
				continue;
			}

			string definition = GetDefinition(word);

			if (definition.empty())
			{
				continue;
			}

			if (language.code != "en")
			{
				word = Translate(word);
				definition = Translate(definition);

				if (word.empty() || definition.empty())
				{
					continue;
				}
			}

			wordData.word = word;
			wordData.definition = MaskWord(definition, word);
			wordData.loaded = true;
			loadedCount++;
			return;
		}
		catch (const exception& e)
		{
			SetLastError(e.what());
			this_thread::sleep_for(chrono::milliseconds(500));
		}
	}
}

string Definite::GetRandomWord()
{
	http_client client(WORD_API_HOST, MakeClientConfig());
	uri_builder builder(U("/word"));

	http_response response = client.request(methods::GET, builder.to_string()).get();

	if (response.status_code() != status_codes::OK)
	{
		SetLastError("random-word-api: HTTP " + to_string(response.status_code()));
		return "";
	}

	json::value body = response.extract_json(true).get();

	if (!body.is_array() || body.as_array().size() == 0 || !body.as_array()[0].is_string())
	{
		return "";
	}

	string word = to_utf8string(body.as_array()[0].as_string());

	bool onlyLetters = !word.empty() && all_of(word.begin(), word.end(), [](unsigned char c) { return isalpha(c) != 0; });

	return onlyLetters ? word : "";
}

string Definite::GetDefinition(const string& word)
{
	http_client client(DEFINITION_API_HOST, MakeClientConfig());
	uri_builder builder(U("/api/v2/entries/en/"));
	builder.append_path(to_string_t(word));

	http_response response = client.request(methods::GET, builder.to_string()).get();

	if (response.status_code() == status_codes::NotFound)
	{
		return "";
	}

	if (response.status_code() != status_codes::OK)
	{
		SetLastError("dictionaryapi: HTTP " + to_string(response.status_code()));
		return "";
	}

	json::value body = response.extract_json(true).get();

	if (!body.is_array())
	{
		return "";
	}

	for (auto& entry : body.as_array())
	{
		if (!entry.has_array_field(U("meanings")))
		{
			continue;
		}

		for (auto& meaning : entry.at(U("meanings")).as_array())
		{
			if (!meaning.has_array_field(U("definitions")))
			{
				continue;
			}

			for (auto& definition : meaning.at(U("definitions")).as_array())
			{
				if (definition.has_string_field(U("definition")))
				{
					return to_utf8string(definition.at(U("definition")).as_string());
				}
			}
		}
	}

	return "";
}

string Definite::Translate(const string& text)
{
	http_client client(TRANSLATION_API_HOST, MakeClientConfig());
	uri_builder builder(U("/get"));
	builder.append_query(U("q"), to_string_t(text));
	builder.append_query(U("langpair"), U("en|") + to_string_t(language.code));

	http_response response = client.request(methods::GET, builder.to_string()).get();

	if (response.status_code() != status_codes::OK)
	{
		SetLastError("mymemory: HTTP " + to_string(response.status_code()));
		return "";
	}

	json::value body = response.extract_json(true).get();

	if (!body.has_object_field(U("responseData")) || !body.at(U("responseData")).has_string_field(U("translatedText")))
	{
		return "";
	}

	string translated = to_utf8string(body.at(U("responseData")).at(U("translatedText")).as_string());

	if (translated.find("MYMEMORY WARNING") != string::npos)
	{
		SetLastError("mymemory: cuota diaria agotada");
		return "";
	}

	return translated;
}

void Definite::SetLastError(const string& error)
{
	lock_guard<mutex> lock(errorMutex);
	lastError = error;
}

bool Definite::ShowLoadingAnimation()
{
	const char animation[] = "|/-\\";
	int frame = 0;

	consoleData->ClearConsole();

	Vector2<int> center = consoleData->GetConsoleCenterV2();
	Vector2<int> textPos(center.x - 12, center.y);

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(cancelHint, Vector2<int>(2, consoleData->consoleHeight - 3));
	SetConsoleTextAttribute(consoleData->hwnd, Color::white);

	while (finishedCount < rounds)
	{
		if (_kbhit() && _getch() == 27)
		{
			cancelRequested = true;
		}

		string text = cancelRequested ? cancelling :
			loading + animation[frame++ % 4] + "  " + to_string(loadedCount.load()) + "/" + to_string(rounds);

		consoleData->PrintText(text, textPos);

		this_thread::sleep_for(chrono::milliseconds(120));
	}

	return !cancelRequested;
}

void Definite::GameLoop()
{
	int total = static_cast<int>(words.size());

	for (int i = 0; i < total; i++)
	{
		ShowDefinition(words[i], i + 1, total);
		CheckCorrectAnswer(words[i].word);
	}
}

void Definite::ShowDefinition(const WordData& wordData, int number, int total)
{
	consoleData->ClearConsole();

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(definitionTitle + to_string(number) + "/" + to_string(total) + " - " + language.name, Vector2<int>(3, 3));

	SetConsoleTextAttribute(consoleData->hwnd, Color::yellow);
	consoleData->PrintWrappedText(wordData.definition, Vector2<int>(3, 6), consoleData->consoleWide - 6);

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(answerHint, Vector2<int>(3, consoleData->consoleHeight - 6));

	if (TestData::enableAnswerKey)
	{
		consoleData->PrintText(TestData::answerKeyHint, Vector2<int>(3, consoleData->consoleHeight - 3));
	}

	SetConsoleTextAttribute(consoleData->hwnd, Color::white);
	consoleData->PrintText(answerText, Vector2<int>(3, consoleData->consoleHeight - 8));
	consoleData->SetCursorAfter(Vector2<int>(3, consoleData->consoleHeight - 8), answerText);
}

void Definite::CheckCorrectAnswer(const string& word)
{
	CONSOLE_CURSOR_INFO cursor{};
	GetConsoleCursorInfo(consoleData->hwnd, &cursor);
	cursor.bVisible = TRUE;
	SetConsoleCursorInfo(consoleData->hwnd, &cursor);

	string answer = consoleData->ReadLineUtf8();

	Vector2<int> answerPos(3, consoleData->consoleHeight - 8);

	while (TestData::enableAnswerKey && answer.size() == 1 &&
		tolower(static_cast<unsigned char>(answer[0])) == TestData::answerKey)
	{
		SetConsoleTextAttribute(consoleData->hwnd, Color::green);
		consoleData->PrintText(DefiniteData::testAnswer + word, Vector2<int>(3, consoleData->consoleHeight - 5));
		SetConsoleTextAttribute(consoleData->hwnd, Color::white);

		consoleData->ClearInput(answerText, answerPos, answer);
		answer = consoleData->ReadLineUtf8();
	}

	cursor.bVisible = FALSE;
	SetConsoleCursorInfo(consoleData->hwnd, &cursor);

	consoleData->ClearConsole();

	if (!Normalize(answer).empty() && Normalize(answer) == Normalize(word))
	{
		SetConsoleTextAttribute(consoleData->hwnd, Color::green);
		consoleData->PrintCenteredText(correct);
		score++;
	}
	else
	{
		SetConsoleTextAttribute(consoleData->hwnd, Color::red);
		consoleData->PrintCenteredText(incorrect);

		SetConsoleTextAttribute(consoleData->hwnd, Color::white);
		consoleData->PrintCenteredText(word, 0, 2);
	}

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);

	Sleep(2000);
}

void Definite::ShowResults(int total)
{
	consoleData->ClearConsole();

	consoleData->PrintCenteredText(gameFinished);
	consoleData->PrintCenteredText(scoreText + to_string(score) + " / " + to_string(total), 0, 2);

	Sleep(3000);
}

void Definite::ShowMessageAndWait(const string& message)
{
	consoleData->ClearConsole();

	consoleData->PrintWrappedText(message, Vector2<int>(3, 12), consoleData->consoleWide - 6);
	consoleData->PrintText(pressAnyKey, Vector2<int>(3, 20));

	consoleData->WaitForKey();
}

static string RemoveAccent(unsigned int codePoint)
{
	static const char* latin1 =
		"aaaaaaaceeeeiiiidnooooo ouuuuyts"
		"aaaaaaaceeeeiiiidnooooo ouuuuyty";

	if (codePoint >= 0xC0 && codePoint <= 0xFF)
	{
		char base = latin1[codePoint - 0xC0];
		return base == ' ' ? "" : string(1, base);
	}

	return "";
}

string Definite::Normalize(const string& text)
{
	string plain;

	for (size_t i = 0; i < text.size(); i++)
	{
		unsigned char c = static_cast<unsigned char>(text[i]);

		if (c < 0x80)
		{
			plain += (isalnum(c) ? static_cast<char>(tolower(c)) : ' ');
		}
		else if ((c & 0xE0) == 0xC0 && i + 1 < text.size())
		{
			unsigned int codePoint = ((c & 0x1F) << 6) | (static_cast<unsigned char>(text[i + 1]) & 0x3F);
			plain += RemoveAccent(codePoint);
			i++;
		}
	}

	istringstream stream(plain);
	vector<string> parts;
	string part;

	while (stream >> part)
	{
		parts.push_back(part);
	}

	static const vector<string> articles =
	{
		"the", "a", "an", "to",
		"el", "la", "los", "las", "un", "una",
		"le", "les", "l", "une", "des",
		"il", "lo", "gli", "uno",
		"o", "os", "as", "um", "uma",
		"der", "die", "das", "ein", "eine",
	};

	if (parts.size() > 1 && find(articles.begin(), articles.end(), parts[0]) != articles.end())
	{
		parts.erase(parts.begin());
	}

	string result;

	for (const auto& p : parts)
	{
		if (!result.empty())
		{
			result += ' ';
		}

		result += p;
	}

	return result;
}

string Definite::MaskWord(const string& definition, const string& word)
{
	if (word.size() < 3)
	{
		return definition;
	}

	auto toLower = [](string s)
		{
			transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
			return s;
		};

	string lowerDefinition = toLower(definition);
	string lowerWord = toLower(word);
	string result = definition;

	size_t position = lowerDefinition.find(lowerWord);

	while (position != string::npos)
	{
		result.replace(position, word.size(), string(word.size(), '_'));
		position = lowerDefinition.find(lowerWord, position + word.size());
	}

	return result;
}
