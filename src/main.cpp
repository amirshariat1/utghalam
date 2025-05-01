#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include<map>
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
            if (it == correct_answer)
                prio -= 2;
            else if (it == 0)
                prio += 1;
            else
                prio += 3;
        }
        return prio;
    }
    string get_text() { return text; }
    int get_last_answer() { return previous_answers.back(); }
    vector<int> get_prev_ans(){return previous_answers;}
    string get_diff() { return difficulty; }
    string get_subject() { return subject; }
    int get_correct_ans(){return correct_answer;}
    vector<string> get_options(){return options;}
    void set_last_answer(int ans){previous_answers.push_back(ans);}
    void replace_last_answer(int new_ans){previous_answers.pop_back();previous_answers.push_back(new_ans);}
private:
    string text;
    vector<string> options;
    string difficulty;
    string subject;
    int correct_answer;
    vector<int> previous_answers;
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
    test(vector<Question> *bank, string test_name, test_template *_template=NULL)
    {
        name = test_name;
        if(_template!= NULL)
        for (auto it : _template->get_test_questions_format())
        {
            vector<Question *> filtered_questions = filter(bank, it.get_diff(), it.get_subject());
            sort(filtered_questions.begin(), filtered_questions.end(), q_sort);
            for (int i = 0; i < it.get_count(); i++)
                questions.push_back(filtered_questions[i]);
        }
        else if(_template==NULL)
        {
            vector<string> subjects;
            vector<double> percentages; 
            for(auto it:*bank)
                if(find(subjects.begin(),subjects.end(),it.get_subject())==subjects.end())
                    subjects.push_back(it.get_subject());
            for(auto it:subjects)
            {
                double total_attend=0,right_answer=0;
                vector<Question *> filtered_questions = filter(bank, "",it);
                for(auto it2:filtered_questions)
                {
                    for(auto it3:it2->get_prev_ans())
                    {
                        if(it2->get_correct_ans()==it3) 
                            right_answer++;
                        total_attend++;
                    }
                }   
                if (total_attend == 0) {
                    percentages.push_back(0);
                } else {
                    percentages.push_back(right_answer / total_attend);
                }            }
            map<string,double> subj;
            for(int i=0;i<subjects.size();i++)
            {
                subj[subjects[i]]=percentages[i];
            }
            vector<pair<string, double>> subj_vec(subj.begin(), subj.end());
sort(subj_vec.begin(), subj_vec.end(), [](pair<string, double> a, pair<string, double> b) {
    if (a.second == b.second)
        return a.first < b.first;
    return a.second < b.second;
});
            string template_format;
            string subject1 = subj_vec[0].first;
            string subject2 = subj_vec[1].first;
            template_format = subject1 + ":easy:3 " + subject1 + ":medium:2 " + subject1 + ":hard:1 ";
            template_format += subject2 + ":easy:2 " + subject2 + ":medium:1 " + subject2 + ":hard:1";
            for (auto it : test_template(test_name,template_format).get_test_questions_format())
        {
            vector<Question *> filtered_questions = filter(bank, it.get_diff(), it.get_subject());
            sort(filtered_questions.begin(), filtered_questions.end(), q_sort);
            for (int i = 0; i < it.get_count(); i++)
                questions.push_back(filtered_questions[i]);
        }
        }
        
        temp = _template;
    }
    string get_name() { return name; }
    void attend()
    {
        sort(questions.begin(),questions.end(),[](Question* a,Question* b){
            if (a->get_subject() != b->get_subject())
                return a->get_subject() < b->get_subject();
            return a->get_text() < b->get_text();
        });
        cout<<name<<":"<<endl<<endl;
        int counter=1;
        string answer;
        bool flag=false;
        for(auto it=questions.begin();it<questions.end();)
        {
            cout<<counter<<") "<<(*it)->get_text()<<endl;
            for (int i = 0; i < 4; i++) {
                cout << "    " << (i + 1) << ". " << (*it)->get_options()[i];
                if (flag && (i + 1) == (*it)->get_last_answer()) {
                    cout << " <-";
                }
                cout << endl;
            }
            cout<<"Your answer: ";
            while(getline(cin,answer))
            {
                if(it==questions.begin() && answer=="previous" || (answer!="1" && answer!="2" && answer!="3" && answer!="4" && answer!="previous"))
                {
                    cout<<"Invalid answer, please try again"<<endl<<"Your answer: ";
                    continue;
                }
                break;
            }
            if(answer.size()==0 && !flag){(*it)->set_last_answer(0);it++;counter++;flag=false;continue;}
            else if(answer.size()==0 && flag){(*it)->replace_last_answer(0);it++;counter++;flag=false;continue;}
            for(int i=1;i<5;i++)
            {
                if(answer==to_string(i) && !flag){(*it)->set_last_answer(i);counter++;it++;flag=false;continue;}
                if(answer==to_string(i) && flag){(*it)->replace_last_answer(i);counter++;it++;flag=false;continue;}
            }
            if(answer=="previous"){flag=true;it--;counter--;continue;}
        }
        cout<<endl<<endl<<"Finished "<<name<<"."<<endl;
    }

private:
   vector<Question *> filter(vector<Question> *bank, string diff, string subject) {
    vector<Question *> filtered_q;
    for (auto &it : *bank) {  // Note the reference here
        if ((diff.empty() || it.get_diff() == diff) && it.get_subject() == subject) {
            filtered_q.push_back(&it);
        }
    }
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
    void attend_test(string test_name)
    {
        test* selected_test=find_test(test_name);
        if(selected_test==NULL)
        {
            cout<<"Could not find test: ‘"<<test_name<<"’"<<endl;
            return;
        }
        else 
            selected_test->attend();
    }
    
private:
    bool is_templatenamerepeated(string name)
    {
        for (auto it : templates)
            if (it.get_name() == name)
                return true;
        return false;
    }
    test* find_test(string name)
    {
        for (auto it : tests)
            if (it.get_name() == name)
                return &it;
        return NULL;
    }
    
    test_template *find_temp(string name)
    {
        for (auto &it : templates)
            if (it.get_name() == name)
                return &it;
        return NULL;
    }
    vector<Question> Q_bank;
    vector<test_template> templates;
    vector<test_template> auto_templates;
    vector<test> tests;
    vector<test> attended_tests;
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
            opt.push_back(token);
            getline(ss, token, ',');
            opt.push_back(token);
            getline(ss, token, ',');
            opt.push_back(token);
            getline(ss, token, ',');
            opt.push_back(token);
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