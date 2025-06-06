#pragma once

#include <string>
#include "LoginRequestHandler.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Login request
typedef struct LoginRequest
{
	std::string username;
	std::string password;

} LoginRequest;

// Signup request
typedef struct SignupRequest
{
	std::string username;
	std::string password;
	std::string email;

} SignupRequest;

// GetPlayersInRoom request
typedef struct GetPlayersInRoomRequest
{
	unsigned int roomId;

} GetPlayersInRoomRequest;

// JoinRoom request
typedef struct JoinRoomRequest
{
	unsigned int roomId;

} JoinRoomRequest;

// CreateRoom request
typedef struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeout;

} CreateRoomRequest;


class JsonRequestPacketDeserializer
{
public:
	// Deserializing JSON strings to their appropriete structs

	// User
	static LoginRequest deserializeLoginRequest(std::vector<unsigned char> buffer);
	static SignupRequest deserializeSignupRequest(std::vector<unsigned char> buffer);

	// Room
	static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(std::vector<unsigned char> buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(std::vector<unsigned char> buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(std::vector<unsigned char> buffer);
};

