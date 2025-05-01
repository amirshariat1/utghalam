#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <map>
using namespace std;

class QuestionTemplate {
public:
    QuestionTemplate(string temp) {
        size_t first_colon = temp.find(':');
        size_t second_colon = temp.find(':', first_colon + 1);
        if (first_colon == string::npos || second_colon == string::npos) {
            subject = difficulty = "";
            count = 0;
            return;
        }
        subject = temp.substr(0, first_colon);
        difficulty = temp.substr(first_colon + 1, second_colon - first_colon - 1);
        count = stoi(temp.substr(second_colon + 1));
    }
    string get_subject() { return subject; }
    string get_difficulty() { return difficulty; }
    int get_count() { return count; }
private:
    string subject, difficulty;
    int count;
};

class TestTemplate {
public:
    TestTemplate(string name, string temp) : name(name) {
        stringstream ss(temp);
        string token;
        while (ss >> token) {
            templates.push_back(QuestionTemplate(token));
        }
    }
    string get_name() { return name; }
    vector<QuestionTemplate> get_templates() { return templates; }
private:
    string name;
    vector<QuestionTemplate> templates;
};

class Question {
public:
    Question(string q, vector<string> opt, int corr, string diff, string subj)
        : text(q), options(opt), correct(corr), difficulty(diff), subject(subj) {}
    int calc_priority() {
        int prio = 0;
        for (int ans : answers) {
            if (ans == correct) prio -= 2;
            else if (ans == 0) prio += 1;
            else prio += 3;
        }
        return prio;
    }
    string get_text() { return text; }
    string get_subject() { return subject; }
    string get_difficulty() { return difficulty; }
    vector<string> get_options() { return options; }
    int get_correct() { return correct; }
    vector<int> get_answers() { return answers; }
    void add_answer(int ans) { answers.push_back(ans); }
    void replace_last_answer(int ans) { answers.back() = ans; }
private:
    string text, difficulty, subject;
    vector<string> options;
    int correct;
    vector<int> answers;
};

bool q_sort(Question* a, Question* b) {
    int pa = a->calc_priority(), pb = b->calc_priority();
    if (pa != pb) return pa > pb;
    if (a->get_text().size() != b->get_text().size()) return a->get_text().size() < b->get_text().size();
    return a->get_text() < b->get_text();
}

class Test {
public:
    Test(vector<Question>* bank, string n, TestTemplate* t = nullptr) : name(n) {
        if (t) {
            for (auto& qt : t->get_templates()) {
                vector<Question*> filtered = filter(bank, qt.get_difficulty(), qt.get_subject());
                sort(filtered.begin(), filtered.end(), q_sort);
                for (int i = 0; i < min(qt.get_count(), (int)filtered.size()); i++) {
                    questions.push_back(filtered[i]);
                }
            }
        } else {
            vector<string> subjects;
            for (auto& q : *bank) {
                if (find(subjects.begin(), subjects.end(), q.get_subject()) == subjects.end()) {
                    subjects.push_back(q.get_subject());
                }
            }
            map<string, double> subj_scores;
            for (auto& sub : subjects) {
                double correct = 0, total = 0;
                for (auto& q : *bank) {
                    if (q.get_subject() == sub) {
                        for (int ans : q.get_answers()) {
                            if (ans == q.get_correct()) correct++;
                            total++;
                        }
                    }
                }
                subj_scores[sub] = total ? correct / total : 0;
            }
            vector<pair<string, double>> subj_vec(subj_scores.begin(), subj_scores.end());
            sort(subj_vec.begin(), subj_vec.end(), [](auto a, auto b) {
                return a.second == b.second ? a.first < b.first : a.second < b.second;
            });
            string temp;
            if (subj_vec.size() >= 2) {
                temp = subj_vec[0].first + ":easy:3 " + subj_vec[0].first + ":medium:2 " + subj_vec[0].first + ":hard:1 " +
                       subj_vec[1].first + ":easy:2 " + subj_vec[1].first + ":medium:1 " + subj_vec[1].first + ":hard:1";
            } else if (subj_vec.size() == 1) {
                temp = subj_vec[0].first + ":easy:5 " + subj_vec[0].first + ":medium:3 " + subj_vec[0].first + ":hard:2";
            }
            TestTemplate auto_temp(name, temp);
            for (auto& qt : auto_temp.get_templates()) {
                vector<Question*> filtered = filter(bank, qt.get_difficulty(), qt.get_subject());
                sort(filtered.begin(), filtered.end(), q_sort);
                for (int i = 0; i < min(qt.get_count(), (int)filtered.size()); i++) {
                    questions.push_back(filtered[i]);
                }
            }
        }
    }
    string get_name() { return name; }
    void attend() {
        sort(questions.begin(), questions.end(), [](Question* a, Question* b) {
            return a->get_subject() == b->get_subject() ? a->get_text() < b->get_text() : a->get_subject() < b->get_subject();
        });
        cout << name << ":" << endl << endl;
        int i = 1;
        bool prev = false;
        auto it = questions.begin();
        while (it != questions.end()) {
            cout << i << ") " << (*it)->get_text() << endl;
            for (int j = 0; j < 4; j++) {
                cout << "    " << (j + 1) << ". " << (*it)->get_options()[j];
                if (prev && !(*it)->get_answers().empty() && (*it)->get_answers().back() == j + 1) cout << " <-";
                cout << endl;
            }
            cout << "Your answer: ";
            string ans;
            while (true) {
                getline(cin, ans);
                if (ans == "previous" && it == questions.begin()) {
                    cout << "Invalid answer, please try again." << endl << "Your answer: ";
                    continue;
                }
                if (ans == "previous" || ans.empty() || (ans >= "1" && ans <= "4")) break;
                cout << "Invalid answer, please try again." << endl << "Your answer: ";
            }
            if (ans == "previous") {
                prev = true;
                it--;
                i--;
                continue;
            }
            int answer = ans.empty() ? 0 : stoi(ans);
            if (prev && !(*it)->get_answers().empty()) (*it)->replace_last_answer(answer);
            else (*it)->add_answer(answer);
            cout << endl << endl;
            it++;
            i++;
            prev = false;
        }
        cout << "Finished " << name << "." << endl;
    }
private:
    vector<Question*> filter(vector<Question>* bank, string diff, string subj) {
        vector<Question*> result;
        for (auto& q : *bank) {
            if (q.get_difficulty() == diff && q.get_subject() == subj) {
                result.push_back(&q);
            }
        }
        return result;
    }
    string name;
    vector<Question*> questions;
};

