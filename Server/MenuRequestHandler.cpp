#include "MenuRequestHandler.h"
#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"

MenuRequestHandler::MenuRequestHandler(RequestHandlerFactory& factory, LoggedUser user) : m_handlerFactory(factory), m_user(user) {}

bool MenuRequestHandler::isRequestRelevant(RequestInfo info)
{
	if (info.id == CREATE_ROOM || info.id == GETROOMS_CODE || info.id == PLAYERSINROOM_CODE || info.id == JOIN_ROOM
		|| info.id == HIGHSCORE_CODE || info.id == PERSONALSTATS_CODE || info.id == LOGOUT_CODE)
	{
		return true;
	}
	return false;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo info)
{
	RequestResult result;

	auto buffer = info.buffer;

	switch (info.id)
	{
	case LOGOUT_CODE:
	{
		result = logout(info);
		break;
	}
	case GETROOMS_CODE:
	{
		result = getRooms(info);
		break;
	}
	case PLAYERSINROOM_CODE:
	{
		result = getPlayersInRoom(info);
		break;
	}
	case HIGHSCORE_CODE:
	{
		result = getHighScores(info);
		break;
	}
	case PERSONALSTATS_CODE:
	{
		result = getPersonalStats(info);
		break;
	}
	case JOIN_ROOM:
	{
		result = joinRoom(info);
		break;
	}
	case CREATE_ROOM:
	{
		result = createRoom(info);
		break;
	}
	}

	return result;
}

RequestResult MenuRequestHandler::logout(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	LogoutResponse logoutResponse = LogoutResponse();

	switch (m_handlerFactory.getLoginManager().logout(m_user.getUsername()))
	{
	case Status::OK:
		logoutResponse.status = SUCCESS_CODE;
		std::cout << "User " << m_user.getUsername() << " logged out successfully." << std::endl;
		result.newHandler = m_handlerFactory.createLoginRequestHandler();
		break;

	case Status::FAIL:
		logoutResponse.status = FAIL_CODE;
		std::cout << "User " << m_user.getUsername() << " failed to log out." << std::endl;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeLogoutResponse(logoutResponse);

	return result;
}

RequestResult MenuRequestHandler::getRooms(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	GetRoomsResponse getRoomsResponse = GetRoomsResponse();

	getRoomsResponse.rooms = m_handlerFactory.getRoomManager().getRooms();
	getRoomsResponse.status = (unsigned int)Status::OK;

	result.newHandler = this;

	result.response = JsonResponsePacketSerializer::serializeGetRoomsResponse(getRoomsResponse);

	return result;
}

RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	GetPlayersInRoomRequest getPlayers;
	getPlayers = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(buffer);

	GetPlayersInRoomResponse getPlayersResponse = GetPlayersInRoomResponse();

	auto room = m_handlerFactory.getRoomManager().getRoom(getPlayers.roomId);
	auto users = room.getAllUsers();

	getPlayersResponse.players = users;

	result.newHandler = this;

	result.response = JsonResponsePacketSerializer::serializeGetPlayersInRoomResponse(getPlayersResponse);

	return result;
}

RequestResult MenuRequestHandler::getHighScores(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	getHighScoreResponse highScoreResponse = getHighScoreResponse();

	auto scores = m_handlerFactory.getStatisticsManager().getHighScore();
	highScoreResponse.statistics = scores;
	highScoreResponse.status = (unsigned int)Status::OK;

	result.newHandler = this;

	result.response = JsonResponsePacketSerializer::serializegetHighScoreResponse(highScoreResponse);

	return result;
}

RequestResult MenuRequestHandler::getPersonalStats(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	getPersonalStatsResponse personalStatsResponse = getPersonalStatsResponse();

	auto stats = m_handlerFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
	personalStatsResponse.statistics = stats;
	personalStatsResponse.status = (unsigned int)Status::OK;

	result.newHandler = this;

	result.response = JsonResponsePacketSerializer::serializegetPersonalStatsResponse(personalStatsResponse);

	return result;
}

RequestResult MenuRequestHandler::joinRoom(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;


	try
	{
		JoinRoomRequest joinRoom;
		joinRoom = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(buffer);

		JoinRoomResponse joinRoomResponse = JoinRoomResponse();

		switch (m_handlerFactory.getRoomManager().getRoom(joinRoom.roomId).getData().RoomStatus)
		{
		case RoomStatus::OPEN:

			if (m_handlerFactory.getRoomManager().getRoom(joinRoom.roomId).getAllUsers().size() ==
				m_handlerFactory.getRoomManager().getRoom(joinRoom.roomId).getData().maxPlayers)
			{
				joinRoomResponse.status = FAIL_CODE;
				std::cout << "User " << m_user.getUsername() << " failed to join room " << joinRoom.roomId << std::endl;
				result.newHandler = this;
				break;
			}
			joinRoomResponse.status = (unsigned int)RoomStatus::OPEN;
			m_handlerFactory.getRoomManager().getRoom(joinRoom.roomId).addUser(m_user);
			std::cout << "User " << m_user.getUsername() << " joined room " << joinRoom.roomId << std::endl;
			result.newHandler = m_handlerFactory.createRoomMemberRequestHandler(m_handlerFactory.getRoomManager().getRoom(joinRoom.roomId), m_user);
			break;

		case RoomStatus::CLOSED:
			joinRoomResponse.status = (unsigned int)RoomStatus::CLOSED;
			std::cout << "User " << m_user.getUsername() << " failed to join room " << joinRoom.roomId << std::endl;
			result.newHandler = this;
			break;

		case RoomStatus::IN_PROGRESS:
			joinRoomResponse.status = (unsigned int)RoomStatus::IN_PROGRESS;
			std::cout << "User " << m_user.getUsername() << " failed to join room " << joinRoom.roomId << std::endl;
			result.newHandler = this;
			break;
		}

		result.response = JsonResponsePacketSerializer::serializeJoinRoomResponse(joinRoomResponse);
	}
	catch (std::exception& e)
	{
		ErrorResponse errorResponse = ErrorResponse();
		errorResponse.message = "Room doesn't exist!";

		result.newHandler = this;

		result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
	}


	return result;
}

RequestResult MenuRequestHandler::createRoom(RequestInfo info)
{
	RequestResult result;
	auto buffer = info.buffer;

	CreateRoomRequest createRoom;
	createRoom = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(buffer);

	CreateRoomResponse createRoomResponse = CreateRoomResponse();

	RoomData roomData = RoomData();
	roomData.name = createRoom.roomName;
	roomData.maxPlayers = createRoom.maxUsers;
	roomData.numOfQuestionsInGame = createRoom.questionCount;
	roomData.timePerQuestion = createRoom.answerTimeout;
	roomData.RoomStatus = RoomStatus::OPEN;
	roomData.id = createRoom.roomId;

	switch (m_handlerFactory.getRoomManager().createRoom(m_user, roomData))
	{
	case Status::OK:
		createRoomResponse.status = SUCCESS_CODE;
		std::cout << "User " << m_user.getUsername() << " created room " << roomData.id << " successfully." << std::endl;
		result.newHandler = m_handlerFactory.createRoomAdminRequestHandler(Room(m_handlerFactory.getRoomManager().getRoom(roomData.id)), m_user);
		break;

	case Status::FAIL:
		createRoomResponse.status = FAIL_CODE;
		std::cout << "User " << m_user.getUsername() << " failed to create a room." << std::endl;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeCreateRoomResponse(createRoomResponse);

	return result;
}
