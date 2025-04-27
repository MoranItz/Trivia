#pragma once
#include "IRequestHandler.h"
//#include "JsonRequestPacketSerializer.h"

#define LOGIN_REQ 1
#define SIGNUP_REQ 2

class LoginRequestHandler : public IRequestHandler
{
public:
	bool isRequestRelevant(RequestInfo info) override;
	RequestResult handleRequest(RequestInfo info) override;
};

