#pragma once
#include <iostream>
#include <vector>

#include "LoggedUser.h"
#include "JsonResponsePacketSerializer.h"

enum class RoomStatus
{
	OPEN = 5,
	CLOSED = 6,
	IN_PROGRESS = 7
};

struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	RoomStatus RoomStatus;
};

class Room
{
private:

	RoomData m_metaData;
	std::vector<LoggedUser> m_users;

public:
	Room(RoomData data);

	RoomData getData() const;

	RoomData& getDataRef();

	Status addUser(LoggedUser user);
	Status removeUser(LoggedUser user);
	std::vector<std::string> getAllUsers() const;

	// Helper Method
	bool isUserInRoom(const std::string& username) const;


};

