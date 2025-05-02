#include <iostream>
#include <string>
#include <sstream>
using namespace std;
#include "QalamUT.hpp"

void process_command(QalamUT &app)
{
    string line;
    while(getline(cin,line)){
        if(line.empty()) continue;
        string cmd,rest;
        stringstream ss(line);
        ss>>cmd;
        getline(ss,rest);
        if(!rest.empty()&&rest[0]==' ') rest.erase(0,1);
        if(cmd=="create_template") app.createTemplate(rest);
        else if(cmd=="generate_test") app.generateTest(rest);
        else if(cmd=="auto_generate") app.autoGenerate(rest);
        else if(cmd=="attend") app.attendTest(rest);
        else if(cmd=="report"){
            string sub;
            stringstream rs(rest);
            rs>>sub;
            if(sub=="all") app.reportAll();
            else if(sub=="tests") app.reportTests();
            else if(sub=="test"){
                string name;
                getline(rs,name);
                if(!name.empty()&&name[0]==' ') name.erase(0,1);
                app.reportTest(name);
            } else if(sub=="subject"){
                string subj;
                getline(rs,subj);
                if(!subj.empty()&&subj[0]==' ') subj.erase(0,1);
                app.reportSubject(subj);
            } 
        }
    }
}


int main(int argc, char* argv[]) {
    QalamUT app(argv[1]);
    process_command(app);
    return 0;
}
