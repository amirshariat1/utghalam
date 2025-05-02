#include "Test.hpp"
#include <iostream>
#include <iomanip>
#include <set>
#include <algorithm>
#include <sstream>

double Stats::score() const {
    int total = corrects + incorrects + blanks;
    return total ? (double)corrects / total * 100 : 0.0;
}

static bool questionSort(const Question* a, const Question* b) {
    int pa = a->calculatePriority();
    int pb = b->calculatePriority();
    if (pa != pb) return pa > pb;
    return a->getText() < b->getText();
}

Test::Test(vector<Question>* bank, string name, TestTemplate* tmpl)
    : name(move(name)) {
    if (tmpl) {
        for (const auto& qt : tmpl->getTemplates()) {
            vector<Question*> filtered = filterQuestions(bank, qt.difficulty, qt.subject);
            sort(filtered.begin(), filtered.end(), questionSort);
            for (int i = 0; i < min(qt.count, (int)filtered.size()); ++i) {
                questions.push_back(filtered[i]);
            }
        }
    } else {
        vector<string> subjects = getSubjects(bank);
        map<string, double> subjectScores;
        for (const auto& sub : subjects) {
            double correct = 0, total = 0;
            for (const auto& q : *bank) {
                if (q.getSubject() == sub) {
                    for (int ans : q.getAnswers()) {
                        if (ans == q.getCorrect()) correct++;
                        total++;
                    }
                }
            }
            subjectScores[sub] = total ? correct / total : 0;
        }
        vector<pair<string, double>> sortedSubjects(subjectScores.begin(), subjectScores.end());
        sort(sortedSubjects.begin(), sortedSubjects.end(), [](const auto& a, const auto& b) {
            return a.second == b.second ? a.first < b.first : a.second < b.second;
        });
        string spec;
        if (sortedSubjects.size() >= 2) {
            spec = sortedSubjects[0].first + ":easy:3 " + sortedSubjects[0].first + ":medium:2 " + sortedSubjects[0].first + ":hard:1 "
                 + sortedSubjects[1].first + ":easy:2 " + sortedSubjects[1].first + ":medium:1 " + sortedSubjects[1].first + ":hard:1";
        } else if (sortedSubjects.size() == 1) {
            spec = sortedSubjects[0].first + ":easy:5 " + sortedSubjects[0].first + ":medium:3 " + sortedSubjects[0].first + ":hard:2";
        }
        TestTemplate autoTemp(this->name, spec);
        for (const auto& qt : autoTemp.getTemplates()) {
            vector<Question*> filtered = filterQuestions(bank, qt.difficulty, qt.subject);
            sort(filtered.begin(), filtered.end(), questionSort);
            for (int i = 0; i < min(qt.count, (int)filtered.size()); ++i) {
                questions.push_back(filtered[i]);
            }
        }
    }

    sort(questions.begin(), questions.end(), [](Question* a, Question* b) {
        if (a->getSubject() != b->getSubject()) return a->getSubject() < b->getSubject();
        return a->getText() < b->getText();
    });
}

void Test::attend() {
    cout << name << ":\n\n";
    auto it = questions.begin();
    int i = 1;
    map<Question*, int> current;
    userAnswers.clear();

    while (it != questions.end()) {
        Question* q = *it;
        cout << i << ") " << q->getText() << "\n";
        const auto& opts = q->getOptions();
        for (int j = 0; j < 4; ++j) {
            cout << "    " << j + 1 << ". " << opts[j];
            if (current[q] == j + 1) cout << " <-";
            cout << "\n";
        }

        cout << "Your answer: ";
        string input;
        while (true) {
            getline(cin, input);
            if (input == "previous") break;
            if (input.empty() || (input >= "1" && input <= "4")) break;
            cout << "Invalid answer, please try again.\nYour answer: ";
        }

        if (input == "previous") {
            if (it == questions.begin()) {
                cout << "Invalid answer, please try again.\nYour answer: ";
                continue;
            }
            --it;
            --i;
            userAnswers.pop_back();
            continue;
        }

        int ans = input.empty() ? 0 : stoi(input);
        current[q] = ans;
        userAnswers.emplace_back(q, ans);
        q->addAnswer(ans);
        cout << "\n";
        ++it;
        ++i;
    }

    cout << "Finished " << name << ".\n\n";
}

