#include "SqliteDatabase.h"
#include <io.h>
#include <list>

bool SqliteDatabase::open()
{
	int file_exist = _access(DB_NAME, 0);
	std::string setupDB = R"(
	CREATE TABLE IF NOT EXISTS "USERS" (
		"Username"	TEXT PRIMARY KEY,
		"Password"	TEXT,
		"Email"	    TEXT
	);

	CREATE TABLE IF NOT EXISTS "QUESTIONS" (
		"QUESTION"	TEXT UNIQUE,
		"OPT1"	    TEXT,
		"OPT2"	    TEXT,
		"OPT3"	    TEXT,
		"OPT4"	    TEXT,
		"ANS_ID"	INTEGER
	);

	CREATE TABLE IF NOT EXISTS "STATISTICS" (
		"USER"	        TEXT,
		"AVG_ANS_TIME"	NUMERIC(10, 2) DEFAULT 0.0,
		"NUM_COR_ANS"	INTEGER DEFAULT 0,
		"NUM_ANS"	    INTEGER DEFAULT 0,
		"GAMES"	        INTEGER DEFAULT 0,
		"SCORE"	        INT GENERATED ALWAYS AS (
			"NUM_COR_ANS" * (
				("NUM_COR_ANS" * 1.0 / NULLIF("NUM_ANS", 0)) + (10.0 / NULLIF("AVG_ANS_TIME", 0))
			)
		) VIRTUAL,
		FOREIGN KEY("USER") REFERENCES "USERS"("Username") ON UPDATE CASCADE ON DELETE CASCADE
	);

	CREATE TRIGGER IF NOT EXISTS add_user_stats
	AFTER INSERT ON USERS
	FOR EACH ROW
	BEGIN
		INSERT INTO STATISTICS ("USER")
		VALUES (NEW."Username");
	END;
	)";


	int res = sqlite3_open(DB_NAME, &m_db);
	if (res != SQLITE_OK) {
		m_db = nullptr;
		throw std::exception("Failed to open DB");
		return false;
	}

	if (file_exist == -1) {
		res = sqlite3_exec(m_db, setupDB.c_str(), NULL, NULL, NULL);
		if (res != SQLITE_OK) {
			m_db = nullptr;
			throw std::exception("Failed to create tables");
			return false;
		}
	}
	return true;
}

bool SqliteDatabase::close()
{
	if (m_db) {
		sqlite3_close(m_db);
		m_db = nullptr;
		return true;
	}
	else
	{
		throw std::exception("DB is not open");
	}
}

int callbackUsers(void* data, int argc, char** argv, char** azColName)
{
	std::string name;
	std::list<std::string>* users = (std::list<std::string>*)data;

	for (int i = 0; i < argc; i++) {
		if (std::string(azColName[i]) == "NAME") {
			name = argv[i];
		}
	}

	if (argc > 0)
	{
		users->push_back(name);
	}
	return 0;
}

int SqliteDatabase::doesUserExist(const std::string& user)
{
	std::string sql = "SELECT * FROM USERS WHERE Username='" + user + "';";
	char* errMsg = nullptr;

	std::list<std::string> users;
	int res = sqlite3_exec(m_db, sql.c_str(), callbackUsers, &users, &errMsg);
	if (res != SQLITE_OK)
	{
		std::cout << errMsg << std::endl;
		sqlite3_free(errMsg);
	}

	return !users.empty();
}

int SqliteDatabase::doesPasswordMatch(const std::string& user, const std::string& pass)
{
	std::string sql = "SELECT * FROM USERS WHERE Username='" + user + "' AND Password='" + pass + "';";
	char* errMsg = nullptr;

	std::list<std::string> users;
	int res = sqlite3_exec(m_db, sql.c_str(), callbackUsers, &users, &errMsg);
	if (res != SQLITE_OK)
	{
		std::cout << errMsg << std::endl;
		sqlite3_free(errMsg);
	}

	return !users.empty();
}

int SqliteDatabase::addNewUser(const std::string& user, const std::string& password, const std::string& email)
{
	std::string sql = "INSERT INTO USERS(Username, Password, Email) VALUES('"
		+ user + "' ,'" + password + "' ,'" + email + "');";
	char* errMsg = nullptr;

	int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
	if (res != SQLITE_OK)
	{
		char* msg = errMsg;
		sqlite3_free(errMsg);
		throw std::exception(msg);
	}
	return res;
}

int callbackQuestions(void* data, int argc, char** argv, char** azColName)
{
	std::string question;
	std::vector<std::string> answers(4);
	unsigned int corAnsId;
	std::vector<Question>* questions = (std::vector<Question>*)data;

	for (int i = 0; i < argc; i++) {
		if (std::string(azColName[i]) == "QUESTION") {
			question = argv[i];
		}

		if (std::string(azColName[i]) == "OPT1") {
			answers[0] = argv[i];
		}

		if (std::string(azColName[i]) == "OPT2") {
			answers[1] = argv[i];
		}

		if (std::string(azColName[i]) == "OPT3") {
			answers[2] = argv[i];
		}

		if (std::string(azColName[i]) == "OPT4") {
			answers[3] = argv[i];
		}

		if (std::string(azColName[i]) == "ANS_ID") {
			corAnsId = std::stoi(argv[i]);
		}
	}

	if (!question.empty())
	{
		questions->emplace_back(question, answers[0], answers[1], answers[2], answers[3], corAnsId);
	}
	return 0;
}

