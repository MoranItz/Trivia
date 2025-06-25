#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "GameRequestHandler.h"

RequestHandlerFactory::RequestHandlerFactory(IDataBase* m_db) : m_loginManager(m_db), m_database(m_db), m_statisticsManager(m_db) { }

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
	LoginRequestHandler* LoginReqHandler = new LoginRequestHandler(*this, m_loginManager);
	return LoginReqHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
	return m_loginManager;
}

MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler(LoggedUser user)
{
	MenuRequestHandler* MenuReqHandler = new MenuRequestHandler(*this, user);
	return MenuReqHandler;
}

StatisticsManager& RequestHandlerFactory::getStatisticsManager()
{
	return m_statisticsManager;
}

RoomManager& RequestHandlerFactory::getRoomManager()
{
	return m_roomManager;
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(Room room, LoggedUser user)
{
	RoomMemberRequestHandler* RoomMemberReqHandler = new RoomMemberRequestHandler(room, user, *this);
	return RoomMemberReqHandler;
}

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(Room room, LoggedUser user)
{
	RoomAdminRequestHandler* RoomAdminReqHandler = new RoomAdminRequestHandler(room, user, *this);
	return RoomAdminReqHandler;
}

GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(LoggedUser user)
{
	GameRequestHandler* gameRequestHandler = new GameRequestHandler(user, *this);
	return gameRequestHandler;
}

GameManager& RequestHandlerFactory::getGameManager()
{
	return m_gameManager;
}
