#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <string>
#include <iomanip>

using namespace std;

struct Stats {
    int corrects = 0;
    int incorrects = 0;
    int blanks = 0;
    double score() const {
        int total = corrects + incorrects + blanks;
        return total ? (double)corrects / total * 100 : 0;
    }
};

class QuestionTemplate {
public:
    QuestionTemplate(string temp) {
        size_t firstColon = temp.find(':');
        size_t secondColon = temp.find(':', firstColon + 1);
        if (firstColon == string::npos || secondColon == string::npos) {
            subject = difficulty = "";
            count = 0;
            return;
        }
        subject = temp.substr(0, firstColon);
        difficulty = temp.substr(firstColon + 1, secondColon - firstColon - 1);
        count = stoi(temp.substr(secondColon + 1));
    }
    string getSubject() const { return subject; }
    string getDifficulty() const { return difficulty; }
    int getCount() const { return count; }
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
    string getName() const { return name; }
    vector<QuestionTemplate> getTemplates() const { return templates; }
private:
    string name;
    vector<QuestionTemplate> templates;
};

class Question {
public:
    Question(string q, vector<string> opt, int corr, string diff, string subj)
        : text(q), options(opt), correct(corr), difficulty(diff), subject(subj) {}
    int calculatePriority() const {
        int prio = 0;
        for (int ans : answers) {
            if (ans == correct) prio -= 2;
            else if (ans == 0) prio += 1;
            else prio += 3;
        }
        return prio;
    }
    string getText() const { return text; }
    string getSubject() const { return subject; }
    string getDifficulty() const { return difficulty; }
    vector<string> getOptions() const { return options; }
    int getCorrect() const { return correct; }
    vector<int> getAnswers() const { return answers; }
    void addAnswer(int ans) { answers.push_back(ans); }
    void replaceLastAnswer(int ans) { if (!answers.empty()) answers.back() = ans; }
private:
    string text, difficulty, subject;
    vector<string> options;
    int correct;
    vector<int> answers;
};

bool questionSort(const Question* a, const Question* b) {
    int pa = a->calculatePriority(), pb = b->calculatePriority();
    if (pa != pb) return pa > pb;
    return a->getText() < b->getText();
}

