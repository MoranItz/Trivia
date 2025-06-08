#include "RequestHandlerFactory.h"

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
	LoginRequestHandler* LoginReqHandler = new LoginRequestHandler(*this);
	return LoginReqHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
	return m_loginManager;
}
