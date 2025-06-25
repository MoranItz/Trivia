#pragma once
#include <string>
#include <vector>

class Question
{
private:
	std::string m_question;
	std::vector<std::string> m_possibleAnswers;
	unsigned int m_answerId;

public:
	Question(const std::string& question, const std::string& ans1, const std::string& ans2, const std::string& ans3
		, const std::string& ans4, unsigned int ansId);
	Question() = default;

	std::string getQuestion() const;
	std::vector<std::string> getPossibleAnswers() const;
	int getCorrectAnswerId() const;

};

