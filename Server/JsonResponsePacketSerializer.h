#pragma once

#define LOGIN_CODE 1
#define SIGNUP_CODE 2
#define ERROR_CODE 69

#include "json.hpp"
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

class JsonResponsePacketSerializer
{

public:

	unsigned char* longToBytes(unsigned long n);

	std::vector<unsigned char> serializeLoginResponse(LoginResponse loginResponse);
	std::vector<unsigned char> serializeSignUpResponse(SignupResponse signupResponse);
	std::vector<unsigned char> serializeErrorResponse(ErrorResponse errorResponse);
};