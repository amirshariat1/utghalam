#pragma once
#include <string>
#include <vector>
using namespace std;

#include "Question.hpp"
#include "TestTemplate.hpp"
#include "Test.hpp"

class QalamUT {
public:
    QalamUT(const string& file);

    void createTemplate(const string& input);
    void generateTest(const string& input);
    void autoGenerate(const string& input);
    void attendTest(const string& input);
    void reportAll() const;
    void reportTest(const string& name) const;
    void reportTests() const;
    void reportSubject(const string& subject) const;

private:
    vector<Question> questionBank;
    vector<TestTemplate> templates;
    vector<Test> tests;
    vector<const Test*> attendedTests;

    string extractQuotedName(const string& input, size_t& endPos) const;
};
