#include "Pregunta3.h"

#include <algorithm>
#include <string>
#include <conio.h>
#include <cctype>

#include "GameData.h"

using namespace Pregunta3Data;

Pregunta3::Pregunta3(ConsoleHandler* consoleData, const vector<Question>& questionsPack)
{
	this->consoleData = consoleData;

	pack = questionsPack;

	totalAcerted = 0;
	questionsAsked = 0;
	correctOption = 0;

	generator.seed(random_device{}());
}

Pregunta3::~Pregunta3()
{
}

void Pregunta3::PlayGame()
{
	shuffle(pack.begin(), pack.end(), generator);

	for (int i = 0; i < static_cast<int>(pack.size()); i++)
	{
		ShowQuestion(pack[i], i + 1);

		char input = GetInput();

		if (input == 27)
		{
			break;
		}

		questionsAsked++;
		CheckCorrectAnswer(input, pack[i]);

		if (i != static_cast<int>(pack.size()) - 1)
		{
			consoleData->ClearConsole();
			consoleData->PrintText(nextAnswer, nextAnswerPos);

			Sleep(1000);
		}
	}

	ShowResults();
}

void Pregunta3::ShowQuestion(const Question& question, int number)
{
	consoleData->ClearConsole();

	ReorderOptions(question);

	int maxWidth = consoleData->consoleWide - questionPos.x - 2;

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(questionCounter + to_string(number) + "/" + to_string(pack.size()), questionPos);

	SetConsoleTextAttribute(consoleData->hwnd, Color::yellow);
	consoleData->PrintWrappedText(question.question, Vector2<int>(questionPos.x, questionPos.y + 2), maxWidth);

	SetConsoleTextAttribute(consoleData->hwnd, Color::white);

	for (int i = 0; i < static_cast<int>(options.size()); i++)
	{
		consoleData->PrintWrappedText(to_string(i + 1) + "- " + options[i], optionsPos[i], consoleData->consoleWide - optionsPos[i].x - 2);
	}

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(exitText, exitPos);

	if (TestData::enableAnswerKey)
	{
		consoleData->PrintText(TestData::answerKeyHint, Vector2<int>(exitPos.x, exitPos.y + 1));
	}
}

void Pregunta3::ReorderOptions(const Question& question)
{
	options = { question.correctOption, question.option1, question.option2, question.option3, question.option4 };

	shuffle(options.begin(), options.end(), generator);

	correctOption = static_cast<int>(find(options.begin(), options.end(), question.correctOption) - options.begin());
}

char Pregunta3::GetInput()
{
	char input;

	do
	{
		input = _getch();

		if (TestData::enableAnswerKey && tolower(static_cast<unsigned char>(input)) == TestData::answerKey)
		{
			ShowTestAnswer();
		}

	} while (input != 27 && (input < '1' || input > '0' + static_cast<int>(options.size())));

	return input;
}

void Pregunta3::ShowTestAnswer()
{
	SetConsoleTextAttribute(consoleData->hwnd, Color::green);
	consoleData->PrintText(Pregunta3Data::testAnswer + to_string(correctOption + 1) + "- " + options[correctOption], Vector2<int>(exitPos.x, exitPos.y - 2));
	SetConsoleTextAttribute(consoleData->hwnd, Color::white);
}

void Pregunta3::CheckCorrectAnswer(char input, const Question& question)
{
	consoleData->ClearConsole();

	if (input - '1' == correctOption)
	{
		SetConsoleTextAttribute(consoleData->hwnd, Color::green);
		consoleData->PrintText(wellDone, wellDonePos);
		totalAcerted++;
	}
	else
	{
		SetConsoleTextAttribute(consoleData->hwnd, Color::red);
		consoleData->PrintText(wrongAnswer, wrongAnswerPos);

		SetConsoleTextAttribute(consoleData->hwnd, Color::white);
		consoleData->PrintCenteredText(question.correctOption, 0, 2);
	}

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);

	Sleep(2500);
}

void Pregunta3::ShowResults()
{
	consoleData->ClearConsole();
	consoleData->PrintText(totalAcertedQnty + to_string(totalAcerted) + " / " + to_string(questionsAsked), totalAcertedQntyPos);

	Sleep(3000);
}
