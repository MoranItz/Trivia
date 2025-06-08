#include "TriviaServer.h"
#include <thread>
#include <string>

TriviaServer::TriviaServer() : m_communicator(m_handlerFactory), m_database(), m_handlerFactory() {}

TriviaServer::~TriviaServer() {}

void TriviaServer::run()
{

	// Start listening for incoming connections
	std::thread t_connector(&Communicator::startHandleRequests, std::ref(m_communicator));
	t_connector.detach();

	// Get into an endless loop, listen to std::cin for user console input
	while (true)
	{
		std::string command;
		std::getline(std::cin, command);
		
		if (command == "EXIT")
		{
			break;
		}
		else
		{
			std::cout << "Unknown command: " << command << std::endl;
		}
	}
}
