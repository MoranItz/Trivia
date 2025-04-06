#pragma once

#include <string>
#include "LoginRequestHandler.h"
#include <nlohmann/json.hpp>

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


class JsonRequestPacketDeserializer
{
public:

	// Deserializing JSON strings to their appropriete structs
	static LoginRequest deserializeLoginRequest(const std::string& json);
	static SignupRequest deserializeSignupRequest(const std::string& json);	
};

