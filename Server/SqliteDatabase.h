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

	virtual int doesUserExist(const std::string& user) override;
	virtual int doesPasswordMatch(const std::string& user, const std::string& pass) override;

	virtual int addNewUser(const std::string& user, const std::string& password, const std::string& email) override;

private:
	sqlite3* m_db;
};

