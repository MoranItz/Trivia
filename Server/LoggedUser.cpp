#include "LoggedUser.h"

LoggedUser::LoggedUser(std::string user)
{
    m_username = user;
}

std::string LoggedUser::getUsername() const
{
    return m_username;
}

bool LoggedUser::operator==(const LoggedUser& other) const
{
    return this->m_username == other.m_username;
}
