#pragma once

#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "RoomManager.h"

class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler {
private:

	Room m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handlerFactory;

	RequestResult leaveRoom(RequestInfo info);
	RequestResult getRoomState(RequestInfo info);

public:
	RoomMemberRequestHandler(Room room, LoggedUser user, RequestHandlerFactory& factory);

	bool isRequestRelevant(RequestInfo info);
	RequestResult handleRequest(RequestInfo info);

};