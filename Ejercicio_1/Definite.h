#pragma once

#include <iostream>
#include <vector>
#include <future>
#include <atomic>
#include <mutex>
#include <string>
#include <cpprest/http_client.h>
#include <cpprest/json.h>

#include "ConsoleHandler.h"
#include "GameData.h"

using namespace std;
using namespace web;
using namespace web::http;
using namespace web::http::client;

struct WordData
{
	string word;
	string definition;
	bool loaded = false;
};

class Definite
{
private:

	ConsoleHandler* consoleData;
	vector<WordData> words;
	vector<future<void>> loadFutures;
	LanguageOption language;
	int rounds;
	int score = 0;

	atomic<int> loadedCount{ 0 };
	atomic<int> finishedCount{ 0 };
	atomic<bool> cancelRequested{ false };
	mutex errorMutex;
	string lastError;

	static const int maxAttemptsPerWord = 10;

	void LoadDefinitions();
	void FetchWordAndDefinition(WordData& wordData);
	string GetRandomWord();
	string GetDefinition(const string& word);
	string Translate(const string& text);
	void SetLastError(const string& error);

	bool SelectLanguage();
	bool ShowLoadingAnimation();
	void GameLoop();
	void ShowDefinition(const WordData& wordData, int number, int total);
	void CheckCorrectAnswer(const string& word);
	void ShowResults(int total);
	void ShowMessageAndWait(const string& message);

public:

	static const int defaultRounds = 5;

	Definite(ConsoleHandler* consoleData, int rounds);
	~Definite();

	void StartGame();

	static string Normalize(const string& text);
	static string MaskWord(const string& definition, const string& word);
};
