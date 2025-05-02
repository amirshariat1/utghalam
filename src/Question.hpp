#pragma once
#include <string>
#include <vector>
using namespace std;

class Question {
public:
    Question(string text, vector<string> options, int correct, string difficulty, string subject);
    int calculatePriority() const;

    const string& getText() const;
    const string& getSubject() const;
    const string& getDifficulty() const;
    const vector<string>& getOptions() const;
    int getCorrect() const;
    const vector<int>& getAnswers() const;

    void addAnswer(int answer);
    void replaceLastAnswer(int answer);

private:
    string text;
    vector<string> options;
    int correct;
    string difficulty;
    string subject;
    vector<int> answers;
};
