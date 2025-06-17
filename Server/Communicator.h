#pragma once

#include <iostream>
#include <WinSock2.h>
#include <map>

#include "IRequestHandler.h"
//#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

class Communicator
{
public:
	Communicator(RequestHandlerFactory& factory);
	~Communicator();


	void startHandleRequests();

private:
	SOCKET m_serverSocket;
	std::map<SOCKET, IRequestHandler*> m_clients;
	RequestHandlerFactory& m_handlerFactory;

	void bindAndListen();
	void handleNewClient(const SOCKET client);
};

