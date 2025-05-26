#include "RequestHandlerFactory.h"

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
	LoginRequestHandler* LoginReqHandler = new LoginRequestHandler;
	return LoginReqHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
	return m_loginManager;
}
