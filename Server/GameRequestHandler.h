#pragma once

#include "IRequestHandler.h"
#include "LoggedUser.h"
#include "GameManager.h"

class RequestHandlerFactory;

class GameRequestHandler :
    public IRequestHandler
{
public:

	GameRequestHandler(Game& game, LoggedUser user,RequestHandlerFactory& factory);

	bool isRequestRelevant(RequestInfo info);
	RequestResult handleRequest(RequestInfo info);

private:

    Game& m_game;
    LoggedUser m_user;
	GameManager& m_gameManager;
	RequestHandlerFactory& m_factory;

	RequestResult getQuestion(RequestInfo info);
	RequestResult submitAnswer(RequestInfo info);
	RequestResult getGameResults(RequestInfo info);
	RequestResult leaveGame(RequestInfo info);

};

