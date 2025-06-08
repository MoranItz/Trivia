#include "Question.h"

Question::Question(const std::string& question, const std::string& ans1, const std::string& ans2, const std::string& ans3, const std::string& ans4, unsigned int ansId)
{
    m_question = question;
    m_possibleAnswers.push_back(ans1);
    m_possibleAnswers.push_back(ans2);
    m_possibleAnswers.push_back(ans3);
    m_possibleAnswers.push_back(ans4);
    m_answerId = ansId;
}

std::string Question::getQuestion() const
{
    return m_question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
    return m_possibleAnswers;
}

int Question::getCorrectAnswerId() const
{
    return m_answerId;
}
