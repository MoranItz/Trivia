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

	virtual int doesUserExist(const std::string& user) = 0;
	virtual int doesPasswordMatch(const std::string& user, const std::string& password) = 0;

	virtual int addNewUser(const std::string& user, const std::string& password, const std::string& email) = 0;

};

