#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"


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

	switch (m_room.removeUser(m_user))
	{
		case Status::OK:
			leaveRoomResponse.status = SUCCESS_CODE;
			std::cout << "User " << m_user.getUsername() << " Closed room successfully." << std::endl;
			result.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);
			break;

			case Status::FAIL:
				leaveRoomResponse.status = FAIL_CODE;
				std::cout << "User " << m_user.getUsername() << " failed to close the room." << std::endl;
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

	switch (m_roomManager.getRoomState(m_room.getData().RoomStatus))
	{
		case unsigned int(Status::OK) :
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