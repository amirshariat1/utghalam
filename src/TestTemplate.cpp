#include "TestTemplate.hpp"
#include <sstream>

QuestionTemplate::QuestionTemplate(const string& token) {
    auto p1 = token.find(':');
    auto p2 = token.find(':', p1 + 1);
    subject = token.substr(0, p1);
    difficulty = token.substr(p1 + 1, p2 - p1 - 1);
    count = stoi(token.substr(p2 + 1));
}

TestTemplate::TestTemplate(string name, string spec)
    : name(move(name)) {
    stringstream ss(move(spec));
    string tok;
    while (ss >> tok) {
        templates.emplace_back(tok);
    }
}

const string& TestTemplate::getName() const { return name; }
const vector<QuestionTemplate>& TestTemplate::getTemplates() const { return templates; }
