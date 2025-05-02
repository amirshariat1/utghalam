// src/QalamUT.cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
#include "Question.cpp"
#include "TestTemplate.cpp"
#include "Test.cpp"
class QalamUT {
public:
    QalamUT(const string& f){
        ifstream in(f);
        string line;
        getline(in,line);
        while(getline(in,line)){
            stringstream ss(line);
            vector<string>fld;
            string tmp;
            while(getline(ss,tmp,','))fld.push_back(tmp);
            if(fld.size()!=8)continue;
            vector<string>opt={fld[1],fld[2],fld[3],fld[4]};
            questionBank.emplace_back(fld[0],opt,stoi(fld[5]),fld[6],fld[7]);
        }
    }
    void createTemplate(const string&r){
        auto p1=r.find('\''),p2=r.find('\'',p1+1);
        string nm=r.substr(p1+1,p2-p1-1);
        string spec=r.substr(p2+2);
        for(auto&t:templates) if(t.getName()==nm) {cout<<"Duplicate name.\n";return;}
        templates.emplace_back(nm,spec);
        cout<<"Template '"<<nm<<"' was created successfully.\n";
    }
    void generateTest(const string&r){
        auto p1=r.find('\''),p2=r.find('\'',p1+1);
        string tn=r.substr(p1+1,p2-p1-1);
        auto p3=r.find('\'',p2+1),p4=r.find('\'',p3+1);
        string tt=r.substr(p3+1,p4-p3-1);
        for(auto&t:templates) if(t.getName()==tt){
            tests.emplace_back(&questionBank,tn,&t);
            cout<<"Test '"<<tn<<"' was generated successfully.\n";return;
        }
        cout<<"Could not find template.\n";
    }
    void autoGenerate(const string&r){
        string tn=r.substr(r.find('\'')+1,r.rfind('\'')-r.find('\'')-1);
        tests.emplace_back(&questionBank,tn,nullptr);
        cout<<"Test '"<<tn<<"' was generated successfully.\n";
    }
    void attendTest(const string&r){
        string tn=r.substr(r.find('\'')+1,r.rfind('\'')-r.find('\'')-1);
        for(auto& t:tests) if(t.name==tn){
            t.attend();
            attended.push_back(&t);
            return;
        }
        cout<<"Could not find test.\n";
    }
    void reportAll()const{
        Test dummy(nullptr,"",nullptr);
        dummy.questions.clear();
        for(auto& q:questionBank) dummy.questions.push_back(const_cast<Question*>(&q));
        dummy.userAnswers.clear();
        dummy.attended=vector<Test*>{};
        dummy.reportAll();
    }
    void reportTest(const string&tn)const{
        for(auto& t:tests) if(t.name==tn){ t.reportTest(tn); return; }
        cout<<"Could not find test.\n";
    }
    void reportTests()const{
        for(auto& t:attended) t->reportTest(t->name);
    }
    void reportSubject(const string&s)const{
        Test dummy(nullptr,"",nullptr);
        dummy.questions.clear();
        for(auto& q:questionBank) if(q.getSubject()==s) dummy.questions.push_back(const_cast<Question*>(&q));
        dummy.userAnswers.clear();
        for(auto& t:attended)
            for(auto&p:t->userAnswers)
                if(p.first->getSubject()==s) dummy.userAnswers.push_back(p);
        dummy.reportSubject(s);
    }
private:
    vector<Question> questionBank;
    vector<TestTemplate> templates;
    vector<Test> tests;
    vector<Test*> attended;
};
