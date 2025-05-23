#pragma once
#include <iostream>
#include <vector>
#include "sqlite3.h"
#include "Question.h"

class IDataBase
{
public:
	IDataBase() = default;
	virtual ~IDataBase() = default;

	virtual bool open() = 0;
	virtual bool close() = 0;

	virtual int doesUserExist(std::string user) = 0;
	virtual int doesPasswordMatch(std::string user, std::string password) = 0;

	virtual int addNewUser(std::string user, std::string password, std::string email) = 0;

	virtual std::vector<Question> getQuestions(unsigned int count) const = 0;

	virtual float getPlayerAverageAnswerTime(std::string username) const = 0;
	virtual unsigned int getNumOfCorrectAnswers(std::string username) const = 0;
	virtual unsigned int getNumOfTotalAnswers(std::string username) const = 0;
	virtual unsigned int getNumOfPlayerGames(std::string username) const = 0;
	virtual unsigned int getPlayerScore(std::string username) const = 0;

	virtual std::vector<std::string> getHighScores() const = 0;

};

