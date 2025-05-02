#include "Question.hpp"

Question::Question(string text, vector<string> options, int correct, string difficulty, string subject)
    : text(move(text)), options(move(options)), correct(correct), difficulty(move(difficulty)), subject(move(subject)) {}

int Question::calculatePriority() const {
    int prio = 0;
    for (int a : answers) {
        if (a == correct) prio -= 2;
        else if (a == 0) prio += 1;
        else prio += 3;
    }
    return prio;
}

const string& Question::getText() const { return text; }
const string& Question::getSubject() const { return subject; }
const string& Question::getDifficulty() const { return difficulty; }
const vector<string>& Question::getOptions() const { return options; }
int Question::getCorrect() const { return correct; }
const vector<int>& Question::getAnswers() const { return answers; }

void Question::addAnswer(int answer) { answers.push_back(answer); }
void Question::replaceLastAnswer(int answer) { if (!answers.empty()) answers.back() = answer; }
