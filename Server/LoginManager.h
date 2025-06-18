#pragma once
#include "IDataBase.h"
#include "LoggedUser.h"
#include "JsonResponsePacketSerializer.h"

#include <vector>

enum class SignupStatus {
	OK,
	FAIL
};

enum class LoginStatus {
	OK,
	FAIL
};

enum class LogoutStatus {
	OK,
	FAIL
};

class LoginManager
{
private:
	IDataBase* m_database;
	std::vector<LoggedUser> m_loggedUsers;

public:
	LoginManager(IDataBase* m_db);

	Status signup(const std::string& user, const std::string& pass, const std::string& mail);
	Status login(const std::string& user, const std::string& pass);
	Status logout(const std::string& user);
};

