#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"

LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& factory, LoginManager& manager) : m_handlerFactory(factory), m_loginManager(manager) {}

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
		break;
	}
	case SIGNUP_CODE:
	{
		result = signup(info);
		break;
	}
	case ERROR_CODE:
	{
		ErrorResponse errorResponse = ErrorResponse();
		errorResponse.message = "An error has occured!";

		result.response = JsonResponsePacketSerializer::serializeErrorResponse(errorResponse);
		result.newHandler = nullptr;
		break;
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
	case Status::OK:
		loginResponse.status = SUCCESS_CODE;
		std::cout << "LOGIN SUCCESSFUL!" << std::endl;
		result.newHandler = m_handlerFactory.createMenuRequestHandler(LoggedUser(login.username));
		break;

	case Status::FAIL:
		loginResponse.status = FAIL_CODE;
		std::cout << "LOGIN FAILED!" << std::endl;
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
	case Status::OK:
		signupResponse.status = SUCCESS_CODE;
		std::cout << "SIGNUP SUCCESSFUL!" << std::endl;
		result.newHandler = m_handlerFactory.createMenuRequestHandler(LoggedUser(signup.username));
		break;

	case Status::FAIL:
		signupResponse.status = FAIL_CODE;
		std::cout << "SIGNUP FAILED!" << std::endl;
		result.newHandler = this;
		break;
	}

	result.response = JsonResponsePacketSerializer::serializeSignUpResponse(signupResponse);

	return result;
}
