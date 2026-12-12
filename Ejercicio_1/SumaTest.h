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

	const float minDelay = 0.5f;
	const int minNumbersPerRound = 3;
	const int minRounds = 1;
	const int minRange = 10;
	const int blankTimeMs = 150;
	bool answerKeyActive = false;
	int currentRound = 0;
	int currentNumber = 0;

	void InstanceNewValue();
	T RandomMagnitude();
	void PlayGame();
	void GetUserResult();
	void ShowResults();
	void PrintHeader(const string& text);
	void PrintConfigStep(const string& text, Vector2<int> position, const string& hint);

	T CheckValidInput(T min, string text, Vector2<int> position);
	bool IsNumber(string textInput, T& value);
	int GetInteger(int min, string text, Vector2<int> position);
	float GetFloat(float min, string text, Vector2<int> position);
	int InMilliseconds(float seconds);

	static T RoundTwoDecimals(T number);
	static bool AreEqual(T a, T b);

public:

	SumaTest(ConsoleHandler* consoleData);
	SumaTest(ConsoleHandler* consoleData, const SumaTestConfig<T>& config);
	~SumaTest();

	void SetConfig(const SumaTestConfig<T>& newConfig);
	void SetRounds(int rounds);
	void SetNumbersPerRound(int numbers);
	void SetRange(T min, T max);
	void SetDelay(float seconds);
	const SumaTestConfig<T>& GetConfig() const;

	static string FormatValue(T value, bool showSign);

	void AskConfigToPlayer();
	void Init();
	void Play();
	int GetTotalWins() const;
};

#include "SumaTest.tpp"
