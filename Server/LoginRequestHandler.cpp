#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"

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

	switch (info.id)
	{
		case 1:
		{
			LoginRequest login;
			login = JsonRequestPacketDeserializer::deserializeLoginRequest(buffer);

			std::cout << "Username: " << login.username << "\nPassword: " << login.password << std::endl;

			LoginResponse loginResponse = LoginResponse();
			loginResponse.status = SUCCESS_CODE;

			result.response = JsonResponsePacketSerializer::serializeLoginResponse(loginResponse);
			result.newHandler = this;

			return result;
		}
		case 2:
		{
			SignupRequest signup;
			signup = JsonRequestPacketDeserializer::deserializeSignupRequest(buffer);

			std::cout << "Username: " << signup.username << "\nPassword: " << signup.password << "\nEmail: " << signup.email << std::endl;

			SignupResponse signupResponse = SignupResponse();
			signupResponse.status = SUCCESS_CODE;

			result.response = JsonResponsePacketSerializer::serializeSignUpResponse(signupResponse);
			result.newHandler = this;

			return result;
		}
		case 69:
			ErrorResponse errorResponse = ErrorResponse();
			errorResponse.message = "An error has occured!";

			result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
			result.newHandler = this;
			return result;
	}
}

RequestResult LoginRequestHandler::login(RequestInfo reqInfo)
{
	return RequestResult();
}

RequestResult LoginRequestHandler::signup(RequestInfo reqInfo)
{
	return RequestResult();
}
