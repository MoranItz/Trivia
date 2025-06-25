#include "Room.h"

Room::Room(RoomData data)
{
	m_metaData = data;
}

RoomData Room::getData() const
{
	return m_metaData;
}

RoomData& Room::getDataRef()
{
	return m_metaData;
}

Status Room::addUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);

	if (it == m_users.end())
	{
		m_users.push_back(user);
		return Status::OK;
	}

	return Status::FAIL;
}

Status Room::removeUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);

	if (it != m_users.end())
	{
		m_users.erase(it);
		return Status::OK;
	}

	return Status::FAIL;
}

std::vector<std::string> Room::getAllUsers() const
{
	std::vector<std::string> users;

	for (auto user : m_users)
	{
		users.push_back(user == m_users.front() ? (user.getUsername() + " (A)") : (user.getUsername()));
	}

	return users;
}

bool Room::isUserInRoom(const std::string& username) const
{
	for (const auto& user : m_users)
	{
		if (user.getUsername() == username)
		{
			return true;
		}
	}
	return false;
}
