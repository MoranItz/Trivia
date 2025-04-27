#include "LoginRequestHandler.h"

bool LoginRequestHandler::isRequestRelevant(RequestInfo info)
{
	if (info.id == LOGIN_CODE || info.id == SIGNUP_CODE)
	{
		return true;
	}
	return false;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo info)
{
	RequestResult result;

	auto buffer = info.buffer;

	LoginRequest login = JsonRequestPacketDeserializer::deserializeLoginRequest(buffer);

	std::cout << "Username: " << login.username << "\nPassword: " << login.password << std::endl;

	LoginResponse loginResponse = LoginResponse();
	loginResponse.status == 104;

	result.response = JsonResponsePacketSerializer::serializeLoginResponse(loginResponse);
	result.newHandler = nullptr;

	return result;
}