void Test::reportTest(const string& testName) const {
    cout << "Results for " << testName << ":\n";
    set<string> subjects;
    for (const auto& p : userAnswers)
        subjects.insert(p.first->getSubject());
    vector<string> sortedSubjects(subjects.begin(), subjects.end());
    sort(sortedSubjects.begin(), sortedSubjects.end());

    Stats total;
    for (const auto& subject : sortedSubjects) {
        vector<pair<Question*, int>> filtered;
        for (const auto& p : userAnswers)
            if (p.first->getSubject() == subject)
                filtered.push_back(p);
        Stats stats = calculateTestStats(filtered);
        cout << subject << ": " << stats.corrects << " corrects, "
             << stats.incorrects << " incorrects and " << stats.blanks
             << " blanks. Score: " << fixed << setprecision(3)
             << stats.score() << "%.\n";
        total.corrects += stats.corrects;
        total.incorrects += stats.incorrects;
        total.blanks += stats.blanks;
    }

    cout << "Total results: " << total.corrects << " corrects, "
         << total.incorrects << " incorrects and " << total.blanks << " blanks.\n";
    cout << "Total score: " << fixed << setprecision(3) << total.score() << "%.\n";
}

void Test::reportAll() const {
    cout << "Total report:\n";
    map<string, Stats> bySubject;
    Stats total;
    for (auto* q : questions) {
        for (int a : q->getAnswers()) {
            Stats& s = bySubject[q->getSubject()];
            if (a == q->getCorrect()) s.corrects++;
            else if (a == 0) s.blanks++;
            else s.incorrects++;
        }
    }
    for (const auto& [subj, s] : bySubject) {
        cout << subj << ": " << s.corrects << " corrects, " << s.incorrects
             << " incorrects and " << s.blanks << " blanks. Score: "
             << fixed << setprecision(3) << s.score() << "%.\n";
        total.corrects += s.corrects;
        total.incorrects += s.incorrects;
        total.blanks += s.blanks;
    }
    cout << "Total results: " << total.corrects << " corrects, "
         << total.incorrects << " incorrects and " << total.blanks << " blanks.\n";
    cout << "Total score: " << fixed << setprecision(3) << total.score() << "%.\n";
}

void Test::reportSubject(const string& subject) const {
    cout << "Results for " << subject << ":\n";
    vector<string> diffs = {"easy", "medium", "hard"};
    Stats total;
    for (const auto& d : diffs) {
        Stats s;
        for (auto* q : questions) {
            if (q->getSubject() == subject && q->getDifficulty() == d) {
                for (int a : q->getAnswers()) {
                    if (a == q->getCorrect()) s.corrects++;
                    else if (a == 0) s.blanks++;
                    else s.incorrects++;
                }
            }
        }
        string diffLabel = d;
        diffLabel[0] = toupper(diffLabel[0]);
        cout << diffLabel << ": " << s.corrects << " corrects, "
             << s.incorrects << " incorrects and " << s.blanks << " blanks.\n";
        total.corrects += s.corrects;
        total.incorrects += s.incorrects;
        total.blanks += s.blanks;
    }
    cout << "Total score: " << fixed << setprecision(3) << total.score() << "%.\n";
}

string Test::getName() const {
    return name;
}

vector<Question*> Test::filterQuestions(vector<Question>* bank, const string& diff, const string& subj) const {
    vector<Question*> result;
    for (auto& q : *bank) {
        if (q.getDifficulty() == diff && q.getSubject() == subj) {
            result.push_back(&q);
        }
    }
    return result;
}

vector<string> Test::getSubjects(const vector<Question>* bank) const {
    set<string> subjSet;
    for (const auto& q : *bank) {
        subjSet.insert(q.getSubject());
    }
    return vector<string>(subjSet.begin(), subjSet.end());
}

Stats Test::calculateGlobalStats(const vector<Question*>& questions) const {
    Stats stats;
    for (const auto& q : questions) {
        for (int ans : q->getAnswers()) {
            if (ans == q->getCorrect()) stats.corrects++;
            else if (ans == 0) stats.blanks++;
            else stats.incorrects++;
        }
    }
    return stats;
}

Stats Test::calculateTestStats(const vector<pair<Question*, int>>& answers) const {
    Stats stats;
    for (const auto& [q, ans] : answers) {
        if (ans == q->getCorrect()) stats.corrects++;
        else if (ans == 0) stats.blanks++;
        else stats.incorrects++;
    }
    return stats;
}
