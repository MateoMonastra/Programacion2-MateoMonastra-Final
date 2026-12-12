#ifndef SUMATEST_TPP
#define SUMATEST_TPP

#include "SumaTest.h"

#include <conio.h>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <limits>

#include "GameData.h"

using namespace SumaTestData;

template<is_numeric T>
SumaTest<T>::SumaTest(ConsoleHandler* consoleData) : SumaTest(consoleData, SumaTestConfig<T>())
{
}

template<is_numeric T>
SumaTest<T>::SumaTest(ConsoleHandler* consoleData, const SumaTestConfig<T>& config)
{
	this->consoleData = consoleData;
	totalWins = 0;
	result = 0;
	generator.seed(random_device{}());

	SetConfig(config);
}

template<is_numeric T>
SumaTest<T>::~SumaTest()
{
}

template<is_numeric T>
void SumaTest<T>::SetConfig(const SumaTestConfig<T>& newConfig)
{
	SetRounds(newConfig.totalRounds);
	SetNumbersPerRound(newConfig.numbersPerRound);
	SetRange(newConfig.minVal, newConfig.maxVal);
	SetDelay(newConfig.delay);
}

template<is_numeric T>
void SumaTest<T>::SetRounds(int rounds)
{
	config.totalRounds = max(rounds, minRounds);
}

template<is_numeric T>
void SumaTest<T>::SetNumbersPerRound(int numbers)
{
	config.numbersPerRound = max(numbers, minNumbersPerRound);
}

template<is_numeric T>
void SumaTest<T>::SetRange(T min, T max)
{
	config.minVal = RoundTwoDecimals(min < 0 ? -min : min);
	config.maxVal = RoundTwoDecimals(max < 0 ? -max : max);

	if (config.maxVal < config.minVal)
	{
		swap(config.minVal, config.maxVal);
	}
}

template<is_numeric T>
void SumaTest<T>::SetDelay(float seconds)
{
	config.delay = max(seconds, minDelay);
}

template<is_numeric T>
const SumaTestConfig<T>& SumaTest<T>::GetConfig() const
{
	return config;
}

template<is_numeric T>
int SumaTest<T>::GetTotalWins() const
{
	return totalWins;
}

template<is_numeric T>
void SumaTest<T>::AskConfigToPlayer()
{
	T minInput;
	T maxInput;

	consoleData->ClearConsole();

	consoleData->PrintText(values, valuesPos);
	consoleData->PrintText(values2, values2Pos);
	consoleData->PrintText(minText, minPos);
	minInput = CheckValidInput(0, minText, minPos);

	consoleData->PrintText(maxText, maxPos);
	maxInput = CheckValidInput(static_cast<T>(minRange + minInput), maxText, maxPos);

	SetRange(minInput, maxInput);

	consoleData->ClearConsole();

	consoleData->PrintText(roundsQnty, roundsQntyPos);
	SetRounds(GetInteger(minRounds, roundsQnty, roundsQntyPos));

	consoleData->ClearConsole();

	consoleData->PrintText(roundLength, roundLengthPos);
	SetNumbersPerRound(GetInteger(minNumbersPerRound, roundLength, roundLengthPos));

	consoleData->ClearConsole();

	consoleData->PrintText(delayText, delayPos);
	SetDelay(GetFloat(minDelay, delayText, delayPos));

	consoleData->ClearConsole();
}

template<is_numeric T>
void SumaTest<T>::Init()
{
	AskConfigToPlayer();
	Play();
}

template<is_numeric T>
void SumaTest<T>::Play()
{
	totalWins = 0;
	PlayGame();
}

template<is_numeric T>
T SumaTest<T>::RandomMagnitude()
{
	if constexpr (floating_point<T>)
	{
		long long minCents = llround(config.minVal * 100);
		long long maxCents = llround(config.maxVal * 100);
		uniform_int_distribution<long long> distribution(minCents, maxCents);

		return static_cast<T>(distribution(generator)) / static_cast<T>(100);
	}
	else
	{
		uniform_int_distribution<long long> distribution(config.minVal, config.maxVal);

		return static_cast<T>(distribution(generator));
	}
}

template<is_numeric T>
void SumaTest<T>::InstanceNewValue()
{
	T temp = RandomMagnitude();

	bernoulli_distribution isNegative(0.5);

	if (isNegative(generator) && result - temp >= 0)
	{
		temp = -temp;
	}

	result = RoundTwoDecimals(result + temp);

	consoleData->ClearConsole();
	Sleep(blankTimeMs);

	consoleData->PrintCenteredText(FormatValue(temp, true));

	Sleep(InMilliseconds(config.delay));
}

