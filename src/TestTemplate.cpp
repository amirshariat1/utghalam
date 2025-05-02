#include <string>
#include <vector>
#include <sstream>
using namespace std;
struct QuestionTemplate {
    string subject;
    string difficulty;
    int count;
    QuestionTemplate(const string& tok){
        auto p1=tok.find(':');
        auto p2=tok.find(':',p1+1);
        subject=tok.substr(0,p1);
        difficulty=tok.substr(p1+1,p2-p1-1);
        count=stoi(tok.substr(p2+1));
    }
};
class TestTemplate {
public:
    TestTemplate(string n,string s):name(move(n)){
        stringstream ss(move(s));
        string tok;
        while(ss>>tok) templates.emplace_back(tok);
    }
    const string& getName()const{return name;}
    const vector<QuestionTemplate>& getTemplates()const{return templates;}
private:
    string name;
    vector<QuestionTemplate> templates;
};