class Test {
public:
    Test(vector<Question>* bank, string n, TestTemplate* t = nullptr) : name(n) {
        if (t) {
            for (const auto& qt : t->getTemplates()) {
                vector<Question*> filtered = filterQuestions(bank, qt.getDifficulty(), qt.getSubject());
                sort(filtered.begin(), filtered.end(), questionSort);
                for (int i = 0; i < min(qt.getCount(), (int)filtered.size()); i++) {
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
            vector<pair<string, double>> subjectVec(subjectScores.begin(), subjectScores.end());
            sort(subjectVec.begin(), subjectVec.end(), [](const auto& a, const auto& b) {
                return a.second == b.second ? a.first < b.first : a.second < b.second;
            });
            string temp;
            if (subjectVec.size() >= 2) {
                temp = subjectVec[0].first + ":easy:3 " + subjectVec[0].first + ":medium:2 " + subjectVec[0].first + ":hard:1 " +
                       subjectVec[1].first + ":easy:2 " + subjectVec[1].first + ":medium:1 " + subjectVec[1].first + ":hard:1";
            } else if (subjectVec.size() == 1) {
                temp = subjectVec[0].first + ":easy:5 " + subjectVec[0].first + ":medium:3 " + subjectVec[0].first + ":hard:2";
            }
            TestTemplate autoTemp(n, temp);
            for (const auto& qt : autoTemp.getTemplates()) {
                vector<Question*> filtered = filterQuestions(bank, qt.getDifficulty(), qt.getSubject());
                sort(filtered.begin(), filtered.end(), questionSort);
                for (int i = 0; i < min(qt.getCount(), (int)filtered.size()); i++) {
                    questions.push_back(filtered[i]);
                }
            }
        }
        sort(questions.begin(), questions.end(), [](const Question* a, const Question* b) {
            return a->getSubject() == b->getSubject() ? a->getText() < b->getText() : a->getSubject() < b->getSubject();
        });
    }
    string getName() const { return name; }
    void attend() {
        cout << name << ":" << endl << endl;
        int i = 1;
        auto it = questions.begin();
        map<Question*, int> currentAnswers;
        while (it != questions.end()) {
            cout << i << ") " << (*it)->getText() << endl;
            for (int j = 0; j < 4; j++) {
                cout << "    " << (j + 1) << ". " << (*it)->getOptions()[j];
                if (currentAnswers.count(*it) && currentAnswers[*it] == j + 1) cout << " <-";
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
                --it;
                --i;
                continue;
            }
            int answer = ans.empty() ? 0 : stoi(ans);
            currentAnswers[*it] = answer;
            userAnswers.push_back(make_pair(*it, answer));
            (*it)->addAnswer(answer);
            cout << endl;
            ++it;
            ++i;
        }
        cout << "Finished " << name << "." << endl << endl;
    }
    vector<pair<Question*, int>> userAnswers;
private:
    vector<Question*> filterQuestions(const vector<Question>* bank, const string& diff, const string& subj) const {
        vector<Question*> result;
        for (auto& q : *bank) {
            if (q.getDifficulty() == diff && q.getSubject() == subj) {
                result.push_back(const_cast<Question*>(&q));
            }
        }
        return result;
    }
    vector<string> getSubjects(const vector<Question>* bank) const {
        set<string> subjSet;
        for (const auto& q : *bank) {
            subjSet.insert(q.getSubject());
        }
        return vector<string>(subjSet.begin(), subjSet.end());
    }
    string name;
    vector<Question*> questions;
};

class QalamUT {
public:
    QalamUT(const string& file) {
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
            questionBank.push_back(Question(fields[0], opts, stoi(fields[5]), fields[6], fields[7]));
        }
    }
    void createTemplate(const string& name, const string& temp) {
        for (const auto& t : templateList) {
            if (t.getName() == name) {
                cout << "Duplicate name: '" << name << "'" << endl;
                return;
            }
        }
        templateList.push_back(TestTemplate(name, temp));
        cout << "Template '" << name << "' was created successfully." << endl;
    }
    void generateTest(const string& testName, const string& tempName) {
        TestTemplate* temp = nullptr;
        for (auto& t : templateList) {
            if (t.getName() == tempName) {
                temp = &t;
                break;
            }
        }
        if (!temp) {
            cout << "Could not find template: '" << tempName << "'" << endl;
            return;
        }
        testList.push_back(Test(&questionBank, testName, temp));
        cout << "Test '" << testName << "' was generated successfully." << endl;
    }
    void autoGenerate(const string& testName) {
        testList.push_back(Test(&questionBank, testName));
        cout << "Test '" << testName << "' was generated successfully." << endl;
    }
    void attendTest(const string& testName) {
        Test* t = nullptr;
        for (auto& test : testList) {
            if (test.getName() == testName) {
                t = &test;
                break;
            }
        }
        if (!t) {
            cout << "Could not find test: '" << testName << "'" << endl;
            return;
        }
        t->attend();
        attendedTestList.push_back(t);
    }
    void reportAll() const {
        cout << "Total report:" << endl;
        vector<string> subjects = getSubjects();
        sort(subjects.begin(), subjects.end());
        Stats totalStats;
        for (const auto& subj : subjects) {
            vector<Question*> subjQuestions;
            for (const auto& q : questionBank) {
                if (q.getSubject() == subj) subjQuestions.push_back(const_cast<Question*>(&q));
            }
            Stats stats = calculateGlobalStats(subjQuestions);
            cout << subj << ": " << stats.corrects << " corrects, " << stats.incorrects << " incorrects and " << stats.blanks << " blanks. Score: " << fixed << setprecision(3) << stats.score() << "%." << endl;
            totalStats.corrects += stats.corrects;
            totalStats.incorrects += stats.incorrects;
            totalStats.blanks += stats.blanks;
        }
        cout << "Total results: " << totalStats.corrects << " corrects, " << totalStats.incorrects << " incorrects and " << totalStats.blanks << " blanks." << endl;
        cout << "Total score: " << fixed << setprecision(3) << totalStats.score() << "%." << endl;
    }
    void reportTest(const string& testName) const {
        const Test* t = nullptr;
        for (const auto& test : testList) {
            if (test.getName() == testName) {
                t = &test;
                break;
            }
        }
        if (!t) {
            cout << "Could not find test: '" << testName << "'" << endl;
            return;
        }
        cout << "Results for " << testName << ":" << endl;
        set<string> subjects;
        for (const auto& qa : t->userAnswers) {
            subjects.insert(qa.first->getSubject());
        }
        vector<string> subjVec(subjects.begin(), subjects.end());
        sort(subjVec.begin(), subjVec.end());
        Stats totalStats;
        for (const auto& subj : subjVec) {
            vector<pair<Question*, int>> subjAnswers;
            for (const auto& qa : t->userAnswers) {
                if (qa.first->getSubject() == subj) subjAnswers.push_back(qa);
            }
            Stats stats = calculateTestStats(subjAnswers);
            cout << subj << ": " << stats.corrects << " corrects, " << stats.incorrects << " incorrects and " << stats.blanks << " blanks. Score: " << fixed << setprecision(3) << stats.score() << "%." << endl;
            totalStats.corrects += stats.corrects;
            totalStats.incorrects += stats.incorrects;
            totalStats.blanks += stats.blanks;
        }
        cout << "Total results: " << totalStats.corrects << " corrects, " << totalStats.incorrects << " incorrects and " << totalStats.blanks << " blanks." << endl;
        cout << "Total score: " << fixed << setprecision(3) << totalStats.score() << "%." << endl;
    }
    void reportTests() const {
        cout << "Results per attended tests:" << endl;
        for (const auto& t : attendedTestList) {
            Stats stats = calculateTestStats(t->userAnswers);
            cout << t->getName() << ": " << stats.corrects << " corrects, " << stats.incorrects << " incorrects and " << stats.blanks << " blanks. Score: " << fixed << setprecision(3) << stats.score() << "%." << endl;
        }
    }
    void reportSubject(const string& subject) const {
        cout << "Results for " << subject << ":" << endl;
        vector<Question*> subjQuestions;
        for (const auto& q : questionBank) {
            if (q.getSubject() == subject) subjQuestions.push_back(const_cast<Question*>(&q));
        }
        vector<string> difficulties = {"easy", "medium", "hard"};
        Stats totalStats;
        for (const auto& diff : difficulties) {
            vector<Question*> diffQuestions;
            for (const auto& q : subjQuestions) {
                if (q->getDifficulty() == diff) diffQuestions.push_back(q);
            }
            Stats stats = calculateGlobalStats(diffQuestions);
            cout << diff << ": " << stats.corrects << " corrects, " << stats.incorrects << " incorrects and " << stats.blanks << " blanks." << endl;
            totalStats.corrects += stats.corrects;
            totalStats.incorrects += stats.incorrects;
            totalStats.blanks += stats.blanks;
        }
        cout << "Total score: " << fixed << setprecision(3) << totalStats.score() << "%." << endl;
    }
private:
    vector<string> getSubjects() const {
        set<string> subjSet;
        for (const auto& q : questionBank) {
            subjSet.insert(q.getSubject());
        }
        return vector<string>(subjSet.begin(), subjSet.end());
    }
    Stats calculateGlobalStats(const vector<Question*>& questions) const {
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
    Stats calculateTestStats(const vector<pair<Question*, int>>& userAnswers) const {
        Stats stats;
        for (const auto& qa : userAnswers) {
            int ans = qa.second;
            if (ans == qa.first->getCorrect()) stats.corrects++;
            else if (ans == 0) stats.blanks++;
            else stats.incorrects++;
        }
        return stats;
    }
    vector<Question> questionBank;
    vector<TestTemplate> templateList;
    vector<Test> testList;
    vector<const Test*> attendedTestList;
};

void processCommand(const string& command, QalamUT& qalam) {
    stringstream ss(command);
    string cmd;
    ss >> cmd;
    if (cmd == "create_template") {
        string name, temp;
        ss >> name;
        if (name.size() < 2 || name[0] != '\'' || name.back() != '\'') {
            cout << "Invalid template name format. Use single quotes." << endl;
            return;
        }
        getline(ss, temp);
        if (temp.empty()) {
            cout << "Invalid template specification." << endl;
            return;
        }
        qalam.createTemplate(name.substr(1, name.size() - 2), temp.substr(1));
    } else if (cmd == "generate_test") {
        string testName, tempName;
        ss >> testName >> tempName;
        if (testName.size() < 2 || testName[0] != '\'' || testName.back() != '\'' ||
            tempName.size() < 2 || tempName[0] != '\'' || tempName.back() != '\'') {
            cout << "Invalid test or template name format. Use single quotes." << endl;
            return;
        }
        qalam.generateTest(testName.substr(1, testName.size() - 2), tempName.substr(1, tempName.size() - 2));
    } else if (cmd == "auto_generate") {
        string testName;
        ss >> testName;
        if (testName.size() < 2 || testName[0] != '\'' || testName.back() != '\'') {
            cout << "Invalid test name format. Use single quotes." << endl;
            return;
        }
        qalam.autoGenerate(testName.substr(1, testName.size() - 2));
    } else if (cmd == "attend") {
        string testName;
        ss >> testName;
        if (testName.size() < 2 || testName[0] != '\'' || testName.back() != '\'') {
            cout << "Invalid test name format. Use single quotes." << endl;
            return;
        }
        qalam.attendTest(testName.substr(1, testName.size() - 2));
    } else if (cmd == "report") {
        string subcmd;
        ss >> subcmd;
        if (subcmd == "all") {
            qalam.reportAll();
        } else if (subcmd == "test") {
            string testName;
            ss >> testName;
            if (testName.size() < 2 || testName[0] != '\'' || testName.back() != '\'') {
                cout << "Invalid test name format. Use single quotes." << endl;
                return;
            }
            qalam.reportTest(testName.substr(1, testName.size() - 2));
        } else if (subcmd == "tests") {
            qalam.reportTests();
        } else if (subcmd == "subject") {
            string subject;
            ss >> subject;
            qalam.reportSubject(subject);
        } else {
            cout << "Invalid report subcommand." << endl;
        }
    } else {
        cout << "Invalid command." << endl;
    }
}
int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Please provide the CSV file path: ./UTGhalam <path_to_csv>" << endl;
        return 1;
    }
    QalamUT qalam(argv[1]);
    string line;
    while (getline(cin, line)) {
        processCommand(line, qalam);
    }
    return 0;
}