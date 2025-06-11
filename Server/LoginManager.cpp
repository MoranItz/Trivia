#include "LoginManager.h"

SignupStatus LoginManager::signup(const std::string& user, const std::string& pass, const std::string& mail)
{
	if (!m_database->doesUserExist(user))
	{
		m_database->addNewUser(user, pass, mail);
		return SignupStatus::OK;
	}

	return SignupStatus::FAIL;
}

LoginStatus LoginManager::login(const std::string& user, const std::string& pass)
{
	if (m_database->doesUserExist(user) and m_database->doesPasswordMatch(user, pass))
	{
		m_loggedUsers.push_back(LoggedUser(user));
		return LoginStatus::OK;
	}

	return LoginStatus::FAIL;
}

LogoutStatus LoginManager::logout(const std::string& user)
{
	auto it = std::find_if(m_loggedUsers.begin(), m_loggedUsers.end(),
		[&](const LoggedUser& u) { return u.getUsername() == user; });

	if (it != m_loggedUsers.end())
	{
		m_loggedUsers.erase(it);
		return LogoutStatus::OK;
	}
	return LogoutStatus::FAIL;
}
