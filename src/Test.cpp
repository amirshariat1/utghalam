// src/Test.cpp
#include <iostream>
#include <iomanip>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <string>
using namespace std;
#include "Question.cpp"
#include "TestTemplate.cpp"
struct Stats{int corrects=0,incorrects=0,blanks=0;double score()const{
    int t=corrects+incorrects+blanks;return t?double(corrects)/t*100:0;}};
bool questionSort(const Question* a,const Question* b){
    int pa=a->calculatePriority(),pb=b->calculatePriority();
    if(pa!=pb) return pa>pb;
    return a->getText()<b->getText();
}
class Test {
public:
    Test(vector<Question>*bank,string n,TestTemplate*tmpl=nullptr):name(move(n)){
        const int EASY=3,MEDIUM=2,HARD=1;
        if(tmpl){
            for(auto& qt:tmpl->getTemplates()){
                vector<Question*>f;
                for(auto&q:*bank)if(q.getDifficulty()==qt.difficulty&&q.getSubject()==qt.subject)f.push_back(&q);
                sort(f.begin(),f.end(),questionSort);
                for(int i=0;i<min((int)f.size(),qt.count);++i)questions.push_back(f[i]);
            }
        }else{
            set<string>subs;
            for(auto&q:*bank)subs.insert(q.getSubject());
            map<string,int>sc;
            for(auto&sub:subs)sc[sub]=0;
            for(auto&q:*bank)
                for(int a:q.getAnswers())if(a==q.getCorrect())sc[q.getSubject()]++;
            vector<pair<string,int>>vec(sc.begin(),sc.end());
            sort(vec.begin(),vec.end(),[](auto&a,auto&b){
                return a.second==b.second? a.first<b.first : a.second<b.second;});
            string spec;
            if(vec.size()>=2){
                spec=vec[0].first+":easy:3 "+vec[0].first+":medium:2 "+vec[0].first+":hard:1 "
                    +vec[1].first+":easy:2 "+vec[1].first+":medium:1 "+vec[1].first+":hard:1";
            }else if(vec.size()==1){
                spec=vec[0].first+":easy:5 "+vec[0].first+":medium:3 "+vec[0].first+":hard:2";
            }
            TestTemplate at(name,spec);
            for(auto& qt:at.getTemplates()){
                vector<Question*>f;
                for(auto&q:*bank)if(q.getDifficulty()==qt.difficulty&&q.getSubject()==qt.subject)f.push_back(&q);
                sort(f.begin(),f.end(),questionSort);
                for(int i=0;i<min((int)f.size(),qt.count);++i)questions.push_back(f[i]);
            }
        }
        sort(questions.begin(),questions.end(),[](Question*a,Question*b){
            if(a->getSubject()!=b->getSubject())return a->getSubject()<b->getSubject();
            return a->getText()<b->getText();
        });
    }
    void attend(){
        cout<<name<<":\n\n";
        vector<pair<Question*,int>>ua;
        map<Question*,int>cur;
        int idx=1;
        for(auto* q:questions){
            cout<<idx++<<") "<<q->getText()<<"\n";
            for(int j=0;j<4;++j){
                cout<<"    "<<j+1<<". "<<q->getOptions()[j];
                if(cur[q]==j+1)cout<<" <-";
                cout<<"\n";
            }
            cout<<"Your answer: ";
            string in;getline(cin,in);
            if(in=="previous"&&!ua.empty()){
                ua.back().first->replaceLastAnswer(0);
                ua.pop_back();
                --idx;
                continue;
            }
            int a=in.empty()?0:stoi(in);
            cur[q]=a;
            q->addAnswer(a);
            ua.emplace_back(q,a);
            cout<<"\n";
        }
        userAnswers=move(ua);
        cout<<"Finished "<<name<<".\n\n";
    }
    void reportTest(const string&tn)const{
        cout<<"Results for "<<tn<<":\n";
        map<string,Stats>mp;Stats tot;
        for(auto&p:userAnswers){
            auto&s=mp[p.first->getSubject()];
            if(p.second==p.first->getCorrect())s.corrects++;
            else if(p.second==0)s.blanks++;
            else s.incorrects++;
        }
        for(auto&kv:mp){
            auto&s=kv.second;
            cout<<kv.first<<": "<<s.corrects<<" corrects, "<<s.incorrects<<" incorrects and "<<s.blanks
                <<" blanks. Score: "<<fixed<<setprecision(3)<<s.score()<<"%.\n";
            tot.corrects+=s.corrects; tot.incorrects+=s.incorrects; tot.blanks+=s.blanks;
        }
        cout<<"Total results: "<<tot.corrects<<" corrects, "<<tot.incorrects<<" incorrects and "<<tot.blanks<<" blanks.\n";
        cout<<"Total score: "<<fixed<<setprecision(3)<<tot.score()<<"%.\n";
    }
    void reportAll()const{
        cout<<"Total report:\n";
        map<string,Stats>mp;Stats tot;
        for(auto*q:questions)
            for(int a:q->getAnswers()){
                auto&s=mp[q->getSubject()];
                if(a==q->getCorrect())s.corrects++;
                else if(a==0)s.blanks++;
                else s.incorrects++;
            }
        for(auto&kv:mp){
            auto&s=kv.second;
            cout<<kv.first<<": "<<s.corrects<<" corrects, "<<s.incorrects<<" incorrects and "<<s.blanks
                <<" blanks. Score: "<<fixed<<setprecision(3)<<s.score()<<"%.\n";
            tot.corrects+=s.corrects; tot.incorrects+=s.incorrects; tot.blanks+=s.blanks;
        }
        cout<<"Total results: "<<tot.corrects<<" corrects, "<<tot.incorrects<<" incorrects and "<<tot.blanks<<" blanks.\n";
        cout<<"Total score: "<<fixed<<setprecision(3)<<tot.score()<<"%.\n";
    }
    void reportTests()const{
        cout<<"Results per attended tests:\n";
        for(auto*t:attended) t->reportTest(t->name);
    }
    void reportSubject(const string&s)const{
        cout<<"Results for "<<s<<":\n";
        vector<string>d={"easy","medium","hard"};
        for(auto&dd:d){
            Stats st;
            for(auto*q:questions) if(q->getSubject()==s&&q->getDifficulty()==dd)
                for(int a:q->getAnswers()){
                    if(a==q->getCorrect())st.corrects++;
                    else if(a==0)st.blanks++;
                    else st.incorrects++;
                }
            string cap=dd; cap[0]=toupper(cap[0]);
            cout<<cap<<": "<<st.corrects<<" corrects, "<<st.incorrects<<" incorrects and "<<st.blanks<<" blanks.\n";
        }
    }
    string name;
    vector<Question*> questions;
    vector<pair<Question*,int>> userAnswers;
    vector<Test*> attended;
};
