#pragma once

#include "Communicator.h"
#include "IDataBase.h"
#include "RequestHandlerFactory.h"

class TriviaServer
{
public:
	TriviaServer(IDataBase* db);
	~TriviaServer();

	void run();

private:
	IDataBase* m_database;
	RequestHandlerFactory m_handlerFactory;
	Communicator m_communicator;
};
