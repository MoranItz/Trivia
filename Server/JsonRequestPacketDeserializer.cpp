#include "JsonRequestPacketDeserializer.h"

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(std::vector<unsigned char> buffer)
{
	LoginRequest loginRequest;
	json j = json::parse(buffer.begin(), buffer.end());

	loginRequest.username = j["username"];
	loginRequest.password = j["password"];

	return loginRequest;
}

SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(std::vector<unsigned char> buffer)
{
	SignupRequest signupRequest;
	json j = json::parse(buffer.begin(), buffer.end());

	signupRequest.username = j["username"];
	signupRequest.password = j["password"];
	signupRequest.email = j["email"];

	return signupRequest;
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(std::vector<unsigned char> buffer)
{
	GetPlayersInRoomRequest getPlayersInRoomRequest;
	json j = json::parse(buffer.begin(), buffer.end());

	getPlayersInRoomRequest.roomId = j["roomId"];

	return getPlayersInRoomRequest;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(std::vector<unsigned char> buffer)
{
	JoinRoomRequest joinRoomRequest;
	json j = json::parse(buffer.begin(), buffer.end());

	joinRoomRequest.roomId = j["roomId"];

	return joinRoomRequest;
}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(std::vector<unsigned char> buffer)
{
	CreateRoomRequest createRoomRequest;
	json j = json::parse(buffer.begin(), buffer.end());

	createRoomRequest.roomName = j["roomName"];
	createRoomRequest.maxUsers = j["maxUsers"];
	createRoomRequest.questionCount = j["questionCount"];
	createRoomRequest.answerTimeout = j["answerTimeout"];
	createRoomRequest.roomId = j["roomId"];

	return createRoomRequest;
}
