#include "GameManager.h"

Game GameManager::createGame(Room room)
{
	for (const auto& game : m_games)
	{
		if (game.getGameId() == room.getData().id)
		{
			throw std::exception("Game with this ID already exists.");
		}
	}

	m_games.push_back(Game(room));
}

void GameManager::deleteGame(unsigned int gameId)
{
	for (auto it = m_games.begin(); it != m_games.end(); ++it)
	{
		if (it->getGameId() == gameId)
		{
			m_games.erase(it);
			return;
		}
	}
	throw std::exception("Game with this ID does not exist.");
}
