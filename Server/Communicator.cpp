#include "Communicator.h"
#include <string>
#include <thread>

using std::string;

static const unsigned short PORT = 8826;

Communicator::Communicator()
{
	WSADATA wsa_data = { };
	if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0)
		throw std::exception("WSAStartup Failed");

	m_serverSocket = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_serverSocket == INVALID_SOCKET)
	{
		std::cerr << WSAGetLastError() << std::endl;
		throw std::exception(__FUNCTION__ " - socket");
	}
	else
	{
		std::cerr << "Socket created: " << m_serverSocket << std::endl;
	}
}

Communicator::~Communicator()
{ 
	try
	{
		WSACleanup();
		::closesocket(m_serverSocket);
	}
	catch (...) {}
}

void Communicator::startHandleRequests()
{
	bindAndListen();

	while (true)
	{
		SOCKET clientSocket = ::accept(m_serverSocket, nullptr, nullptr);
		if (clientSocket == INVALID_SOCKET)
		{
			std::cerr << "Error accepting client connection: " << WSAGetLastError() << std::endl;
			continue;
		}
		handleNewClient(clientSocket);
	}
}

void Communicator::bindAndListen()
{
	struct sockaddr_in sa = { 0 };
	sa.sin_port = htons(PORT);
	sa.sin_family = AF_INET;
	sa.sin_addr.s_addr = htonl(INADDR_ANY);

	std::cerr << "m_serverSocket: " << m_serverSocket << std::endl;

	// again stepping out to the global namespace
	if (::bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
	{
		std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
		throw std::runtime_error("Failed to bind socket");
	}


	if (::listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception("Failed to listen in socket");
}

void Communicator::handleNewClient(const SOCKET client)
{
	// Create a new request handler for the client
	IRequestHandler* requestHandler = new LoginRequestHandler();
	m_clients[client] = requestHandler;
	// Start a new thread to handle the client's requests
	std::thread t([this, client]() {
		string msg = "Hello!";
		send(client, msg.c_str(), msg.length(), 0);
		std::cout << "Sent message: " + msg << std::endl;
		while (true)
		{
			char buffer[1024];
			int bytesReceived = recv(client, buffer, sizeof(buffer), 0);
			if (bytesReceived <= 0)
			{
				break; // Client disconnected
			}
			std::string message(buffer, bytesReceived);
			std::cout << "Received message: " << message << std::endl;
		}
		closesocket(client);
		delete m_clients[client];
		m_clients.erase(client);
		});
	t.detach();
}
