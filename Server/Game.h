#pragma once
#include <iostream>
#include <vector>

#include "LoggedUser.h"
#include "Question.h"

struct GameData
{
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	unsigned int averageAnswerTime;
};

class Game
{
private:

	std::vector<Question> m_questions;
	std::vector<std::string> m_players;
	unsigned int m_gameId;

	void submitGameStatsToDB(GameData data);

public:

	Question getQuestionForUser(LoggedUser user) const;
	void submitAnswer();
	void removePlayer();

};

