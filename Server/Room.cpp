#include "Room.h"

Room::Room(RoomData data)
{
	m_metaData = data;
}

RoomData Room::getData() const
{
	return m_metaData;
}

void Room::addUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);

	if (it == m_users.end())
	{
		m_users.push_back(user);
	}
	else
	{
		std::cout << "User already in room" << std::endl;
	}
}

void Room::removeUser(LoggedUser user)
{
	auto it = std::find(m_users.begin(), m_users.end(), user);

	if (it != m_users.end())
	{
		m_users.erase(it);
	}
	else
	{
		std::cout << "User does was not found in room" << std::endl;
	}
}

std::vector<std::string> Room::getAllUsers() const
{
	std::vector<std::string> users;

	for (auto user : m_users)
	{
		users.push_back(user.getUsername());
	}

	return users;
}