template<is_numeric T>
void SumaTest<T>::PlayGame()
{
	for (int i = 0; i < config.totalRounds; i++)
	{
		result = 0;

		for (int j = 0; j < config.numbersPerRound; j++)
		{
			InstanceNewValue();
		}

		GetUserResult();

		consoleData->ClearConsole();

		if (i == config.totalRounds - 1)
		{
			ShowResults();
		}
		else
		{
			consoleData->PrintText(nextRound, nextRoundPos);
			Sleep(1500);
		}
	}
}

template<is_numeric T>
void SumaTest<T>::GetUserResult()
{
	consoleData->ClearConsole();

	T userResult;

	consoleData->PrintText(resultInputStr, resultInputPos);

	if (TestData::enableAnswerKey)
	{
		consoleData->PrintText(TestData::answerKeyHint, Vector2<int>(2, consoleData->consoleHeight - 3));
	}

	answerKeyActive = true;
	userResult = CheckValidInput(numeric_limits<T>::lowest(), resultInputStr, resultInputPos);
	answerKeyActive = false;

	consoleData->ClearConsole();

	if (AreEqual(userResult, result))
	{
		totalWins++;

		consoleData->PrintText(wellDone, wellDonePos);
	}
	else
	{
		consoleData->PrintText(wrongAnswer, wrongAnswerPos);
		cout << FormatValue(result, false);
	}

	Sleep(1500);
}

template<is_numeric T>
void SumaTest<T>::ShowResults()
{
	consoleData->ClearConsole();

	consoleData->PrintCenteredText(totalAcerted + to_string(totalWins) + " / " + to_string(config.totalRounds));

	Sleep(3000);
}

template<is_numeric T>
string SumaTest<T>::FormatValue(T value, bool showSign)
{
	ostringstream stream;

	if (showSign)
	{
		stream << showpos;
	}

	if constexpr (floating_point<T>)
	{
		stream << fixed << setprecision(2);
	}

	stream << value;

	return stream.str();
}

template<is_numeric T>
T SumaTest<T>::RoundTwoDecimals(T number)
{
	if constexpr (floating_point<T>)
	{
		return static_cast<T>(round(number * 100.0) / 100.0);
	}
	else
	{
		return number;
	}
}

template<is_numeric T>
bool SumaTest<T>::AreEqual(T a, T b)
{
	if constexpr (floating_point<T>)
	{
		return fabs(static_cast<double>(a) - static_cast<double>(b)) < 0.005;
	}
	else
	{
		return a == b;
	}
}

template<is_numeric T>
T SumaTest<T>::CheckValidInput(T min, string text, Vector2<int> position)
{
	string textInput;
	bool validValue = false;
	T temp{};

	consoleData->SetCursorAfter(position, text);

	do
	{
		getline(cin, textInput);

		if (answerKeyActive && TestData::enableAnswerKey && textInput.size() == 1 &&
			tolower(static_cast<unsigned char>(textInput[0])) == TestData::answerKey)
		{
			consoleData->ClearInput(text, position, textInput);
			consoleData->PrintText(SumaTestData::testAnswer + FormatValue(result, false), Vector2<int>(position.x, position.y + 2));
			consoleData->SetCursorAfter(position, text);
			continue;
		}

		if (IsNumber(textInput, temp) && temp >= min)
		{
			temp = RoundTwoDecimals(temp);
			validValue = true;
		}

		consoleData->ClearInput(text, position, textInput);

	} while (!validValue);

	return temp;
}

template<is_numeric T>
bool SumaTest<T>::IsNumber(string textInput, T& value)
{
	replace(textInput.begin(), textInput.end(), ',', '.');

	istringstream iss(textInput);
	T parsed;

	if (iss >> parsed)
	{
		iss >> ws;

		if (iss.eof())
		{
			value = parsed;
			return true;
		}
	}

	return false;
}

template<is_numeric T>
int SumaTest<T>::GetInteger(int min, string text, Vector2<int> position)
{
	string textInput;
	bool validValue = false;
	int temp = min;

	consoleData->SetCursorAfter(position, text);

	do
	{
		getline(cin, textInput);

		istringstream iss(textInput);

		if (iss >> temp && (iss >> ws).eof() && temp >= min)
		{
			validValue = true;
		}

		consoleData->ClearInput(text, position, textInput);
	} while (!validValue);

	return temp;
}

template<is_numeric T>
float SumaTest<T>::GetFloat(float min, string text, Vector2<int> position)
{
	string textInput;
	bool validValue = false;
	float temp = min;

	consoleData->SetCursorAfter(position, text);

	do
	{
		getline(cin, textInput);

		replace(textInput.begin(), textInput.end(), ',', '.');
		istringstream iss(textInput);

		if (iss >> temp && (iss >> ws).eof() && temp >= min)
		{
			validValue = true;
		}

		consoleData->ClearInput(text, position, textInput);
	} while (!validValue);

	return temp;
}

template<is_numeric T>
int SumaTest<T>::InMilliseconds(float seconds)
{
	return static_cast<int>(round(seconds * 1000));
}

#endif
