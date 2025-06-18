#include "RoomManager.h"

Status RoomManager::createRoom(LoggedUser user, RoomData room)
{
	auto it = m_rooms.find(room.id);

	if (it == m_rooms.end() && !isUserInAnyRoom(user))
	{
		Room newRoom = Room(room);
		newRoom.addUser(user);
		m_rooms.insert(std::pair(room.id, newRoom));
		return Status::OK;
	}

	return Status::FAIL;
}

Status RoomManager::deleteRoom(unsigned int ID)
{
	auto it = m_rooms.find(ID);

	if (it != m_rooms.end())
	{
		m_rooms.erase(ID);
		return Status::OK;
	}

	return Status::FAIL;
}

unsigned int RoomManager::getRoomState(unsigned int ID) const
{
	auto it = m_rooms.find(ID);

	if (it != m_rooms.end())
	{
		return (*it).second.getData().RoomStatus;
	}

	return (unsigned int)Status::FAIL;
}

std::vector<RoomData> RoomManager::getRooms() const
{
	std::vector<RoomData> rooms;

	for (auto room : m_rooms)
	{
		rooms.push_back(room.second.getData());
	}

	return rooms;
}

Room& RoomManager::getRoom(unsigned int ID)
{
	auto it = m_rooms.find(ID);

	if (it != m_rooms.end())
	{
		return (*it).second;
	}
	else
	{
		throw std::exception("Room not found!");
	}
}

bool RoomManager::isUserInAnyRoom(const LoggedUser& user) const
{
	for (const auto& roomPair : m_rooms)
	{
		if (roomPair.second.isUserInRoom(user.getUsername()))
		{
			return true;
		}
	}
	return false;
}
