#pragma once

#include <iostream>
#include <vector>
#include <random>

#include "ConsoleHandler.h"
#include "Question.h"

using namespace std;

class Pregunta3
{
private:

	ConsoleHandler* consoleData;
	vector<Question> pack;
	vector<string> options;
	int correctOption;
	int totalAcerted;
	int questionsAsked;
	mt19937 generator;

	void ShowQuestion(const Question& question, int number);
	void ReorderOptions(const Question& question);
	char GetInput();
	void ShowTestAnswer();
	void CheckCorrectAnswer(char input, const Question& question);
	void ShowResults();

public:

	Pregunta3(ConsoleHandler* consoleData, const vector<Question>& questionsPack);
	~Pregunta3();

	void PlayGame();
};
