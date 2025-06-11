#include "LoginRequestHandler.h"

LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& factory) : m_handlerFactory(factory) {
}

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
		case LOGIN_CODE:
		{
			result = login(info);
		}
		case SIGNUP_CODE:
		{
			result = signup(info);
		}
		case ERROR_CODE:
		{
			ErrorResponse errorResponse = ErrorResponse();
			errorResponse.message = "An error has occured!";

			result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
			result.newHandler = nullptr;
		}
	}

	return result;
}

RequestResult LoginRequestHandler::login(RequestInfo reqInfo)
{
	RequestResult result;
	auto buffer = reqInfo.buffer;

	LoginRequest login;
	login = JsonRequestPacketDeserializer::deserializeLoginRequest(buffer);

	std::cout << "Username: " << login.username << "\nPassword: " << login.password << std::endl;

	LoginResponse loginResponse = LoginResponse();

	switch (m_handlerFactory.getLoginManager().login(login.username, login.password))
	{
	case LoginStatus::OK:
		loginResponse.status = SUCCESS_CODE;
		result.newHandler = new MenuRequestHandler();
		break;

	case LoginStatus::FAIL:
		loginResponse.status = FAIL_CODE;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeLoginResponse(loginResponse);

	return result;
}

RequestResult LoginRequestHandler::signup(RequestInfo reqInfo)
{
	RequestResult result;
	auto buffer = reqInfo.buffer;

	SignupRequest signup;
	signup = JsonRequestPacketDeserializer::deserializeSignupRequest(buffer);

	std::cout << "Username: " << signup.username << "\nPassword: " << signup.password << "\nEmail: " << signup.email << std::endl;

	SignupResponse signupResponse = SignupResponse();

	switch (m_handlerFactory.getLoginManager().signup(signup.username, signup.password, signup.email))
	{
	case SignupStatus::OK:
		signupResponse.status = SUCCESS_CODE;
		result.newHandler = new MenuRequestHandler();
		break;

	case SignupStatus::FAIL:
		signupResponse.status = FAIL_CODE;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeSignUpResponse(signupResponse);

	return result;
}
