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
	json j = json::parse(buffer.begin() + 5, buffer.end());

	signupRequest.username = j["username"];
	signupRequest.password = j["password"];
	signupRequest.email = j["email"];

	return signupRequest;
}