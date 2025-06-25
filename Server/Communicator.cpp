#include "Communicator.h"
#include <string>
#include <thread>
#include "LoginRequestHandler.h"

using std::string;

static const unsigned short PORT = 8826;

Communicator::Communicator(RequestHandlerFactory& factory) : m_handlerFactory(factory)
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
		IRequestHandler* requestHandler = new LoginRequestHandler(m_handlerFactory, m_handlerFactory.getLoginManager());
		m_clients[clientSocket] = requestHandler;
		std::cout << "--- SERVER LOGS ---" << std::endl;
		std::thread t_clientHandler(&Communicator::handleNewClient, this, clientSocket);
		t_clientHandler.detach();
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
	while (true)
	{
		try
		{
			char code[1];
			char len[4];

			int msgLen = 0;

			int bytesReceived = recv(client, code, sizeof(code), 0);

			if (bytesReceived <= 0)
			{
				std::cout << "User disconnected." << std::endl;
				string msg = "Goodbye!";
				send(client, msg.c_str(), msg.length(), 0);
				break;
			}

			bytesReceived = recv(client, len, sizeof(len), 0);

			msgLen |= len[0];
			msgLen |= len[1] << 8;
			msgLen |= len[2] << 16;
			msgLen |= len[3] << 24;

			std::vector<char> temp(msgLen);

			bytesReceived = recv(client, temp.data(), temp.size(), 0);

			std::vector<unsigned char> buffer(msgLen);

			for (int j = 0; j < msgLen; j++)
			{
				buffer[j] = (unsigned char)temp[j];
			}


			RequestInfo info = RequestInfo();
			info.id = (int)(unsigned char)code[0];
			info.receivalTime = time(0);
			info.buffer = buffer;

			if (m_clients[client]->isRequestRelevant(info))
			{
				RequestResult result = m_clients[client]->handleRequest(info);
				auto response = result.response;
				m_clients[client] = result.newHandler;
				string msg(response.begin(), response.end());
				send(client, msg.c_str(), msg.length(), 0);
			}
			else
			{
				ErrorResponse error;
				error.message = "Request is not relevant.";
				auto errMsg = JsonResponsePacketSerializer::serializeErrorResponse(error);
				string msg(errMsg.begin(), errMsg.end());
				send(client, msg.c_str(), msg.length(), 0);
			}
		}
		catch (const std::exception& e)
		{
			std::cerr << "Exception: " << e.what() << std::endl;
			ErrorResponse error;
			error.message = "Server Exception:" + std::string(e.what());
			auto errMsg = JsonResponsePacketSerializer::serializeErrorResponse(error);
			string msg(errMsg.begin(), errMsg.end());
			send(client, msg.c_str(), msg.length(), 0);
			break;
		}
		catch (...)
		{
			std::cerr << "Unhandled exception!" << std::endl;
			ErrorResponse error;
			error.message = "Server Exception: An unknown exception has occured.";
			auto errMsg = JsonResponsePacketSerializer::serializeErrorResponse(error);
			string msg(errMsg.begin(), errMsg.end());
			send(client, msg.c_str(), msg.length(), 0);
			break;
		}
	}
	closesocket(client);
	delete m_clients[client];
	m_clients.erase(client);
}
