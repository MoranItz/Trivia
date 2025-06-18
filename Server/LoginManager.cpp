#include "LoginManager.h"

LoginManager::LoginManager(IDataBase* m_db) : m_database(m_db)
{
}

Status LoginManager::signup(const std::string& user, const std::string& pass, const std::string& mail)
{
	if (!m_database->doesUserExist(user))
	{
		m_database->addNewUser(user, pass, mail);
		m_loggedUsers.push_back(LoggedUser(user));
		return Status::OK;
	}

	return Status::FAIL;
}

Status LoginManager::login(const std::string& user, const std::string& pass)
{
	if (m_database->doesUserExist(user) and m_database->doesPasswordMatch(user, pass))
	{
		m_loggedUsers.push_back(LoggedUser(user));
		return Status::OK;
	}

	return Status::FAIL;
}

Status LoginManager::logout(const std::string& user)
{
	auto it = std::find_if(m_loggedUsers.begin(), m_loggedUsers.end(),
		[&](const LoggedUser& u) { return u.getUsername() == user; });

	if (it != m_loggedUsers.end())
	{
		m_loggedUsers.erase(it);
		return Status::OK;
	}
	return Status::FAIL;
}
