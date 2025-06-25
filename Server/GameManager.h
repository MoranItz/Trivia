#pragma once
#include <iostream>
#include <vector>

#include "SqliteDatabase.h"
#include "Room.h"
#include "Game.h"

class GameManager
{
private:

	IDataBase* m_database;
	std::vector<Game> m_games;

public:

	Game createGame(Room room);
	void deleteGame(unsigned int gameId);

};

