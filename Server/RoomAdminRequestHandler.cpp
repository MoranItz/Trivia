#include "RoomAdminRequestHandler.h"


bool RoomAdminRequestHandler::isRequestRelevant(RequestInfo info)
{
	if (info.id == CLOSE_ROOM || info.id == START_GAME || info.id == GET_ROOMSTATE)
	{
		return true;
	}
	return false;
}

RequestResult RoomAdminRequestHandler::handleRequest(RequestInfo info) 
{
	RequestResult result;

	auto buffer = info.buffer;

	switch (info.id)
	{
	case CLOSE_ROOM:
	{
		//result = func(info);
		break;
	}
	case START_GAME:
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
