#pragma once

#include "Communicator.h"

class TriviaServer
{
public:
	TriviaServer();
	~TriviaServer();

	void run();

private:
	Communicator m_communicator;
};

