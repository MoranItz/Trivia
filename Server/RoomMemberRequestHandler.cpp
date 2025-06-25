#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"


RoomMemberRequestHandler::RoomMemberRequestHandler(Room room, LoggedUser user, RequestHandlerFactory& factory)
	: m_room(room), m_user(user), m_roomManager(factory.getRoomManager()), m_handlerFactory(factory) { }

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
		result = leaveRoom(info);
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

RequestResult RoomMemberRequestHandler::leaveRoom(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	LeaveRoomResponse leaveRoomResponse = LeaveRoomResponse();

	switch (m_roomManager.getRoomState(m_room.getData().id))
	{
		case RoomStatus::OPEN:
			m_roomManager.getRoom(m_room.getData().id).removeUser(m_user);
			leaveRoomResponse.status = SUCCESS_CODE;
			std::cout << "User " << m_user.getUsername() << " left room successfully." << std::endl;
			result.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);
			break;

		case (RoomStatus)Status::FAIL:
			leaveRoomResponse.status = FAIL_CODE;
			std::cout << "User " << m_user.getUsername() << " failed to leave the room." << std::endl;
			result.newHandler = this;
			break;
	}

	result.response = JsonResponsePacketSerializer::serializeLeaveRoomResponse(leaveRoomResponse);

	return result;
}

RequestResult RoomMemberRequestHandler::getRoomState(RequestInfo info)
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