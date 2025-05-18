#include "LoginManager.h"

void LoginManager::signup(std::string user, std::string pass, std::string mail)
{
	if (!m_database->doesUserExist(user))
	{
		m_database->addNewUser(user, pass, mail);
	}
	else
	{
		std::cout << "User already exists!" << std::endl;
	}
}

void LoginManager::login(std::string user, std::string pass)
{
	if (m_database->doesUserExist(user) and m_database->doesPasswordMatch(user, pass))
	{
		LoggedUser new_user = LoggedUser(user);
		m_loggedUsers.push_back(user);
	}
	else
	{
		std::cout << "Invalid username or password!" << std::endl;
	}
}

void LoginManager::logout(std::string user)
{
	auto user_ = std::find(m_loggedUsers.begin(), m_loggedUsers.end(), user);
	if (user_ != m_loggedUsers.end())
	{
		m_loggedUsers.erase(user_);
	}
	else
	{
		std::cout << "User is not logged in or doesn't exist!" << std::endl;
	}
}
