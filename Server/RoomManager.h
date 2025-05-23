#pragma once
#include <map>
#include <optional>
#include "Room.h"

class RoomManager
{
private:
	std::map<unsigned int, Room> m_rooms;

public:

	void createRoom(LoggedUser user, RoomData room);
	void deleteRoom(unsigned int ID);
	unsigned int getRoomState(unsigned int ID) const;
	std::vector<RoomData> getRooms() const;
	std::optional<Room&> getRoom(unsigned int ID) const;
};

