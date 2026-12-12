#include "SaveManager.h"

#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

const string SaveManager::questionsFileName = "preguntas.dat";

bool SaveManager::SaveQuestionsPack(const vector<Question>& questionsPack, const string& filePath)
{
	fs::path path(filePath);

	if (path.has_parent_path())
	{
		fs::create_directories(path.parent_path());
	}

	ofstream outputStream(filePath, ios::out | ios::binary | ios::trunc);

	if (!outputStream.is_open())
	{
		cerr << "No se pudo crear el archivo " << filePath << endl;
		return false;
	}

	auto writeString = [&](const string& str)
		{
			size_t size = str.size();
			outputStream.write(reinterpret_cast<const char*>(&size), sizeof(size));
			outputStream.write(str.data(), size);
		};

	size_t questionCount = questionsPack.size();
	outputStream.write(reinterpret_cast<const char*>(&questionCount), sizeof(questionCount));

	for (const auto& question : questionsPack)
	{
		writeString(question.question);
		writeString(question.correctOption);
		writeString(question.option1);
		writeString(question.option2);
		writeString(question.option3);
		writeString(question.option4);
	}

	outputStream.close();
	return true;
}

bool SaveManager::LoadQuestionsPack(vector<Question>& questionsPack, const string& filePath)
{
	ifstream inputStream(filePath, ios::in | ios::binary);

	if (!inputStream.is_open())
	{
		return false;
	}

	vector<Question> loaded;

	auto readString = [&](string& str)
		{
			size_t size = 0;
			inputStream.read(reinterpret_cast<char*>(&size), sizeof(size));

			str.resize(size);

			if (size > 0)
			{
				inputStream.read(&str[0], size);
			}
		};

	size_t questionCount = 0;
	inputStream.read(reinterpret_cast<char*>(&questionCount), sizeof(questionCount));

	for (size_t i = 0; i < questionCount; ++i)
	{
		Question question;
		readString(question.question);
		readString(question.correctOption);
		readString(question.option1);
		readString(question.option2);
		readString(question.option3);
		readString(question.option4);

		loaded.push_back(question);
	}

	inputStream.close();

	questionsPack = loaded;
	return !questionsPack.empty();
}

string SaveManager::GetThemeFilePath(const string& themeFolder)
{
	return (fs::path("../Data") / themeFolder / questionsFileName).string();
}
