#pragma once
#include "IDataBase.h"
#include "LoggedUser.h"

#include <vector>

class LoginManager
{
private:
	IDataBase* m_database;
	std::vector<LoggedUser> m_loggedUsers;

public:
	void signup(std::string user, std::string pass, std::string mail);
	void login(std::string user, std::string pass);
	void logout(std::string user);
};

