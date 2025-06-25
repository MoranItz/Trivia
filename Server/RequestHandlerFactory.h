#pragma once

//#include "LoginRequestHandler.h"
//#include "MenuRequestHandler.h"
#include "LoginManager.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "IDataBase.h"

class LoginRequestHandler;
class MenuRequestHandler;
class RoomMemberRequestHandler;
class RoomAdminRequestHandler;

class RequestHandlerFactory {

private:
	IDataBase* m_database;
	LoginManager m_loginManager;
	RoomManager m_roomManager;
	StatisticsManager m_statisticsManager;

public:
	RequestHandlerFactory(IDataBase* m_db);

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();

	MenuRequestHandler* createMenuRequestHandler(LoggedUser user);

	StatisticsManager& getStatisticsManager();
	RoomManager& getRoomManager();

	RoomMemberRequestHandler* createRoomMemberRequestHandler(Room room, LoggedUser user);
	RoomAdminRequestHandler* createRoomAdminRequestHandler(Room room, LoggedUser user);
};