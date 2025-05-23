#pragma once

#define LOGIN_CODE 1
#define SIGNUP_CODE 2
#define ERROR_CODE 69

#define SUCCESS_CODE 104

#include "json.hpp"
#include "Room.h"
#include <string>
#include <vector>

using json = nlohmann::json;

struct LoginResponse {
	unsigned int status;
};

struct SignupResponse {
	unsigned int status;
};

struct ErrorResponse {
	std::string message;
};

struct LogoutResponse {
	unsigned int status;
};

struct GetRoomsResponse {
	unsigned int status;
	std::vector<RoomData> rooms;
};

struct GetPlayersInRoomResponse {
	std::vector<string> players;
};

struct getHighScoreResponse {
	unsigned int status;
	std::vector<string> statistics;
};

struct getPersonalStatsResponse {
	unsigned int status;
	std::vector<string> statistics;
};

struct JoinRoomResponse {
	unsigned int status;
};

struct CreateRoomResponse {
	unsigned int status;
};

class JsonResponsePacketSerializer
{

public:

	static std::vector<unsigned char> serializeLoginResponse(LoginResponse loginResponse);
	static std::vector<unsigned char> serializeSignUpResponse(SignupResponse signupResponse);
	static std::vector<unsigned char> serializeErrorResponse(ErrorResponse errorResponse);
	static std::vector<unsigned char> serializeLogoutResponse(LogoutResponse logoutResponse);
	static std::vector<unsigned char> serializeGetRoomsResponse(GetRoomsResponse getRoomsResponse);
	static std::vector<unsigned char> serializeGetPlayersInRoomResponse(GetPlayersInRoomResponse getPlayersInRoomResponse);
	static std::vector<unsigned char> serializeJoinRoomResponse(JoinRoomResponse joinRoomResponse);
	static std::vector<unsigned char> serializeCreateRoomResponse(CreateRoomResponse createRoomResponse);
	static std::vector<unsigned char> serializegetHighScoreResponse(getHighScoreResponse getHighScoreResponse);
	static std::vector<unsigned char> serializegetPersonalStatsResponse(getPersonalStatsResponse getPersonalStatsResponse);
};