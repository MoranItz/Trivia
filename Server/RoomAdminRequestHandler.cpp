#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"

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
	RoomManager roomManager;

	auto buffer = info.buffer;

	

	switch (info.id)
	{
	case CLOSE_ROOM:
	{
		result = closeRoom(info);
		break;
	}
	case START_GAME:
	{
		result = startGame(info);
		break;
	}
	case GET_ROOMSTATE:
	{
		result = getRoomState(info);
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

RequestResult RoomAdminRequestHandler::closeRoom(RequestInfo info)  
{  
   RequestResult result;  
   auto buffer = info.buffer;  

   CloseRoomResponse closeRoomResponse = CloseRoomResponse();  

   switch (m_roomManager.deleteRoom(m_room.getData().id))  
   {  
   case Status::OK:  
       closeRoomResponse.status = SUCCESS_CODE;
       std::cout << "User " << m_user.getUsername() << " Closed room successfully." << std::endl;  
       result.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);  
       break;

   case Status::FAIL:  
       closeRoomResponse.status = FAIL_CODE;  
       std::cout << "User " << m_user.getUsername() << " failed to close the room." << std::endl;  
       result.newHandler = this;  
       break;  
   }  

   result.response = JsonResponsePacketSerializer::serializeCloseRoomResponse(closeRoomResponse);  

   return result;  
}

RequestResult RoomAdminRequestHandler::startGame(RequestInfo info) // WORK IN PROGRESS
{
	RequestResult result;

	ErrorResponse response = ErrorResponse();
	response.message = "In development";

	result.response = JsonResponsePacketSerializer::serializeErrorResponse(response);

	result.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);

	return result;

}

RequestResult RoomAdminRequestHandler::getRoomState(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	GetRoomStateResponse getRoomStateResponse = GetRoomStateResponse();

	switch (m_roomManager.getRoomState(m_room.getData().RoomStatus))
	{
	case unsigned int(Status::OK):
		getRoomStateResponse.status = SUCCESS_CODE;
		std::cout << "User " << m_user.getUsername() << " Closed room successfully." << std::endl;
		result.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);
		break;

	case unsigned int(Status::FAIL) :
		getRoomStateResponse.status = FAIL_CODE;
		std::cout << "User " << m_user.getUsername() << " failed to close the room." << std::endl;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeGetRoomStateResponse(getRoomStateResponse);

	return result;
}