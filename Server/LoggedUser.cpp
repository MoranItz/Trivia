#include "LoggedUser.h"

LoggedUser::LoggedUser(std::string user)
{
    m_username = user;
}

std::string LoggedUser::getUsername() const
{
    return m_username;
}
