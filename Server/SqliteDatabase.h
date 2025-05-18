#pragma once
#include "IDataBase.h"
class SqliteDatabase :
    public IDataBase
{
public:

	SqliteDatabase() = default;
	virtual ~SqliteDatabase() = default;

	virtual bool open() override;
	virtual bool close() override;

	virtual int doesUserExist(std::string user) override;
	virtual int doesPasswordMatch(std::string user, std::string password) override;

	virtual int addNewUser(std::string user, std::string password, std::string email) override;
};

