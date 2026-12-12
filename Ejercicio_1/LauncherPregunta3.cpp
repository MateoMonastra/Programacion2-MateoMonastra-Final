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

	pack = SaveManager::LoadQuestionsPack();

	if (pack.empty())
	{
		return;
	}

	Pregunta3 pregunta3(consoleData, pack);
	pregunta3.PlayGame();

	consoleData->ClearConsole();
}