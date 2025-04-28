#include<iostream>
#include<string>
#include<vector>
#include<sstream>
using namespace std;

class question_template
{
    public:
    question_template(string temp)
    {
        subject=temp.substr(0,temp.find(':'));
        temp=temp.substr(temp.find(':'));
        difficulty=temp.substr(0,temp.find(':'));
        count=atoi(temp.substr(temp.find(':')+1).c_str());
    }
    private:
    string subject;
    string difficulty;
    int count;
};


class test_template
{
    public:
    test_template(string name,string temp)
    {
        template_name=name;
        stringstream ss(temp);
        string temporary;
        while(ss>>temporary)
        {
            question_template q=question_template(temporary);
            q_type.push_back(q);
        }
    }
    string get_name(){return template_name;};
    private:
    string template_name;
    vector<question_template> q_type;

};


class test
{
    public:
    private:
    vector<Question> questions;
};

class QalamUT
{
    public:

    QalamUT(vector<Question> Q){Q_bank=Q;}


    void create_template(string name,string s)
    {
        if(is_repeated(name))
        {
            cout<<"Duplicate name: '"<<name<<"'"<<endl;
            return;
        }
        templates.push_back(test_template(name,s));
    }
    void generate_test(string test_name,string template_name)
    {

    }


    private:
    bool is_repeated(string name)
    {
        for(auto it : templates)
            if(it.get_name()==name)
                return true;
        return false;
    }
    vector<Question> Q_bank;
    vector<test_template> templates;
    vector<test> tests;

};

class Question
{
    public:
    Question(string q,vector<string> opt,int corr,string diff,string subj)
    {
        soal=q;
        options=opt;
        difficulty=diff;
        correct_answer=corr;
        subject=subj;
    }
    int calc_priority()
    {

    }
    private:
    string soal;
    vector<string> options; 
    string difficulty;
    string subject;
    int correct_answer; 
    vector<bool> previous_answers;
};


int main() 
{
    return 0;
}