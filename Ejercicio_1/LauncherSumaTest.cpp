#include "LauncherSumaTest.h"

#include <conio.h>

#include "GameData.h"

using namespace SumaTestData;

void LauncherSumaTest::Init()
{
	Vector2<int> center{};
	center.x = consoleData->GetConsoleCenter().X;
	center.y = consoleData->GetConsoleCenter().Y;

	welcomePos.x = center.x - welcome.length() / 2;
	welcomePos.y = center.y - 3;

	typePos.x = center.x - type.length() / 2;
	typePos.y = center.y;

	integerPos.x = center.x - decimal.length() / 2;
	integerPos.y = center.y + 1;

	decimalPos.x = center.x - decimal.length() / 2;
	decimalPos.y = center.y + 2;

	valuesPos.x = center.x - values.length() / 2;
	valuesPos.y = center.y;

	values2Pos.x = center.x - values2.length() / 2;
	values2Pos.y = center.y + 1;

	minPos.x = center.x - minText.length() / 2;
	minPos.y = center.y + 2;

	maxPos.x = center.x - maxText.length() / 2;
	maxPos.y = center.y + 3;

	roundsQntyPos.x = center.x - roundsQnty.length() / 2;
	roundsQntyPos.y = center.y;

	roundLengthPos.x = center.x - roundLength.length() / 2;
	roundLengthPos.y = center.y;

	delayPos.x = center.x - delayText.length() / 2;
	delayPos.y = center.y;

	resultInputPos.x = center.x - resultInputStr.length() / 2;
	resultInputPos.y = center.y;

	wellDonePos.x = center.x - wellDone.length() / 2;
	wellDonePos.y = center.y;

	wrongAnswerPos.x = center.x - wrongAnswer.length() / 2;
	wrongAnswerPos.y = center.y;

	nextRoundPos.x = center.x - nextRound.length() / 2;
	nextRoundPos.y = center.y;

	totalAcertedPos.x = center.x - totalAcerted.length() / 2;
	totalAcertedPos.y = center.y;

	SetSumaTestDifficulty();
}

void LauncherSumaTest::SetSumaTestDifficulty()
{
	consoleData->ClearConsole();

	SetConsoleTextAttribute(consoleData->hwnd, Color::yellow);
	consoleData->PrintText(welcome, welcomePos);

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(type, typePos);

	SetConsoleTextAttribute(consoleData->hwnd, Color::green);
	consoleData->PrintText(integer, integerPos);

	SetConsoleTextAttribute(consoleData->hwnd, Color::red);
	consoleData->PrintText(decimal, decimalPos);

	SetConsoleTextAttribute(consoleData->hwnd, Color::grey);
	consoleData->PrintText(exitText, Vector2<int>(2, consoleData->consoleHeight - 3));

	char input{};

	do
	{
		input = _getch();

	} while (input != '1' && input != '2' && input != 27);

	if (input == 27)
	{
		return;
	}

	isDecimal = (input == '2');

	if (isDecimal)
	{
		RunSumaTest<float>();
	}
	else
	{
		RunSumaTest<int>();
	}
}

LauncherSumaTest::LauncherSumaTest(ConsoleHandler* consoleData)
{
	this->consoleData = consoleData;
}

LauncherSumaTest::~LauncherSumaTest()
{
}
