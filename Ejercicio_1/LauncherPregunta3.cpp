#include "LauncherPregunta3.h"

#include <conio.h>

#include "GameData.h"
#include "SaveManager.h"
#include "Pregunta3.h"

using namespace Pregunta3Data;

LauncherPregunta3::LauncherPregunta3(ConsoleHandler* consoleData)
{
	this->consoleData = consoleData;
}

LauncherPregunta3::~LauncherPregunta3()
{
}

void LauncherPregunta3::Init()
{
	Vector2<int> center = consoleData->GetConsoleCenterV2();

	selectThemePos.x = center.x - (static_cast<int>(selectTheme.length()) / 2);
	selectThemePos.y = 6;

	questionPos.x = 2;
	questionPos.y = 2;

	optionsPos.clear();

	for (int i = 0; i < 5; i++)
	{
		optionsPos.push_back(Vector2<int>(4, 9 + i * 3));
	}

	exitPos.x = 2;
	exitPos.y = consoleData->consoleHeight - 3;

	totalAcertedQntyPos.x = center.x - (static_cast<int>(totalAcertedQnty.length()) / 2);
	totalAcertedQntyPos.y = center.y;

	wellDonePos.x = center.x - (static_cast<int>(wellDone.length()) / 2);
	wellDonePos.y = center.y;

	wrongAnswerPos.x = center.x - (static_cast<int>(wrongAnswer.length()) / 2);
	wrongAnswerPos.y = center.y;

	nextAnswerPos.x = center.x - (static_cast<int>(nextAnswer.length()) / 2);
	nextAnswerPos.y = center.y;

	SelectTheme();
}

void LauncherPregunta3::ShowThemes()
{
	consoleData->ClearConsole();

	Vector2<int> center = consoleData->GetConsoleCenterV2();

	consoleData->PrintText(selectTheme, selectThemePos);

	for (int i = 0; i < static_cast<int>(themes.size()); i++)
	{
		string option = to_string(i + 1) + "- " + themes[i].name;
		consoleData->PrintText(option, Vector2<int>(center.x - 7, 10 + i * 3));
	}

	consoleData->PrintText(exitText, Vector2<int>(center.x - 7, 10 + static_cast<int>(themes.size()) * 3));
}

void LauncherPregunta3::SelectTheme()
{
	ShowThemes();

	int themeIndex = -1;

	do
	{
		char input = _getch();

		if (input == 27)
		{
			return;
		}

		if (input >= '1' && input < '1' + static_cast<int>(themes.size()))
		{
			themeIndex = input - '1';
		}

	} while (themeIndex < 0);

	string filePath = SaveManager::GetThemeFilePath(themes[themeIndex].folder);
	string errorMessage;

	if (!SaveManager::LoadQuestionsPack(pack, filePath, errorMessage))
	{
		ShowLoadError(filePath, errorMessage);
		return;
	}

	Pregunta3 pregunta3(consoleData, pack);
	pregunta3.PlayGame();

	consoleData->ClearConsole();
}

void LauncherPregunta3::ShowLoadError(const string& filePath, const string& errorMessage)
{
	consoleData->ClearConsole();

	SetConsoleTextAttribute(consoleData->hwnd, Color::red);
	consoleData->PrintText(loadError, Vector2<int>(3, 10));

	SetConsoleTextAttribute(consoleData->hwnd, Color::white);
	int lines = consoleData->PrintWrappedText(errorMessage, Vector2<int>(3, 12), consoleData->consoleWide - 6);
	consoleData->PrintWrappedText(filePath, Vector2<int>(3, 13 + lines), consoleData->consoleWide - 6);

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(pressAnyKey, Vector2<int>(3, 20));

	consoleData->WaitForKey();
}