int callbackStats(void* data, int argc, char** argv, char** azColName)
{
	auto* stats = (UserStats*)(data);

	for (int i = 0; i < argc; ++i)
	{
		std::string col = azColName[i];
		std::string val = argv[i] ? argv[i] : "";

		if (col == "AVG_ANS_TIME") stats->avgTime = std::stof(val);
		else if (col == "NUM_COR_ANS") stats->correct = std::stoi(val);
		else if (col == "NUM_ANS") stats->total = std::stoi(val);
		else if (col == "GAMES") stats->games = std::stoi(val);
		else if (col == "SCORE") stats->score = val != "" ? std::stoi(val) : 0;
	}

	return 0;
}

int callbackHighScores(void* data, int argc, char** argv, char** azColName)
{
	auto* stats = (std::vector<std::string>*)(data);
	std::string user = "";
	int score = -1;

	for (int i = 0; i < argc; ++i)
	{
		std::string col = azColName[i];
		std::string val = argv[i] ? argv[i] : "";

		if (col == "USER") user = val;
		else if (col == "SCORE") score = val != "" ? std::stoi(val) : 0;
	}

	if (score != -1 && user != "")
	{
		stats->push_back(user + ": " + std::to_string(score));
	}

	return 0;
}


std::vector<Question> SqliteDatabase::getQuestions(unsigned int count) const
{
	std::string sql = "SELECT * FROM QUESTIONS ORDER BY RANDOM() LIMIT " + std::to_string(count) + ";";
	char* errMsg = nullptr;

	std::vector<Question> questions;
	int res = sqlite3_exec(m_db, sql.c_str(), callbackQuestions, &questions, &errMsg);
	if (res != SQLITE_OK)
	{
		std::cout << errMsg << std::endl;
		sqlite3_free(errMsg);
		throw std::exception(errMsg);
	}

	return questions;
}

float SqliteDatabase::getPlayerAverageAnswerTime(const std::string& username) const
{
	UserStats stats;
	std::string sql = "SELECT * FROM STATISTICS WHERE USERNAME = '" + username + "';";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackStats, &stats, &errMsg);
	return stats.avgTime;
}

unsigned int SqliteDatabase::getNumOfCorrectAnswers(const std::string& username) const
{
	UserStats stats;
	std::string sql = "SELECT * FROM STATISTICS WHERE USERNAME = '" + username + "';";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackStats, &stats, &errMsg);
	return stats.correct;
}

unsigned int SqliteDatabase::getNumOfTotalAnswers(const std::string& username) const
{
	UserStats stats;
	std::string sql = "SELECT * FROM STATISTICS WHERE USERNAME = '" + username + "';";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackStats, &stats, &errMsg);
	return stats.total;
}

unsigned int SqliteDatabase::getNumOfPlayerGames(const std::string& username) const
{
	UserStats stats;
	std::string sql = "SELECT * FROM STATISTICS WHERE USERNAME = '" + username + "';";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackStats, &stats, &errMsg);
	return stats.games;
}

unsigned int SqliteDatabase::getPlayerScore(const std::string& username) const
{
	UserStats stats;
	std::string sql = "SELECT * FROM STATISTICS WHERE USERNAME = '" + username + "';";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackStats, &stats, &errMsg);
	return stats.score;
}

std::vector<std::string> SqliteDatabase::getHighScores() const
{
	std::vector<std::string> highScores;
	std::string sql = "SELECT * FROM STATISTICS ORDER BY SCORE LIMIT 5;";
	char* errMsg = nullptr;

	sqlite3_exec(m_db, sql.c_str(), callbackHighScores, &highScores, &errMsg);
	return highScores;
}

int SqliteDatabase::submitGameStatistics(GameData data, LoggedUser user)
{
	std::string statSql = "UPDATE STATISTICS SET AVG_ANS_TIME = " + std::to_string(data.averageAnswerTime)
		+ ", NUM_COR_ANS = " + std::to_string(data.correctAnswerCount) + ", NUM_ANS = " + std::to_string(data.correctAnswerCount + data.wrongAnswerCount)
		+ ", GAMES = GAMES + 1 WHERE USER = '" + user.getUsername() + "';";
	char* errMsg = nullptr;

	int res = sqlite3_exec(m_db, statSql.c_str(), nullptr, nullptr, &errMsg);
	if (res != SQLITE_OK)
	{
		std::string error = errMsg;
		sqlite3_free(errMsg);
		throw std::exception(error.c_str());
	}
	return res;
}
