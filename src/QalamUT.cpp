#include "QalamUT.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include<iomanip>

QalamUT::QalamUT(const string& file) {
    ifstream f(file);
    string line;
    getline(f, line);
    while (getline(f, line)) {
        stringstream ss(line);
        vector<string> fields;
        string field;
        while (getline(ss, field, ',')) fields.push_back(field);
        if (fields.size() != 8) continue;
        vector<string> opts = {fields[1], fields[2], fields[3], fields[4]};
        questionBank.emplace_back(fields[0], opts, stoi(fields[5]), fields[6], fields[7]);
    }
}

string QalamUT::extractQuotedName(const string& input, size_t& endPos) const {
    size_t start = input.find('\'');
    size_t end = input.find('\'', start + 1);
    endPos = end;
    if (start == string::npos || end == string::npos) return "";
    return input.substr(start + 1, end - start - 1);
}

void QalamUT::createTemplate(const string& input) {
    size_t endPos;
    string name = extractQuotedName(input, endPos);
    for (const auto& t : templates) {
        if (t.getName() == name) {
            cout << "Duplicate name: '" << name << "'\n";
            return;
        }
    }
    string spec = input.substr(endPos + 2);
    templates.emplace_back(name, spec);
    cout << "Template '" << name << "' was created successfully.\n";
}

void QalamUT::generateTest(const string& input) {
    size_t pos1, pos2;
    string testName = extractQuotedName(input, pos1);
    string remainder = input.substr(pos1 + 2);
    string tmplName = extractQuotedName(remainder, pos2);
    for (const auto& t : templates) {
        if (t.getName() == tmplName) {
            tests.emplace_back(&questionBank, testName, const_cast<TestTemplate*>(&t));
            cout << "Test '" << testName << "' was generated successfully.\n";
            return;
        }
    }
    cout << "Could not find template: '" << tmplName << "'\n";
}

void QalamUT::autoGenerate(const string& input) {
    size_t end;
    string testName = extractQuotedName(input, end);
    tests.emplace_back(&questionBank, testName, nullptr);
    cout << "Test '" << testName << "' was generated successfully.\n";
}

void QalamUT::attendTest(const string& input) {
    size_t end;
    string name = extractQuotedName(input, end);
    for (auto& t : tests) {
        if (t.getName() == name) {
            t.attend();
            attendedTests.push_back(&t);
            return;
        }
    }
    cout << "Could not find test: '" << name << "'\n";
}

void QalamUT::reportAll() const {
    cout << "Total report:\n";
    map<string, Stats> bySubject;
    Stats total;
    for (const auto& q : questionBank) {
        for (int a : q.getAnswers()) {
            auto& s = bySubject[q.getSubject()];
            if (a == q.getCorrect()) s.corrects++;
            else if (a == 0) s.blanks++;
            else s.incorrects++;
        }
    }
    for (const auto& subj_s : bySubject) {
        cout << subj_s.first << ": " << subj_s.second.corrects << " corrects, " << subj_s.second.incorrects
             << " incorrects and " << subj_s.second.blanks << " blanks. Score: "
             << fixed << setprecision(3) << subj_s.second.score() << "%.\n";
        total.corrects += subj_s.second.corrects;
        total.incorrects += subj_s.second.incorrects;
        total.blanks += subj_s.second.blanks;
    }
    cout << "Total results: " << total.corrects << " corrects, "
         << total.incorrects << " incorrects and " << total.blanks << " blanks.\n";
    cout << "Total score: " << fixed << setprecision(3) << total.score() << "%.\n";
}

void QalamUT::reportTest(const string& name) const {
    for (const auto& t : tests) {
        if (t.getName() == name) {
            t.reportTest(name);
            return;
        }
    }
    cout << "Could not find test: '" << name << "'\n";
}

void QalamUT::reportTests() const {
    cout << "Results per attended tests:\n";
    for (const auto* t : attendedTests) {
        t->reportTest(t->getName());
    }
}

void QalamUT::reportSubject(const string& subject) const {
    cout << "Results for " << subject << ":\n";
    vector<string> diffs = {"easy", "medium", "hard"};
    Stats total;
    for (const auto& diff : diffs) {
        Stats s;
        for (const auto& q : questionBank) {
            if (q.getSubject() == subject && q.getDifficulty() == diff) {
                for (int a : q.getAnswers()) {
                    if (a == q.getCorrect()) s.corrects++;
                    else if (a == 0) s.blanks++;
                    else s.incorrects++;
                }
            }
        }
        string cap = diff;
        cap[0] = toupper(cap[0]);
        cout << cap << ": " << s.corrects << " corrects, " << s.incorrects
             << " incorrects and " << s.blanks << " blanks.\n";
        total.corrects += s.corrects;
        total.incorrects += s.incorrects;
        total.blanks += s.blanks;
    }
    cout << "\nTotal score: " << fixed << setprecision(3) << total.score() << "%.\n";
}
