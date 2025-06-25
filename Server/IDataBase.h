#pragma once
#include <iostream>
#include <vector>
#include <string>

#include "Question.h"
#include "Game.h"
#include "sqlite3.h"

class IDataBase
{
public:
	IDataBase() = default;
	virtual ~IDataBase() = default;

	virtual bool open() = 0;
	virtual bool close() = 0;

	virtual int doesUserExist(const std::string& user) = 0;
	virtual int doesPasswordMatch(const std::string& user, const std::string& password) = 0;

	virtual int addNewUser(const std::string& user, const std::string& password, const std::string& email) = 0;

	virtual std::vector<Question> getQuestions(unsigned int count) const = 0;

	virtual float getPlayerAverageAnswerTime(const std::string& username) const = 0;
	virtual unsigned int getNumOfCorrectAnswers(const std::string& username) const = 0;
	virtual unsigned int getNumOfTotalAnswers(const std::string& username) const = 0;
	virtual unsigned int getNumOfPlayerGames(const std::string& username) const = 0;
	virtual unsigned int getPlayerScore(const std::string& username) const = 0;

	virtual std::vector<std::string> getHighScores() const = 0;

	virtual int submitGameStatistics(GameData data, LoggedUser user) const = 0;

};

