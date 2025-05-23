#pragma once
#include "IDataBase.h"
#include <string>

#define DB_NAME "triviaDB.db"

class SqliteDatabase :
    public IDataBase
{
public:

	SqliteDatabase() = default;
	virtual ~SqliteDatabase() = default;

	virtual bool open() override;
	virtual bool close() override;

	virtual int doesUserExist(std::string user) override;
	virtual int doesPasswordMatch(std::string user, std::string pass) override;

	virtual int addNewUser(std::string user, std::string password, std::string email) override;


	virtual std::vector<Question> getQuestions(unsigned int count) const override;

	virtual float getPlayerAverageAnswerTime(std::string username) const override;
	virtual unsigned int getNumOfCorrectAnswers(std::string username) const override;
	virtual unsigned int getNumOfTotalAnswers(std::string username) const override;
	virtual unsigned int getNumOfPlayerGames(std::string username) const override;
	virtual unsigned int getPlayerScore(std::string username) const override;

	virtual std::vector<std::string> getHighScores() const override;

private:
	sqlite3* m_db;
};

