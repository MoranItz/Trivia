#pragma once
#include "IDataBase.h"

#define DB_NAME "triviaDB.db"

// Struct to help organize stats
struct UserStats {
	std::string user;
	float avgTime = 0.0f;
	unsigned int correct = 0;
	unsigned int total = 0;
	unsigned int games = 0;
	unsigned int score = 0;
};


class SqliteDatabase :
	public IDataBase
{
public:

	SqliteDatabase() = default;
	virtual ~SqliteDatabase() = default;

	virtual bool open() override;
	virtual bool close() override;

	virtual int doesUserExist(const std::string& user) override;
	virtual int doesPasswordMatch(const std::string& user, const std::string& pass) override;

	virtual int addNewUser(const std::string& user, const std::string& password, const std::string& email) override;

	virtual std::vector<Question> getQuestions(unsigned int count) const override;

	virtual float getPlayerAverageAnswerTime(const std::string& username) const override;
	virtual unsigned int getNumOfCorrectAnswers(const std::string& username) const override;
	virtual unsigned int getNumOfTotalAnswers(const std::string& username) const override;
	virtual unsigned int getNumOfPlayerGames(const std::string& username) const override;
	virtual unsigned int getPlayerScore(const std::string& username) const override;

	virtual std::vector<std::string> getHighScores() const override;

	virtual int submitGameStatistics(GameData data, LoggedUser user) const override;

private:
	sqlite3* m_db;
};

