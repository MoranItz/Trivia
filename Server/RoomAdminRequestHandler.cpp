#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"

RoomAdminRequestHandler::RoomAdminRequestHandler(Room room, LoggedUser user, RequestHandlerFactory& factory)
	: m_room(room), m_user(user), m_handlerFactory(factory), m_roomManager(factory.getRoomManager()) { }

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
       std::cout << "User " << m_user.getUsername() << " closed room successfully." << std::endl;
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

	/*StartGameResponse response = StartGameResponse();

	switch (m_roomManager.getRoom(m_room.getData().id).getData().RoomStatus)
	{
	case RoomStatus::OPEN:
		response.status = SUCCESS_CODE;
		m_roomManager.getRoom(m_room.getData().id).getDataRef().RoomStatus = RoomStatus::IN_PROGRESS;
		std::cout << "User " << m_user.getUsername() << " started the game in room " << m_room.getData().id << std::endl;
		break;
	case RoomStatus::CLOSED:
		response.status = (unsigned int)RoomStatus::CLOSED;
		std::cout << "User " << m_user.getUsername() << " failed to start the game in room " << m_room.getData().id << std::endl;
		break;
	case RoomStatus::IN_PROGRESS:
		response.status = (unsigned int)RoomStatus::IN_PROGRESS;
		std::cout << "User " << m_user.getUsername() << " failed to start the game in room " << m_room.getData().id << std::endl;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeStartGameResponse(response);*/


	ErrorResponse errorResponse = ErrorResponse();
	errorResponse.message = "This feature is not implemented yet!";

	result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
	result.newHandler = this;

	return result;

}

RequestResult RoomAdminRequestHandler::getRoomState(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	GetRoomStateResponse getRoomStateResponse = GetRoomStateResponse();

	switch (m_roomManager.getRoomState(m_room.getData().id))
	{
		case RoomStatus::OPEN:
			getRoomStateResponse.status = (unsigned int)m_roomManager.getRoomState(m_room.getData().id);
			getRoomStateResponse.hasGameBegan = m_room.getData().RoomStatus == RoomStatus::IN_PROGRESS;
			getRoomStateResponse.players = m_roomManager.getRoom(m_room.getData().id).getAllUsers();
			getRoomStateResponse.questionCount = m_room.getData().numOfQuestionsInGame;
			getRoomStateResponse.answerTimeout = m_room.getData().timePerQuestion;
			break;

		case (RoomStatus)Status::FAIL:
			getRoomStateResponse.status = FAIL_CODE;
			break;
	}

	result.newHandler = this;

	result.response = JsonResponsePacketSerializer::serializeGetRoomStateResponse(getRoomStateResponse);

	return result;
}