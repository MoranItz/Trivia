#include "Game.h"

void Game::submitGameStatsToDB(GameData data, IDataBase* db)
{
	db->submitGameStatistics(data);
}

Game::Game(Room room)
{
	m_gameId = room.getData().id;
	m_questions = SqliteDatabase().getQuestions(room.getData().numOfQuestionsInGame);

	for (const auto& user : room.getAllUsers())
	{
		m_players[user] = GameData();
		m_players[user].currentQuestion = m_questions[0]; // Assign the first question to each player
		m_players[user].correctAnswerCount = 0;
		m_players[user].wrongAnswerCount = 0;
		m_players[user].averageAnswerTime = 0; // Initialize average answer time
	}
}

Question Game::getQuestionForUser(LoggedUser user)
{
	return m_players[user].currentQuestion;
}

void Game::submitAnswer(LoggedUser user, int answerId)
{
	if (answerId == m_players[user].currentQuestion.getCorrectAnswerId())
	{
		m_players[user].correctAnswerCount++;
	}
	else
	{
		m_players[user].wrongAnswerCount++;
	}
}

void Game::removePlayer(LoggedUser user)
{
	m_players.erase(user);
}

unsigned int Game::getGameId() const
{
	return m_gameId;
}
