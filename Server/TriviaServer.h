#pragma once

#include "Communicator.h"
#include "IDataBase.h"

class TriviaServer
{
public:
	TriviaServer();
	~TriviaServer();

	void run();

private:
	IDataBase* m_database;
	Communicator m_communicator;
};
