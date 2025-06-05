#pragma once

#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "LoginManager.h"
#include "IDataBase.h"

class LoginRequestHandler;

class RequestHandlerFactory {

private:
	LoginManager m_loginManager;
	IDataBase* m_database;

public:

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();
};