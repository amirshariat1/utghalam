#pragma once
#include <string>
#include <vector>
using namespace std;

struct QuestionTemplate {
    string subject;
    string difficulty;
    int count;

    QuestionTemplate(const string& spec);
};

class TestTemplate {
public:
    TestTemplate(string name, string spec);
    const string& getName() const;
    const vector<QuestionTemplate>& getTemplates() const;

private:
    string name;
    vector<QuestionTemplate> templates;
};
