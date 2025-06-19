#pragma once

#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "RoomManager.h"

class RequestHandlerFactory;

class RoomAdminRequestHandler : public IRequestHandler {
private:

	Room m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handlerFactory;

	RequestResult closeRoom(RequestInfo info);
	RequestResult startGame(RequestInfo info);
	RequestResult getRoomState(RequestInfo info);

public:
	RoomAdminRequestHandler(Room room, LoggedUser user, RequestHandlerFactory& factory);

	bool isRequestRelevant(RequestInfo info);
	RequestResult handleRequest(RequestInfo info);

};
