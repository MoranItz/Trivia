#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDataBase* m_db) : m_database(m_db) { }

std::vector<std::string> StatisticsManager::getHighScore() const
{
    return m_database->getHighScores();
}

std::vector<std::string> StatisticsManager::getUserStatistics(std::string username) const
{
    std::vector<std::string> stats;

    stats.push_back(std::to_string(m_database->getPlayerAverageAnswerTime(username)));
    stats.push_back(std::to_string(m_database->getNumOfCorrectAnswers(username)));
    stats.push_back(std::to_string(m_database->getNumOfTotalAnswers(username)));
    stats.push_back(std::to_string(m_database->getPlayerScore(username)));

    return stats;
}
