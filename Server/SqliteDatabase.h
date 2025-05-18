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

private:
	sqlite3* m_db;
};

