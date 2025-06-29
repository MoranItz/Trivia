#pragma once

#define LOGIN_CODE 1
#define SIGNUP_CODE 2
#define LOGOUT_CODE 3

#define GETROOMS_CODE 4
#define PLAYERSINROOM_CODE 5

#define HIGHSCORE_CODE 6
#define PERSONALSTATS_CODE 7

#define JOIN_ROOM 8
#define CREATE_ROOM 9
#define CLOSE_ROOM 10
#define GET_ROOMSTATE 11
#define LEAVE_ROOM 12

#define START_GAME 13	
#define GET_GAMERESULTS 14
#define SUBMIT_ANSWER 15
#define GET_QUESTINO 16
#define LEAVE_GAME 17

#define ERROR_CODE 69

#define SUCCESS_CODE 104
#define FAIL_CODE 105

#include "json.hpp"
//#include "Room.h"

struct RoomData;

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
	std::vector<std::string> players;
};

struct getHighScoreResponse {
	unsigned int status;
	std::vector<std::string> statistics;
};

struct getPersonalStatsResponse {
	unsigned int status;
	std::vector<std::string> statistics;
};

struct JoinRoomResponse {
	unsigned int status;
};

struct CreateRoomResponse {
	unsigned int status;
};

struct CloseRoomResponse {
	unsigned int status;
};

struct StartGameResponse {
	unsigned int status;
};

struct GetRoomStateResponse {
	unsigned int status;
	bool hasGameBegan;
	std::vector<std::string> players;
	unsigned int questionCount;
	unsigned int answerTimeout;
};

struct LeaveRoomResponse {
	unsigned int status;
};

struct PlayerResults {
	std::string username;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	unsigned int averageAnswerTime;
};

struct GetGameResultsResponse {
	unsigned int status;
	std::vector<PlayerResults> results;
};

struct SubmitAnswerResponse {
	unsigned int status;
	unsigned int correctAnswerId;
};

struct GetQuestionResponse {
	unsigned int status;
	std::string question;
	std::map<unsigned int, std::string> answers;
};

struct LeaveGameResponse {
	unsigned int status;
};

enum class Status {
	OK,
	FAIL
};

class JsonResponsePacketSerializer
{

public:

	// User
	static std::vector<unsigned char> serializeLoginResponse(LoginResponse loginResponse);
	static std::vector<unsigned char> serializeSignUpResponse(SignupResponse signupResponse);
	static std::vector<unsigned char> serializeErrorResponse(ErrorResponse errorResponse);
	static std::vector<unsigned char> serializeLogoutResponse(LogoutResponse logoutResponse);

	// Room
	static std::vector<unsigned char> serializeGetRoomsResponse(GetRoomsResponse getRoomsResponse);
	static std::vector<unsigned char> serializeGetPlayersInRoomResponse(GetPlayersInRoomResponse getPlayersInRoomResponse);
	static std::vector<unsigned char> serializeJoinRoomResponse(JoinRoomResponse joinRoomResponse);
	static std::vector<unsigned char> serializeCreateRoomResponse(CreateRoomResponse createRoomResponse);
	static std::vector<unsigned char> serializeCloseRoomResponse(CloseRoomResponse closeRoomResponse);
	static std::vector<unsigned char> serializeGetRoomStateResponse(GetRoomStateResponse getRoomStateResponse);
	static std::vector<unsigned char> serializeLeaveRoomResponse(LeaveRoomResponse leaveRoomResponse);

	// Statistics
	static std::vector<unsigned char> serializegetHighScoreResponse(getHighScoreResponse getHighScoreResponse);
	static std::vector<unsigned char> serializegetPersonalStatsResponse(getPersonalStatsResponse getPersonalStatsResponse);

	// Game
	static std::vector<unsigned char> serializeStartGameResponse(StartGameResponse startGameResponse);
	static std::vector<unsigned char> serializeGetGameResultsResponse(GetGameResultsResponse getGameResultsResponse);
	static std::vector<unsigned char> serializeSubmitAnswerResponse(SubmitAnswerResponse submitAnswerResponse);
	static std::vector<unsigned char> serializeGetQuestionResponse(GetQuestionResponse getQuestionResponse);
	static std::vector<unsigned char> serializeGetLeaveGameResponse(LeaveGameResponse leaveGameResponse);
};