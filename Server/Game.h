#pragma once
#include <iostream>
#include <vector>
#include <map>

#include "LoggedUser.h"
#include "Question.h"
#include "SqliteDatabase.h"
#include "Room.h"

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
	std::map<LoggedUser, GameData> m_players;
	unsigned int m_gameId;

	void submitGameStatsToDB(GameData data, IDataBase* db);

public:
	Game(Room room);

	Question getQuestionForUser(LoggedUser user);
	void submitAnswer(LoggedUser user, int answerId);
	void removePlayer(LoggedUser user);

	unsigned int getGameId() const;

};