class QalamUT {
public:
    QalamUT(string file) {
        ifstream f(file);
        string line;
        getline(f, line); // Skip header
        while (getline(f, line)) {
            stringstream ss(line);
            vector<string> fields;
            string field;
            while (getline(ss, field, ',')) fields.push_back(field);
            if (fields.size() != 8) continue;
            vector<string> opts = {fields[1], fields[2], fields[3], fields[4]};
            questions.push_back(Question(fields[0], opts, stoi(fields[5]), fields[6], fields[7]));
        }
    }
    void create_template(string name, string temp) {
        for (auto& t : templates) {
            if (t.get_name() == name) {
                cout << "Duplicate name: '" << name << "'" << endl;
                return;
            }
        }
        templates.push_back(TestTemplate(name, temp));
        cout << "Template '" << name << "' was created successfully." << endl;
    }
    void generate_test(string test_name, string temp_name) {
        TestTemplate* temp = nullptr;
        for (auto& t : templates) {
            if (t.get_name() == temp_name) {
                temp = &t;
                break;
            }
        }
        if (!temp) {
            cout << "Could not find template: '" << temp_name << "'" << endl;
            return;
        }
        tests.push_back(Test(&questions, test_name, temp));
        cout << "Test '" << test_name << "' was generated successfully." << endl;
    }
    void auto_generate(string test_name) {
        tests.push_back(Test(&questions, test_name));
        cout << "Test '" << test_name << "' was generated successfully." << endl;
    }
    void attend(string test_name) {
        Test* t = nullptr;
        for (auto& test : tests) {
            if (test.get_name() == test_name) {
                t = &test;
                break;
            }
        }
        if (!t) {
            cout << "Could not find test: '" << test_name << "'" << endl;
            return;
        }
        t->attend();
    }
private:
    vector<Question> questions;
    vector<TestTemplate> templates;
    vector<Test> tests;
};

int main() {
    QalamUT qalam("questions.csv");
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        string cmd;
        ss >> cmd;
        if (cmd == "create_template") {
            string name, temp;
            ss >> name;
            getline(ss, temp);
            qalam.create_template(name.substr(1, name.size() - 2), temp.substr(1));
        } else if (cmd == "generate_test") {
            string test_name, temp_name;
            ss >> test_name >> temp_name;
            qalam.generate_test(test_name.substr(1, test_name.size() - 2), temp_name.substr(1, temp_name.size() - 2));
        } else if (cmd == "auto_generate") {
            string test_name;
            ss >> test_name;
            qalam.auto_generate(test_name.substr(1, test_name.size() - 2));
        } else if (cmd == "attend") {
            string test_name;
            ss >> test_name;
            qalam.attend(test_name.substr(1, test_name.size() - 2));
        }
    }
    return 0;
}