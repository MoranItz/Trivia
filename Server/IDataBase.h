#pragma once
#include <iostream>
#include "sqlite3.h"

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

};

