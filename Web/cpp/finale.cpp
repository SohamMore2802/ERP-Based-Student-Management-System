#include <bits/stdc++.h>
using namespace std;

struct Subject {
    string name;
    string status; // Enrolled, Completed, Failed
    int grade;
};

struct User {
    int id;
    string name;
    string role; // Student, Tutor, Teacher
    string password;
    bool locked;
    int loginAttempts;
    vector<Subject> subjects;
};

vector<User> users;
const int MAX_ATTEMPTS = 5;
const string DB_FILE = "students.txt";

static inline string trim(const string &s){
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if(a==string::npos) return "";
    return s.substr(a, b-a+1);
}

User* findUser(int id){
    for(auto &u: users) if(u.id==id) return &u;
    return nullptr;
}

bool idExists(int id){ return findUser(id)!=nullptr; }

// SAVE TO FILE
void saveToFile() {
    ofstream out(DB_FILE);
    for (auto &u : users) {
        out << u.id << "," << u.name << "," << u.role << "," << u.password << ","
            << (u.locked?1:0) << "," << u.loginAttempts << ",";
        for (int i = 0; i < (int)u.subjects.size(); i++) {
            auto &s = u.subjects[i];
            out << s.name << "|" << s.grade << "|" << s.status;
            if (i+1 < (int)u.subjects.size()) out << ";";
        }
        out << "\n";
    }
}

// LOAD FROM FILE
void loadFromFile() {
    ifstream in(DB_FILE);
    if (!in.is_open()) return;

    users.clear();
    string line;

    while (getline(in, line)) {
        stringstream ss(line);
        string idStr, name, role, password, lockedStr, attemptsStr, subjectsStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, role, ',');
        getline(ss, password, ',');
        getline(ss, lockedStr, ',');
        getline(ss, attemptsStr, ',');
        getline(ss, subjectsStr);

        if(trim(idStr).empty()) continue;

        User u;
        u.id = stoi(idStr);
        u.name = name;
        u.role = role;
        u.password = password;
        u.locked = (lockedStr == "1");
        u.loginAttempts = stoi(attemptsStr);

        if (!subjectsStr.empty()) {
            stringstream sub(subjectsStr);
            string item;
            while (getline(sub, item, ';')) {
                if(item.empty()) continue;
                stringstream p(item);
                string n, g, st;
                getline(p, n, '|');
                getline(p, g, '|');
                getline(p, st, '|');
                Subject sb{n, st, stoi(g)};
                u.subjects.push_back(sb);
            }
        }
        users.push_back(u);
    }
}

void seedDefault() {
    if (!users.empty()) return;
    users.push_back({101,"Soham More","Student","pass123",false,0,{
        {"MATH205 - Calculus","Completed",85},
        {"PHYS110 - Mechanics","Enrolled",0}
    }});
    users.push_back({102,"Samarth Patil","Student","testpass",false,0,{
        {"CS401 - Database Systems","Failed",40}
    }});
    users.push_back({201,"Mentor Virajas","Tutor","tutorpass",false,0,{}});
    users.push_back({301,"Professor Abhinav","Teacher","teachpass",false,0,{}});
    saveToFile();
}

bool loginUser(int id, const string &pwd) {
    User* u = findUser(id);
    if (!u) return false;
    if (u->locked) return false;

    if (u->password == pwd) {
        u->loginAttempts = 0;
        saveToFile();
        return true;
    }
    u->loginAttempts++;
    if (u->role == "Student" && u->loginAttempts >= MAX_ATTEMPTS)
        u->locked = true;
    saveToFile();
    return false;
}

bool enrollSubject(int id, const string &subj) {
    User* s = findUser(id);
    if (!s || s->role != "Student") return false;
    for (auto &x : s->subjects) if (x.name == subj) return false;
    s->subjects.push_back({subj, "Enrolled", 0});
    saveToFile();
    return true;
}

bool updateGrade(int id, int idx1, int grade) {
    User* s = findUser(id);
    if (!s || s->role != "Student") return false;
    int i = idx1 - 1;
    if (i < 0 || i >= (int)s->subjects.size()) return false;
    s->subjects[i].grade = grade;
    s->subjects[i].status = (grade >= 40 ? "Completed" : "Failed");
    saveToFile();
    return true;
}

bool resetStudent(int id, const string &np) {
    User* s = findUser(id);
    if (!s || s->role != "Student") return false;
    s->locked = false;
    s->loginAttempts = 0;
    s->password = np;
    saveToFile();
    return true;
}

bool changePassword(int id, const string &np) {
    User* u = findUser(id);
    if (!u) return false;
    u->password = np;
    saveToFile();
    return true;
}

bool addStudent(int id, const string &name, const string &password) {
    if (idExists(id)) return false;
    User u; u.id=id; u.name=name; u.role="Student"; u.password=password; u.locked=false; u.loginAttempts=0;
    users.push_back(u);
    saveToFile();
    return true;
}

bool removeUserById(int id) {
    for (size_t i=0;i<users.size();++i){
        if(users[i].id==id){
            users.erase(users.begin()+i);
            saveToFile();
            return true;
        }
    }
    return false;
}

string reportCardText(int studentId) {
    User* s = findUser(studentId);
    if(!s || s->role!="Student") return "";
    stringstream out;
    out << "=== REPORT CARD ===\n";
    out << "Name: " << s->name << "\n";
    out << "ID: " << s->id << "\n";
    out << "-------------------\n";
    double sum=0; int cnt=0;
    for(auto &sub: s->subjects){
        out << sub.name << "  |  Grade: " << sub.grade << "  |  Status: " << sub.status << "\n";
        if(sub.status=="Completed" || sub.status=="Failed"){ sum += sub.grade; cnt++; }
    }
    if(cnt>0) out << "Average: " << fixed << setprecision(2) << (sum/cnt) << "\n";
    else out << "Average: N/A\n";
    out << "===================\n";
    return out.str();
}

#ifndef ERP_API_MODE
int main() {
    loadFromFile();
    seedDefault();
    cout << "ERP CLI ready. Data stored in students.txt\n";
    return 0;
}
#endif
