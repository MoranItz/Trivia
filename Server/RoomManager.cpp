#include "RoomManager.h"

void RoomManager::createRoom(LoggedUser user, RoomData room)
{
	auto it = m_rooms.find(room.id);

	if(it == m_rooms.end())
	{
		Room newRoom = Room(room);
		newRoom.addUser(user);
		m_rooms.insert(std::pair(room.id, newRoom));
	}
	else
	{
		throw std::exception("Room already exists!");
	}
}

void RoomManager::deleteRoom(unsigned int ID)
{
	auto it = m_rooms.find(ID);

	if (it != m_rooms.end())
	{
		m_rooms.erase(ID);
	}
	else
	{
		throw std::exception("Room not found!");
	}
}

unsigned int RoomManager::getRoomState(unsigned int ID) const
{
	auto it = m_rooms.find(ID);

	if (it != m_rooms.end())
	{
		return (*it).second.getData().RoomStatus;
	}
	else
	{
		throw std::exception("Room not found!");
	}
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

std::optional<Room&> RoomManager::getRoom(unsigned int ID)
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
