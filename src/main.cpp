#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdlib>
using namespace std;

class question_template
{
public:
    question_template(string temp)
    {
        subject = temp.substr(0, temp.find(':'));
        temp = temp.substr(temp.find(':'));
        difficulty = temp.substr(0, temp.find(':'));
        count = atoi(temp.substr(temp.find(':') + 1).c_str());
    }
    string get_diff() { return difficulty; }
    string get_subject() { return subject; };
    int get_count() { return count; }

private:
    string subject;
    string difficulty;
    int count;
};

class test_template
{
public:
    test_template(string name, string temp)
    {
        template_name = name;
        stringstream ss(temp);
        string temporary;
        while (ss >> temporary)
        {
            question_template q = question_template(temporary);
            q_type.push_back(q);
        }
    }
    string get_name() { return template_name; };
    vector<question_template> get_test_questions_format()
    {
        return q_type;
    }

private:
    string template_name;
    vector<question_template> q_type;
};

class Question
{
public:
    Question(string q, vector<string> opt, int corr, string diff, string subj)
    {
        text = q;
        options = opt;
        difficulty = diff;
        correct_answer = corr;
        subject = subj;
    }
    int calc_priority()
    {
        int prio = 0;
        for (auto it : previous_answers)
        {
            if (it == "incorrect")
                prio += 3;
            else if (it == "blank")
                prio += 1;
            else if (it == "incorrect")
                prio -= 2;
        }
        return prio;
    }
    string get_text() { return text; }
    vector<string> *get_prev_ans() { return &previous_answers; }
    string get_diff() { return difficulty; }
    string get_subject() { return subject; }

private:
    string text;
    vector<string> options;
    string difficulty;
    string subject;
    int correct_answer;
    vector<string> previous_answers;
};

bool q_sort(Question *a, Question *b)
{
    if (a->calc_priority() != b->calc_priority())
        return a->calc_priority() > b->calc_priority();
    else if (a->get_text().size() != b->get_text().size())
        return a->get_text().size() < b->get_text().size();
    return a->get_text() < b->get_text();
}
class test
{
public:
    test(vector<Question> *bank, string test_name, test_template *_template)
    {
        name = test_name;
        for (auto it : _template->get_test_questions_format())
        {
            vector<Question *> filtered_questions = filter(bank, it.get_diff(), it.get_subject());
            sort(filtered_questions.begin(), filtered_questions.end(), q_sort);
            for (int i = 0; i < it.get_count(); i++)
                questions.push_back(filtered_questions[i]);
            sort(questions.begin(), questions.end(), q_sort);
        }
        temp = _template;
    }
    string get_name() { return name; }

private:
    vector<Question *> filter(vector<Question> *bank, string diff, string subject)
    {
        vector<Question *> filtered_q;
        for (auto it : *bank)
            if (it.get_diff() == diff && it.get_subject() == subject)
                filtered_q.push_back(&it);
        return filtered_q;
    }
    string name;
    vector<Question *> questions;
    test_template *temp;
};

class QalamUT
{
public:
    QalamUT(string filePath);
    void create_template(string name, string s)
    {
        if (is_templatenamerepeated(name))
        {
            cout << "Duplicate name: '" << name << "'" << endl;
            return;
        }
        templates.push_back(test_template(name, s));
        cout << "Template ‘" << name << "’ was created successfully." << endl;
    }
    void generate_test(string test_name, string template_name)
    {
        if (!is_templatenamerepeated(template_name))
        {
            cout << "Could not find template: '" << template_name << "'" << endl;
            return;
        }
        tests.push_back(test(&Q_bank, test_name, find_temp(template_name)));
    }

private:
    bool is_templatenamerepeated(string name)
    {
        for (auto it : templates)
            if (it.get_name() == name)
                return true;
        return false;
    }
    test_template *find_temp(string name)
    {
        for (auto &it : templates)
            if (it.get_name() == name)
                return &it;
    }
    vector<Question> Q_bank;
    vector<test_template> templates;
    vector<test> tests;
};
QalamUT::QalamUT(string filePath)
{
    {
        ifstream file(filePath);
        string line;
        getline(file, line);
        while (getline(file, line))
        {
            stringstream ss(line);
            string question_text, difficulty, subject, token;
            int correct_answer;
            vector<string> opt;
            getline(ss, token, ',');
            question_text = token;
            getline(ss, token, ',');
            opt[0] = token;
            getline(ss, token, ',');
            opt[1] = token;
            getline(ss, token, ',');
            opt[2] = token;
            getline(ss, token, ',');
            opt[3] = token;
            getline(ss, token, ',');
            correct_answer = stoi(token);
            getline(ss, token, ',');
            difficulty = token;
            getline(ss, token, ',');
            subject = token;
            Q_bank.push_back(Question(question_text, opt, correct_answer, difficulty, subject));
        }
    }
}
int main()
{
    QalamUT lotfali("questions.csv");
    return 0;
}