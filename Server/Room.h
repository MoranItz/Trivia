#pragma once
#include <iostream>
#include <vector>

#include "LoggedUser.h"
#include "JsonResponsePacketSerializer.h"

struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int RoomStatus;
};

class Room
{
private:

	RoomData m_metaData;
	std::vector<LoggedUser> m_users;

public:
	Room(RoomData data);

	RoomData getData() const;

	Status addUser(LoggedUser user);
	Status removeUser(LoggedUser user);
	std::vector<std::string> getAllUsers() const;

	// Helper Method
	bool isUserInRoom(const std::string& username) const;


};

