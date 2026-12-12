#pragma once

#include <iostream>
#include <vector>

#include "Vector2.h"

using namespace std;

namespace TestData
{
	extern bool enableAnswerKey;
	extern char answerKey;
	extern string answerKeyHint;
}

namespace SumaTestData
{
	extern bool isDecimal;
	extern string welcome;
	extern string type;
	extern string integer;
	extern string decimal;
	extern string values;
	extern string values2;
	extern string minText;
	extern string maxText;
	extern string roundsQnty;
	extern string roundLength;
	extern string delayText;
	extern string resultInputStr;
	extern string wellDone;
	extern string wrongAnswer;
	extern string nextRound;
	extern string totalAcerted;
	extern string testAnswer;
	extern string configTitle;
	extern string roundText;
	extern string numberText;
	extern string gameFinished;
	extern string exitText;

	extern Vector2<int> welcomePos;
	extern Vector2<int> typePos;
	extern Vector2<int> integerPos;
	extern Vector2<int> decimalPos;
	extern Vector2<int> valuesPos;
	extern Vector2<int> values2Pos;
	extern Vector2<int> minPos;
	extern Vector2<int> maxPos;
	extern Vector2<int> roundsQntyPos;
	extern Vector2<int> roundLengthPos;
	extern Vector2<int> delayPos;
	extern Vector2<int> resultInputPos;
	extern Vector2<int> wellDonePos;
	extern Vector2<int> wrongAnswerPos;
	extern Vector2<int> nextRoundPos;
	extern Vector2<int> totalAcertedPos;
}

namespace MainMenuData
{
	extern string option1;
	extern string option2;
	extern string option3;
	extern string exitStr;
	extern string clean;
	extern Vector2<int> option1Pos;
	extern Vector2<int> option2Pos;
	extern Vector2<int> option3Pos;
	extern Vector2<int> exitPos;
}

struct Theme
{
	string name;
	string folder;
};

namespace Pregunta3Data
{
	extern vector<Theme> themes;
	extern string loadError;
	extern string pressAnyKey;
	extern string questionCounter;

	extern string selectTheme;
	extern string dragonBallText;
	extern string narutoText;
	extern string overwatchText;
	extern string gameAwardsText;
	extern string marvelText;

	extern string exitText;
	extern string wellDone;
	extern string wrongAnswer;
	extern string nextAnswer;

	extern string totalAcertedQnty;
	extern string testAnswer;

	extern Vector2<int> selectThemePos;
	extern Vector2<int> dragonBallPos;
	extern Vector2<int> narutoPos;
	extern Vector2<int> overwatchPos;
	extern Vector2<int> gameAwardsPos;
	extern Vector2<int> marvelPos;

	extern Vector2<int> questionPos;
	extern vector<Vector2<int>> optionsPos;
	extern Vector2<int> exitPos;

	extern Vector2<int> wellDonePos;
	extern Vector2<int> wrongAnswerPos;
	extern Vector2<int> nextAnswerPos;

	extern Vector2<int> totalAcertedQntyPos;
}

struct LanguageOption
{
	string name;
	string code;
};

namespace DefiniteData
{
	extern vector<LanguageOption> languages;

	extern string selectLanguage;
	extern string exitText;
	extern string loading;
	extern string cancelHint;
	extern string cancelling;
	extern string definitionTitle;
	extern string answerText;
	extern string answerHint;
	extern string correct;
	extern string incorrect;
	extern string gameFinished;
	extern string scoreText;
	extern string connectionError;
	extern string partialLoad;
	extern string pressAnyKey;
	extern string testAnswer;
}
