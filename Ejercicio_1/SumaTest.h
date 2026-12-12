#pragma once

#include <iostream>
#include <concepts>
#include <string>
#include <random>

#include "ConsoleHandler.h"

using namespace std;

template <typename T>
concept is_numeric = (integral<T> || floating_point<T>) && !same_as<T, bool>;

template <is_numeric T>
struct SumaTestConfig
{
	int totalRounds = 3;
	int numbersPerRound = 5;
	T minVal = 1;
	T maxVal = 20;
	float delay = 1.5f;
};

template <is_numeric T>
class SumaTest
{
private:

	ConsoleHandler* consoleData;
	SumaTestConfig<T> config;
	T result;
	int totalWins;
	mt19937 generator;

	void InstanceNewValue();
	T RandomMagnitude();
	void PlayGame();
	void GetUserResult();
	void ShowResults();

	T CheckValidInput(T min, string text, Vector2<int> position);
	bool IsNumber(string textInput, T& value);
	int InMilliseconds(float seconds);

	static T RoundTwoDecimals(T number);
	static bool AreEqual(T a, T b);

public:

	SumaTest(ConsoleHandler* consoleData);
	~SumaTest();

	static string FormatValue(T value, bool showSign);

	void Init();
};

#include "SumaTest.tpp"
