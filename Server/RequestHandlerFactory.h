#pragma once

#include "SqliteDatabase.h"
#include "LoginManager.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "GameManager.h"

class LoginRequestHandler;
class MenuRequestHandler;
class RoomMemberRequestHandler;
class RoomAdminRequestHandler;
class GameRequestHandler;

class RequestHandlerFactory {

private:
	IDataBase* m_database;
	LoginManager m_loginManager;
	RoomManager m_roomManager;
	StatisticsManager m_statisticsManager;
	GameManager m_gameManager;

public:
	RequestHandlerFactory(IDataBase* m_db);

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();

	MenuRequestHandler* createMenuRequestHandler(LoggedUser user);

	StatisticsManager& getStatisticsManager();
	RoomManager& getRoomManager();

	RoomMemberRequestHandler* createRoomMemberRequestHandler(Room room, LoggedUser user);
	RoomAdminRequestHandler* createRoomAdminRequestHandler(Room room, LoggedUser user);

	GameRequestHandler* createGameRequestHandler(LoggedUser user);
	GameManager& getGameManager();
};