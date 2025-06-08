#pragma once
#include <string>

class LoggedUser
{
private:
	std::string m_username;

public:
	LoggedUser(const std::string& user);
	std::string getUsername() const;
	bool operator==(const LoggedUser& other) const;
};

