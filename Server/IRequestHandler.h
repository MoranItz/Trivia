#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class IRequestHandler;

typedef struct RequestInfo
{
	unsigned char id;
	time_t receivalTime;
	std::vector<unsigned char> buffer;

} RequestInfo;

typedef struct RequestResult
{
	std::vector<unsigned char> response;
	IRequestHandler* newHandler;

} RequestResult;


class IRequestHandler
{
public:
	IRequestHandler() = default;

	virtual bool isRequestRelevant(RequestInfo info) = 0;
	virtual RequestResult handleRequest(RequestInfo info) = 0;
};

