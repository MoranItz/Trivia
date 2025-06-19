#include "RoomMemberRequestHandler.h"

bool RoomMemberRequestHandler::isRequestRelevant(RequestInfo info)
{
	if (info.id == LEAVE_ROOM || info.id == GET_ROOMSTATE)
	{
		return true;
	}
	return false;
}

RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo info) 
{
	RequestResult result;

	auto buffer = info.buffer;

	switch (info.id)
	{
	case LEAVE_ROOM:
	{
		//result = func(info);
		break;
	}
	case GET_ROOMSTATE:
	{
		//result = func(info);
		break;
	}
	case ERROR_CODE:
	{
		ErrorResponse errorResponse = ErrorResponse();
		errorResponse.message = "An error has occured!";

		result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
		result.newHandler = nullptr;
		break;
	}
	}

	return result;
}