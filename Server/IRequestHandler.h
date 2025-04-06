#pragma once

#include <string>
#include <vector>


typedef struct RequestInfo
{
	unsigned char id;
	time_t receivalTime;
	std::vector<unsigned char> buffer;

} RequestInfo;

typedef struct RequestResult
{
	char* response;
	IRequestHandler* newHandler;

} RequestResult;


class IRequestHandler
{
	bool isRequestRelevant(RequestInfo info);
	RequestResult handleRequest(RequestInfo info);
};

