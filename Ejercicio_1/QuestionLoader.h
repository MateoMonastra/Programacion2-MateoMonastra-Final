#pragma once

#include <vector>

#include "Question.h"

using namespace std;

class QuestionLoader
{
private:

	vector<Question> dragonBallPack;
	vector<Question> narutoPack;
	vector<Question> overwatchPack;
	vector<Question> gameAwardsPack;
	vector<Question> marvelPack;

public:

	QuestionLoader();
	~QuestionLoader();

	void Init();
	void PushPack(vector<Question>& emptyPack, Question dataPack[5]);
	void SavePacks();
	vector<Question> GetDragonBallPack();
	vector<Question> GetNarutoPack();
	vector<Question> GetOverwatchPack();
	vector<Question> GetGameAwardsPack();
	vector<Question> GetMarvelPack();
};

