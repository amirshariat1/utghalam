#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <map>
using namespace std;

class question_template {
public:
    question_template(string temp) {
        size_t first_colon = temp.find(':');
        size_t second_colon = temp.find(':', first_colon + 1);
        subject = temp.substr(0, first_colon);
        difficulty = temp.substr(first_colon + 1, second_colon - first_colon - 1);
        count = atoi(temp.substr(second_colon + 1).c_str());
    }
    string get_subject() { return subject; }
    string get_diff() { return difficulty; }
    int get_count() { return count; }
private:
    string subject, difficulty;
    int count;
};

class test_template {
public:
    test_template(string name, string temp) {
        template_name = name;
        stringstream ss(temp);
        string temporary;
        while (ss >> temporary) q_type.push_back(question_template(temporary));
    }
    string get_name() { return template_name; }
    vector<question_template> get_test_questions_format() { return q_type; }
private:
    string template_name;
    vector<question_template> q_type;
};

class Question {
public:
    Question(string q, vector<string> opt, int corr, string diff, string subj)
        : text(q), options(opt), correct_answer(corr), difficulty(diff), subject(subj) {}
    int calc_priority() {
        int prio = 0;
        for (int ans : previous_answers) {
            if (ans == correct_answer) prio -= 2;
            else if (ans == 0) prio += 1;
            else prio += 3;
        }
        return prio;
    }
    string get_text() { return text; }
    int get_last_answer() { return previous_answers.back(); }
    vector<int> get_prev_ans() { return previous_answers; }
    string get_diff() { return difficulty; }
    string get_subject() { return subject; }
    int get_correct_ans() { return correct_answer; }
    vector<string> get_options() { return options; }
    void set_last_answer(int ans) { previous_answers.push_back(ans); }
    void replace_last_answer(int ans) { previous_answers.pop_back(); previous_answers.push_back(ans); }
private:
    string text, difficulty, subject;
    vector<string> options;
    int correct_answer;
    vector<int> previous_answers;
};

class test {
public:
    test(vector<Question> *bank, string test_name, test_template *_template = NULL) {
        name = test_name;
        if (_template) {
            for (auto it : _template->get_test_questions_format()) {
                vector<Question *> filtered = filter(bank, it.get_diff(), it.get_subject());
                sort(filtered.begin(), filtered.end(), [](Question *a, Question *b) {
                    return a->calc_priority() > b->calc_priority();
                });
                for (int i = 0; i < it.get_count(); i++) questions.push_back(filtered[i]);
            }
        } else {
            map<string, double> subj;
            vector<string> subjects;
            for (auto &q : *bank) {
                if (find(subjects.begin(), subjects.end(), q.get_subject()) == subjects.end())
                    subjects.push_back(q.get_subject());
            }
            for (auto &sub : subjects) {
                double total = 0, correct = 0;
                for (auto &q : *bank) {
                    if (q.get_subject() == sub) {
                        for (int ans : q.get_prev_ans()) {
                            if (ans == q.get_correct_ans()) correct++;
                            total++;
                        }
                    }
                }
                subj[sub] = (total == 0) ? 0 : correct / total;
            }
            vector<pair<string, double>> subj_vec(subj.begin(), subj.end());
            sort(subj_vec.begin(), subj_vec.end(), [](pair<string, double> a, pair<string, double> b) {
                return a.second < b.second;
            });
            string temp = subj_vec[0].first + ":easy:3 " + subj_vec[0].first + ":medium:2 " + subj_vec[0].first + ":hard:1 " +
                          subj_vec[1].first + ":easy:2 " + subj_vec[1].first + ":medium:1 " + subj_vec[1].first + ":hard:1";
            test_template auto_temp(test_name, temp);
            for (auto it : auto_temp.get_test_questions_format()) {
                vector<Question *> filtered = filter(bank, it.get_diff(), it.get_subject());
                sort(filtered.begin(), filtered.end(), [](Question *a, Question *b) {
                    return a->calc_priority() > b->calc_priority();
                });
                for (int i = 0; i < it.get_count(); i++) questions.push_back(filtered[i]);
            }
        }
    }
    string get_name() { return name; }
    void attend() {
        sort(questions.begin(), questions.end(), [](Question *a, Question *b) {
            if (a->get_subject() != b->get_subject()) return a->get_subject() < b->get_subject();
            return a->get_text() < b->get_text();
        });
        cout << name << ":\n\n";
        int counter = 1;
        bool flag = false;
        for (auto it = questions.begin(); it != questions.end();) {
            cout << counter << ") " << (*it)->get_text() << endl;
            for (int i = 0; i < 4; i++) {
                cout << "    " << (i + 1) << ". " << (*it)->get_options()[i];
                if (flag && (i + 1) == (*it)->get_last_answer()) cout << " <-";
                cout << endl;
            }
            string answer;
            cout << "Your answer: ";
            while (true) {
                getline(cin, answer);
                if (answer == "previous" && it == questions.begin()) {
                    cout << "Invalid answer, please try again.\nYour answer: ";
                    continue;
                }
                if (answer == "previous" || answer == "" || (answer >= "1" && answer <= "4")) break;
                cout << "Invalid answer, please try again.\nYour answer: ";
            }
            if (answer == "previous") {
                flag = true;
                it--;
                counter--;
                continue;
            }
            int ans = answer.empty() ? 0 : stoi(answer);
            if (flag) (*it)->replace_last_answer(ans);
            else (*it)->set_last_answer(ans);
            cout << "\n\n";
            it++;
            counter++;
            flag = false;
        }
        cout << "\n\nFinished " << name << ".\n";
    }
private:
    vector<Question *> filter(vector<Question> *bank, string diff, string subject) {
        vector<Question *> filtered;
        for (auto &q : *bank) {
            if ((diff.empty() || q.get_diff() == diff) && q.get_subject() == subject)
                filtered.push_back(&q);
        }
        return filtered;
    }
    string name;
    vector<Question *> questions;
};

