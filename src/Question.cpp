#include <string>
#include <vector>
using namespace std;
class Question {
public:
    Question(string q, vector<string> opt, int corr, string diff, string subj)
        : text(move(q)), options(move(opt)), correct(corr), difficulty(move(diff)), subject(move(subj)) {}
    int calculatePriority() const {
        int prio=0;
        for(int a:answers){
            if(a==correct) prio-=2;
            else if(a==0) prio+=1;
            else prio+=3;
        }
        return prio;
    }
    const string& getText() const{return text;}
    const string& getSubject() const{return subject;}
    const string& getDifficulty() const{return difficulty;}
    const vector<string>& getOptions() const{return options;}
    int getCorrect() const{return correct;}
    const vector<int>& getAnswers() const{return answers;}
    void addAnswer(int a){answers.push_back(a);}
    void replaceLastAnswer(int a){ if(!answers.empty()) answers.back()=a;}
private:
    string text;
    vector<string> options;
    int correct;
    string difficulty;
    string subject;
    vector<int> answers;
};
