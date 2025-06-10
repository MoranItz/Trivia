#pragma once
#include "IDataBase.h"
#include "LoggedUser.h"
#include "JsonResponsePacketSerializer.h"

#include <vector>

class LoginManager
{
private:
	IDataBase* m_database;
	std::vector<LoggedUser> m_loggedUsers;

public:
	Status signup(const std::string& user, const std::string& pass, const std::string& mail);
	Status login(const std::string& user, const std::string& pass);
	Status logout(const std::string& user);
};

