#pragma once

#include <vector>
#include <iostream>
#include <string>

#include "Question.h"

using namespace std;

class SaveManager
{
public:

	static const string questionsFileName;

	static void SaveQuestionsPack(const vector<Question>& questionsPack);
	static vector<Question> LoadQuestionsPack();
};
