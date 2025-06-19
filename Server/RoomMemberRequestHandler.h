#pragma once

#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

class RoomMemberRequestHandler : public IRequestHandler {
private:

public:
	bool isRequestRelevant(RequestInfo info);
	RequestResult handleRequest(RequestInfo info) = 0;
};
