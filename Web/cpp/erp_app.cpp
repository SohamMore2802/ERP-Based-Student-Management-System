// erp_api.cpp
// Build: g++ -std=c++17 -DERP_API_MODE erp_api.cpp finale.cpp -o erp_api
#include <bits/stdc++.h>
using namespace std;

#include "finale.cpp"

static string esc(const string &s){
    string o; o.reserve(s.size()+8);
    for(char c: s){
        if(c=='\"'||c=='\\'){ o+='\\'; o+=c; }
        else if(c=='\n') o+="\\n";
        else o+=c;
    }
    return o;
}

static string ok(const string &msg){ return string("{\"ok\":true,\"message\":\"")+esc(msg)+"\"}"; }
static string err(const string &msg){ return string("{\"ok\":false,\"message\":\"")+esc(msg)+"\"}"; }

static string usersJSON(){
    string out = "{\"ok\":true,\"users\":[";
    for(size_t i=0;i<users.size();i++){
        auto &u=users[i];
        out+="{\"id\":"+to_string(u.id)+",\"name\":\""+esc(u.name)+"\",\"role\":\""+esc(u.role)+"\",";
        out+="\"password\":\""+esc(u.password)+"\",\"locked\":"+(u.locked?"true":"false")+",";
        out+="\"loginAttempts\":"+to_string(u.loginAttempts)+",\"subjects\":[";
        for(size_t j=0;j<u.subjects.size();j++){
            auto &s=u.subjects[j];
            out+="{\"name\":\""+esc(s.name)+"\",\"status\":\""+esc(s.status)+"\",\"grade\":"+to_string(s.grade)+"}";
            if(j+1<u.subjects.size()) out+=",";
        }
        out+="]}";
        if(i+1<users.size()) out+=",";
    }
    out+="]}";
    return out;
}

int main(){
    loadFromFile();
    seedDefault();

    string input((istreambuf_iterator<char>(cin)), {});
    auto get=[&](const string &k){
        size_t p=input.find("\""+k+"\"");
        if(p==string::npos) return string("");
        p=input.find(':',p);
        size_t b=input.find_first_not_of(" \t\r\n",p+1);
        if(b==string::npos) return string("");
        if(input[b]=='\"'){ size_t e=input.find('\"',b+1); return input.substr(b+1,e-b-1); }
        size_t e=input.find_first_of(",} \n\r",b);
        return input.substr(b,e-b);
    };

    string action=get("action");
    if(action=="users"){ cout<<usersJSON(); return 0; }
    if(action=="login"){
        int id=stoi(get("id")); string pass=get("password");
        cout<<(loginUser(id,pass)?ok("login ok"):err("login failed")); return 0;
    }
    if(action=="enroll"){
        int sid=stoi(get("studentId")); cout<<(enrollSubject(sid,get("subjectName"))?ok("enrolled"):err("failed"));return 0;
    }
    if(action=="grade"){
        cout<<(updateGrade(stoi(get("studentId")),stoi(get("subjectIndex1Based")),stoi(get("newGrade")))?ok("grade updated"):err("failed"));return 0;
    }
    if(action=="reset"){
        cout<<(resetStudent(stoi(get("studentId")),get("newPassword"))?ok("reset"):err("failed"));return 0;
    }
    if(action=="change_password"){
        cout<<(changePassword(stoi(get("userId")),get("newPassword"))?ok("changed"):err("failed"));return 0;
    }
    if(action=="add_student"){
        cout<<(addStudent(stoi(get("id")),get("name"),get("password"))?ok("added"):err("failed"));return 0;
    }
    if(action=="remove_user"){
        cout<<(removeUserById(stoi(get("id")))?ok("removed"):err("failed"));return 0;
    }
    if(action=="report"){
        int sid=stoi(get("studentId"));
        string txt=reportCardText(sid);
        if(txt.empty()){ cout<<err("invalid"); return 0; }
        string fname="report_"+to_string(sid)+".txt";
        cout<<"{\"ok\":true,\"filename\":\""<<esc(fname)<<"\",\"content\":\""<<esc(txt)<<"\"}";
        return 0;
    }

    cout<<err("unknown action");
    return 0;
}
