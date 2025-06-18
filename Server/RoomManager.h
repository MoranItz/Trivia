#pragma once
#include <map>
#include <optional>
#include "Room.h"
#include "JsonRequestPacketDeserializer.h"

class RoomManager
{
private:
	std::map<unsigned int, Room> m_rooms;

public:
	RoomManager() = default;

	Status createRoom(LoggedUser user, RoomData room);
	Status deleteRoom(unsigned int ID);
	unsigned int getRoomState(unsigned int ID) const;
	std::vector<RoomData> getRooms() const;
	Room& getRoom(unsigned int ID);

	// Helper Method
	bool isUserInAnyRoom(const LoggedUser& user) const;

};