class QalamUT {
public:
    QalamUT(string filePath) {
        ifstream file(filePath);
        string line;
        getline(file, line);
        while (getline(file, line)) {
            stringstream ss(line);
            string q, diff, subj, token;
            vector<string> opt(4);
            int corr;
            getline(ss, q, ',');
            for (int i = 0; i < 4; i++) getline(ss, opt[i], ',');
            getline(ss, token, ','); corr = stoi(token);
            getline(ss, diff, ',');
            getline(ss, subj, ',');
            Q_bank.push_back(Question(q, opt, corr, diff, subj));
        }
    }
    void create_template(string name, string s) {
        if (find_if(templates.begin(), templates.end(), [&](test_template &t) { return t.get_name() == name; }) != templates.end()) {
            cout << "Duplicate name: '" << name << "'\n";
            return;
        }
        templates.push_back(test_template(name, s));
        cout << "Template '" << name << "' was created successfully.\n";
    }
    void generate_test(string test_name, string template_name) {
        auto t = find_if(templates.begin(), templates.end(), [&](test_template &t) { return t.get_name() == template_name; });
        if (t == templates.end()) {
            cout << "Could not find template: '" << template_name << "'\n";
            return;
        }
        tests.push_back(test(&Q_bank, test_name, &(*t)));
        cout << "Test '" << test_name << "' was generated successfully.\n";
    }
    void attend_test(string test_name) {
        auto t = find_if(tests.begin(), tests.end(), [&](test &t) { return t.get_name() == test_name; });
        if (t == tests.end()) {
            cout << "Could not find test: '" << test_name << "'\n";
            return;
        }
        t->attend();
    }
    void auto_generate(string test_name) {
        tests.push_back(test(&Q_bank, test_name));
        cout << "Test '" << test_name << "' was generated successfully.\n";
    }
private:
    vector<Question> Q_bank;
    vector<test_template> templates;
    vector<test> tests;
};

int main() {
    QalamUT lotfali("questions.csv");
    return 0;
}