#pragma once
#include <iostream>
#include <vector>
#include "IDataBase.h"

class StatisticsManager
{
private:
	IDataBase* m_database;

public:
	std::vector<std::string> getHighScore() const;
	std::vector<std::string> getUserStatistics(std::string username) const;

};
