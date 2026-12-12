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

	static bool SaveQuestionsPack(const vector<Question>& questionsPack, const string& filePath);
	static bool LoadQuestionsPack(vector<Question>& questionsPack, const string& filePath, string& errorMessage);

	static string FindDataDirectory();
	static string GetThemeFilePath(const string& themeFolder);
};
