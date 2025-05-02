#pragma once
#include <string>
#include <vector>
#include <map>
using namespace std;

#include "Question.hpp"
#include "TestTemplate.hpp"

struct Stats {
    int corrects = 0;
    int incorrects = 0;
    int blanks = 0;

    double score() const;
};

class Test {
public:
    Test(vector<Question>* bank, string name, TestTemplate* tmpl = nullptr);

    void attend();
    void reportTest(const string& testName) const;
    void reportAll() const;
    void reportTests() const;
    void reportSubject(const string& subject) const;

    string getName() const;
    vector<pair<Question*, int>> userAnswers;

private:
    string name;
    vector<Question*> questions;

    vector<Question*> filterQuestions(vector<Question>* bank, const string& diff, const string& subj) const;
    vector<string> getSubjects(const vector<Question>* bank) const;
    Stats calculateGlobalStats(const vector<Question*>& questions) const;
    Stats calculateTestStats(const vector<pair<Question*, int>>& answers) const;
};
