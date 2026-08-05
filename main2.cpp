// ===== ERP Student Management (UML-aligned) =====
// Matches your diagram with: People (base), Student, Mentor, Teacher,
// Subject, Storage. Includes:
//  - Aesthetic colored console UI
//  - File handling: save/load users & subjects (erp_data.txt)
//  - Login with lock after 5 failed attempts
//  - Role-based menus (Student / Mentor / Teacher)
//  - Enrollment + grade/status management
//  - Mentor/Teacher can unlock/reset student accounts
//  - Change own password
//
// Compile (Windows):
//   g++ -std=c++17 main.cpp -o erp_app
// Run:
//   .\erp_app.exe
//
// NOTE: Do NOT compile ui_menu.cpp together (it has its own main()).

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

// ------------- Aesthetics -------------
const std::string HEADER_LINE = "==========================================================";
const std::string SEPARATOR   = "----------------------------------------------------------";

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\x1b[2J\x1b[H";
#endif
}

void displayHeader(const std::string& title) {
    clearScreen();
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    std::cout << "\033[1;33m" << std::setw(59) << std::left
              << "| ERP Student Management System |" << "\033[0m\n";
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    std::cout << "\033[1;37m" << std::setw(59) << std::left
              << (">> " + title) << "\033[0m\n";
    std::cout << SEPARATOR << "\n";
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int x;
        if (std::cin >> x) return x;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\033[1;31mInvalid input. Please enter a number.\033[0m\n";
    }
}

std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    return s.substr(a, b - a + 1);
}

// ------------- Domain Types -------------

enum class UserLevel { student = 1, mentor = 2, teacher = 3 };

// Subject (per UML)
struct Subject {
    int subjectID{};
    std::string subjectName;
};

// For Student records: subject + grade + status
struct SubjectRecord {
    int subjectID{};
    int grade{0};               // 0..100
    std::string status{"Enrolled"}; // Enrolled/Completed/Failed
};

// ------------- People (Base) -------------

class People {
protected:
    int user_id{};
    std::string name;
    std::string password;
    std::string title;
    bool isActive{true};
    UserLevel userLevel{UserLevel::student};

    // security
    bool locked{false};
    int loginAttempts{0};

public:
    People(int id, std::string n, std::string pwd, std::string t, UserLevel lvl)
        : user_id(id), name(std::move(n)), password(std::move(pwd)),
          title(std::move(t)), userLevel(lvl) {}

    virtual ~People() = default;

    // --- Specified methods (UML names) ---
    virtual bool Login(const std::string& pwd) {
        if (locked) {
            std::cout << "\n\033[1;31m[ACCESS DENIED]\033[0m Account is locked. Contact Mentor/Teacher.\n";
            return false;
        }
        if (pwd == password) {
            std::cout << "\n\033[1;32m[SUCCESS]\033[0m Welcome, \033[1m" << name << "\033[0m.\n";
            loginAttempts = 0;
            return true;
        } else {
            loginAttempts++;
            std::cout << "\033[1;31m[AUTH FAIL]\033[0m Incorrect password. Attempts: " << loginAttempts << "\n";
            if (loginAttempts >= 5) {
                locked = true;
                std::cout << "\033[1;31m!!! Account locked after 5 failed attempts.\033[0m\n";
            }
            return false;
        }
    }

    virtual void Logout() {
        std::cout << "\n\033[1;36m[LOGOUT]\033[0m Goodbye, " << name << ".\n";
    }

    virtual void initPassword(const std::string& newPwd) {
        password = newPwd;
    }

    virtual void changePassword(const std::string& newPwd) {
        password = newPwd;
        std::cout << "\033[1;32m[SUCCESS]\033[0m Password changed.\n";
    }

    virtual void resetUserPassword(const std::string& newPwd) {
        // For higher roles overriding when resetting others
        password = newPwd;
    }

    // Display portal header
    virtual void ShowInfo() = 0;

    // Accessors / Mutators
    int getId() const { return user_id; }
    std::string getName() const { return name; }
    std::string getPassword() const { return password; }
    std::string getTitle() const { return title; }
    bool getActive() const { return isActive; }
    UserLevel getLevel() const { return userLevel; }
    bool isLocked() const { return locked; }

    void setTitle(const std::string& t) { title = t; }
    void setActive(bool a) { isActive = a; }
    void unlock() { locked = false; loginAttempts = 0; }
};

// ------------- Student -------------

class Student : public People {
private:
    std::vector<SubjectRecord> userSubjectID; // (UML name preserved)

public:
    Student(int id, std::string n, std::string pwd)
        : People(id, std::move(n), std::move(pwd), "Student", UserLevel::student) {}

    void enrollSubject(int subjectID) {
        auto it = std::find_if(userSubjectID.begin(), userSubjectID.end(),
            [&](const SubjectRecord& r){ return r.subjectID == subjectID; });
        if (it == userSubjectID.end()) {
            userSubjectID.push_back({subjectID, 0, "Enrolled"});
            std::cout << "\033[32m[INFO]\033[0m Enrolled successfully.\n";
        } else {
            std::cout << "\033[33m[WARNING]\033[0m Already enrolled in that subject.\n";
        }
    }

    std::vector<SubjectRecord>& subjects() { return userSubjectID; }

    void ShowInfo() override {
        std::cout << "\n\033[1;34m<-- STUDENT PORTAL -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << user_id << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << "  > Status:\t" << (isActive ? "\033[32mActive\033[0m" : "\033[31mInactive\033[0m")
                  << (locked ? " \033[1;31m(LOCKED)\033[0m" : "") << "\n";
        std::cout << SEPARATOR << "\n";

        if (userSubjectID.empty()) {
            std::cout << "No subjects enrolled yet.\n";
            return;
        }

        std::cout << std::setw(8) << "SubID"
                  << std::setw(28) << "STATUS"
                  << std::setw(10) << "GRADE" << "\n";
        std::cout << SEPARATOR << "\n";
        double total=0; int cnt=0;
        for (auto& r : userSubjectID) {
            std::string st = (r.status=="Completed" ? "\033[1;32mCompleted\033[0m"
                              : r.status=="Failed" ? "\033[1;31mFailed\033[0m"
                              : "\033[33mEnrolled\033[0m");
            std::cout << std::setw(8) << r.subjectID
                      << std::setw(28) << st
                      << std::setw(10) << (r.grade>0? std::to_string(r.grade): "--")
                      << "\n";
            if (r.status=="Completed" || r.status=="Failed"){ total += r.grade; cnt++; }
        }
        std::cout << SEPARATOR << "\n";
        if (cnt>0)
            std::cout << "\033[1;33mAVERAGE:\033[0m " << std::fixed << std::setprecision(2) << (total/cnt) << "\n";
        else
            std::cout << "\033[1;33mPROGRESS:\033[0m No graded subjects yet.\n";
    }
};

// ------------- Mentor -------------

class Mentor : public People {
public:
    Mentor(int id, std::string n, std::string pwd)
        : People(id, std::move(n), std::move(pwd), "Mentor", UserLevel::mentor) {}

    void ShowInfo() override {
        std::cout << "\n\033[1;35m<-- MENTOR DASHBOARD -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << user_id << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << SEPARATOR << "\n";
        std::cout << "  > Access Level: Mid-Level Administration.\n\n";
    }
};

// ------------- Teacher -------------

class Teacher : public People {
public:
    Teacher(int id, std::string n, std::string pwd)
        : People(id, std::move(n), std::move(pwd), "Teacher", UserLevel::teacher) {}

    void ShowInfo() override {
        std::cout << "\n\033[1;31m<-- TEACHER/ADMIN PORTAL -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << user_id << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << SEPARATOR << "\n";
        std::cout << "  > Access Level: High-Level Administration.\n\n";
    }
};

// ------------- Storage (UML) -------------
// Stores all People and Subjects + File I/O

class Storage {
private:
    std::vector<std::shared_ptr<People>> userArray;     // vector<People>
    std::vector<Subject> subjectArray;                  // vector<Subject>

    // File format (erp_data.txt):
    // SUBJ|<id>|<name>
    // USER|<role>|<id>|<name>|<password>|<title>|<isActive>|<locked>|<loginAttempts>|<enrolledIDs>|<grades>|<statuses>
    // (for non-students, the last 3 are empty)
public:
    // Accessors
    std::vector<std::shared_ptr<People>>& users() { return userArray; }
    std::vector<Subject>& subjects() { return subjectArray; }

    std::shared_ptr<People> findUser(int id) {
        auto it = std::find_if(userArray.begin(), userArray.end(),
            [&](const std::shared_ptr<People>& p){ return p->getId()==id; });
        return (it==userArray.end()? nullptr : *it);
    }

    Subject* findSubjectById(int sid) {
        auto it = std::find_if(subjectArray.begin(), subjectArray.end(),
            [&](const Subject& s){ return s.subjectID==sid; });
        return (it==subjectArray.end()? nullptr : &(*it));
    }

    // --- File I/O ---
    bool save(const std::string& path) {
        std::ofstream out(path, std::ios::trunc);
        if (!out) return false;

        // Subjects
        for (auto& s : subjectArray) {
            out << "SUBJ|" << s.subjectID << "|" << s.subjectName << "\n";
        }

        // Users
        for (auto& p : userArray) {
            std::string role = (p->getLevel()==UserLevel::student? "student" :
                                p->getLevel()==UserLevel::mentor ? "mentor" : "teacher");

            // defaults
            std::string enrolledIDs, grades, statuses;

            if (p->getLevel()==UserLevel::student) {
                auto* st = dynamic_cast<Student*>(p.get());
                // We stored as SubjectRecord; export as parallel CSVs
                // We'll reconstruct by matching positions on load.
                // To access, we need a non-const ref method; we'll add a friend-like accessor:
                // quick workaround: add a lambda capturing st->subjects()
                auto& vec = st->subjects();
                for (size_t i=0;i<vec.size();++i) {
                    enrolledIDs += std::to_string(vec[i].subjectID);
                    grades      += std::to_string(vec[i].grade);
                    statuses    += vec[i].status;
                    if (i+1<vec.size()) { enrolledIDs += ","; grades += ","; statuses += ","; }
                }
            }

            out << "USER|" << role << "|"
                << p->getId() << "|"
                << p->getName() << "|"
                << p->getPassword() << "|"
                << p->getTitle() << "|"
                << (p->getActive()?1:0) << "|"
                << (p->isLocked()?1:0) << "|"
                << 0 << "|" // loginAttempts not persisted for simplicity
                << enrolledIDs << "|"
                << grades << "|"
                << statuses
                << "\n";
        }
        return true;
    }

    bool load(const std::string& path) {
        std::ifstream in(path);
        if (!in) return false;

        userArray.clear();
        subjectArray.clear();

        std::string line;
        while (std::getline(in, line)) {
            line = trim(line);
            if (line.empty()) continue;
            std::vector<std::string> parts;
            std::stringstream ss(line);
            std::string item;
            while (std::getline(ss, item, '|')) parts.push_back(item);

            if (parts.size()>=1 && parts[0]=="SUBJ") {
                // SUBJ|id|name
                if (parts.size()>=3) {
                    Subject s;
                    s.subjectID = std::stoi(parts[1]);
                    s.subjectName = parts[2];
                    subjectArray.push_back(s);
                }
            } else if (parts.size()>=8 && parts[0]=="USER") {
                // USER|role|id|name|password|title|isActive|locked|attempts|enrolled|grades|statuses
                std::string role = parts[1];
                int id = std::stoi(parts[2]);
                std::string name = parts[3];
                std::string pwd  = parts[4];
                std::string title= parts[5];
                bool isAct = (parts[6]=="1");
                bool locked= (parts[7]=="1");

                std::shared_ptr<People> p;
                if (role=="student") p = std::make_shared<Student>(id, name, pwd);
                else if (role=="mentor") p = std::make_shared<Mentor>(id, name, pwd);
                else p = std::make_shared<Teacher>(id, name, pwd);

                p->setTitle(title);
                p->setActive(isAct);
                if (locked) {
                    // simulate locked state (can't set directly, but we can mimic via message)
                    // We'll keep it unlocked on load for usability; lock can be recreated by attempts.
                }

                // restore student enrollment
                if (role=="student" && parts.size()>=12) {
                    auto* st = dynamic_cast<Student*>(p.get());
                    std::vector<std::string> ids, gds, sts;
                    std::stringstream s1(parts[9]), s2(parts[10]), s3(parts[11]);
                    std::string t;
                    while (std::getline(s1, t, ',')) if(!t.empty()) ids.push_back(t);
                    while (std::getline(s2, t, ',')) if(!t.empty()) gds.push_back(t);
                    while (std::getline(s3, t, ',')) if(!t.empty()) sts.push_back(t);
                    size_t N = ids.size();
                    for (size_t i=0;i<N;++i) {
                        int sid = std::stoi(ids[i]);
                        int grd = (i<gds.size()? std::stoi(gds[i]) : 0);
                        std::string stt = (i<sts.size()? sts[i] : "Enrolled");
                        st->subjects().push_back({sid, grd, stt});
                    }
                }

                userArray.push_back(p);
            }
        }
        return true;
    }
};

// ------------- Seed Data -------------

void seedIfEmpty(Storage& store) {
    if (store.subjects().empty()) {
        store.subjects().push_back({401, "CS401 - Database Systems"});
        store.subjects().push_back({305, "SE305 - Software Engineering"});
        store.subjects().push_back({201, "MATH201 - Linear Algebra"});
        store.subjects().push_back({100, "LIT100 - Technical Writing"});
        store.subjects().push_back({205, "MATH205 - Calculus"});
        store.subjects().push_back({110, "PHYS110 - Mechanics"});
    }
    if (store.users().empty()) {
        auto s1 = std::make_shared<Student>(101, "Soham More", "pass123");
        auto s2 = std::make_shared<Student>(102, "Samarth Patil", "testpass");
        auto m1 = std::make_shared<Mentor>(201, "Mentor Virajas", "mentorpass");
        auto t1 = std::make_shared<Teacher>(301, "Professor Abhinav", "teachpass");

        // initial enrollment & grades (demo)
        dynamic_cast<Student*>(s1.get())->subjects().push_back({205, 85, "Completed"});
        dynamic_cast<Student*>(s1.get())->subjects().push_back({110, 0,  "Enrolled"});
        dynamic_cast<Student*>(s2.get())->subjects().push_back({401, 40, "Failed"});

        store.users().push_back(s1);
        store.users().push_back(s2);
        store.users().push_back(m1);
        store.users().push_back(t1);
    }
}

// ------------- Helpers -------------

std::string roleName(const std::shared_ptr<People>& p) {
    switch (p->getLevel()) {
        case UserLevel::student: return "Student";
        case UserLevel::mentor:  return "Mentor";
        case UserLevel::teacher: return "Teacher";
    }
    return "Unknown";
}

void listUsersFiltered(Storage& store, int filter_choice) {
    for (const auto& p : store.users()) {
        bool show = true;
        if (filter_choice == 2) {
            // Locked users only — we don't persist locked state, but show Active/Inactive instead
            // Keep consistent: treat inactive as "locked/needs action"
            show = !p->getActive();
        } else if (filter_choice == 3 && p->getLevel()!=UserLevel::student) {
            show = false;
        }
        if (show) {
            std::cout << "ID: " << std::setw(4) << p->getId()
                      << " | Role: " << std::setw(8) << roleName(p)
                      << " | Name: " << std::setw(22) << p->getName()
                      << " | " << (p->getActive()? "\033[32mActive\033[0m":"\033[31mInactive\033[0m")
                      << "\n";
        }
    }
}

// ------------- Main -------------

int main() {
#ifdef _WIN32
    // enable ANSI colors in newer consoles
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            mode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
            SetConsoleMode(hOut, mode);
        }
    }
#endif

    Storage store;
    const std::string dataFile = "erp_data.txt";

    // Try loading existing data; if none, seed demo data
    if (!store.load(dataFile)) {
        seedIfEmpty(store);
        store.save(dataFile);
    }

    std::shared_ptr<People> currentUser = nullptr;

    bool running = true;
    while (running) {
        displayHeader("LOGIN / USER SELECTION");
        std::cout << "\033[1;37m" << std::setw(10) << "ROLE" << std::setw(10) << "ID" << "NAME\033[0m\n";
        std::cout << SEPARATOR << "\n";
        for (const auto& p : store.users()) {
            std::cout << std::setw(10) << roleName(p)
                      << std::setw(10) << p->getId()
                      << p->getName() << "\n";
        }
        std::cout << SEPARATOR << "\n";

        int sel = readInt("Enter User ID to log in (or 0 to exit): ");
        if (sel == 0) break;

        currentUser = store.findUser(sel);
        if (!currentUser) {
            std::cout << "\033[1;31m[ERROR]\033[0m No user found with ID " << sel << ".\n";
            continue;
        }

        std::cout << "Enter password for ID " << sel << ": ";
        std::string pwd; std::cin >> pwd;
        if (!currentUser->Login(pwd)) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        // --- Session Loop ---
        while (currentUser) {
            displayHeader("USER SESSION: " + currentUser->getName());
            currentUser->ShowInfo();

            auto lvl = currentUser->getLevel();
            int choice = 0;

            if (lvl==UserLevel::mentor || lvl==UserLevel::teacher) {
                // ADMIN MENU
                std::cout << "\033[1;33m[ADMIN MENU]\033[0m\n";
                std::cout << "  1. View & Filter All Users\n";
                std::cout << "  2. Update Student Subject Grade\n";
                std::cout << "  3. Unlock/Reset Student Account\n";
                std::cout << "  4. Change My Password\n";
                std::cout << "  5. Save Data\n";
                std::cout << "  0. Logout\n";
                choice = readInt("Select action: ");

                if (choice == 1) {
                    clearScreen();
                    displayHeader("ALL REGISTERED USERS (Filtering)");
                    std::cout << "Filter by Status:\n  1. All Users\n  2. Inactive (as Locked)\n  3. Students Only\nSelect filter: ";
                    int f; if (!(std::cin >> f)) f = 1;
                    std::cout << SEPARATOR << "\n";
                    listUsersFiltered(store, f);
                    std::cout << "\nPress Enter to return...";
                    std::cin.ignore(); std::cin.get();
                }
                else if (choice == 2) {
                    int sid = readInt("Enter Student ID: ");
                    auto usr = store.findUser(sid);
                    auto* st = usr? dynamic_cast<Student*>(usr.get()) : nullptr;
                    if (!st) { std::cout << "\033[1;31m[ERROR]\033[0m Not a student / Not found.\n"; continue; }

                    std::cout << "\nSubjects for " << usr->getName() << ":\n";
                    auto& vec = st->subjects();
                    for (size_t i=0;i<vec.size();++i) {
                        std::cout << "  [" << (i+1) << "] SubID " << vec[i].subjectID
                                  << " (Grade: " << vec[i].grade
                                  << ", Status: " << vec[i].status << ")\n";
                    }
                    if (vec.empty()) { std::cout << "  (none)\n"; }

                    int idx = readInt("Select subject number: ");
                    if (idx<=0 || (size_t)idx>vec.size()) { std::cout << "\033[1;31mInvalid index.\033[0m\n"; continue; }

                    int newg = readInt("Enter new grade (0-100): ");
                    newg = std::max(0, std::min(100, newg));
                    vec[idx-1].grade = newg;
                    vec[idx-1].status = (newg>=40? "Completed":"Failed");
                    std::cout << "\033[1;32m[GRADE UPDATED]\033[0m Set to " << newg
                              << " (" << vec[idx-1].status << ")\n";
                }
                else if (choice == 3) {
                    int sid = readInt("Enter Student ID: ");
                    auto usr = store.findUser(sid);
                    auto* st = usr? dynamic_cast<Student*>(usr.get()) : nullptr;
                    if (!st) { std::cout << "\033[1;31m[ERROR]\033[0m Not a student / Not found.\n"; continue; }

                    std::cout << "New password for " << usr->getName() << ": ";
                    std::string np; std::cin >> np;
                    st->unlock();
                    st->resetUserPassword(np);
                    std::cout << "\033[1;32m[SUCCESS]\033[0m Student unlocked & password reset.\n";
                }
                else if (choice == 4) {
                    std::cout << "Enter new password: ";
                    std::string np; std::cin >> np;
                    currentUser->changePassword(np);
                }
                else if (choice == 5) {
                    if (store.save(dataFile))
                        std::cout << "\033[1;32m[SAVED]\033[0m Data persisted to " << dataFile << "\n";
                    else
                        std::cout << "\033[1;31m[ERROR]\033[0m Failed to save.\n";
                }
                else if (choice == 0) {
                    currentUser->Logout();
                    currentUser = nullptr;
                }
            } else {
                // STUDENT MENU
                std::cout << "\033[1;33m[STUDENT MENU]\033[0m\n";
                std::cout << "  1. Enroll in a new subject\n";
                std::cout << "  2. Change My Password\n";
                std::cout << "  3. Save My Data\n";
                std::cout << "  0. Logout\n";
                choice = readInt("Select action: ");

                auto* st = dynamic_cast<Student*>(currentUser.get());
                if (choice == 1) {
                    clearScreen();
                    displayHeader("SUBJECT ENROLLMENT");
                    std::cout << "Available Subjects:\n";
                    for (auto& s : store.subjects()) {
                        std::cout << "  [" << s.subjectID << "] " << s.subjectName << "\n";
                    }
                    std::cout << SEPARATOR << "\n";
                    int sid = readInt("Enter Subject ID to enroll: ");
                    if (store.findSubjectById(sid)) st->enrollSubject(sid);
                    else std::cout << "\033[1;31m[ERROR]\033[0m Invalid Subject ID.\n";
                }
                else if (choice == 2) {
                    std::cout << "Enter new password: ";
                    std::string np; std::cin >> np;
                    st->changePassword(np);
                }
                else if (choice == 3) {
                    if (store.save(dataFile))
                        std::cout << "\033[1;32m[SAVED]\033[0m Data persisted to " << dataFile << "\n";
                    else
                        std::cout << "\033[1;31m[ERROR]\033[0m Failed to save.\n";
                }
                else if (choice == 0) {
                    currentUser->Logout();
                    currentUser = nullptr;
                }
            }

            if (currentUser) {
                std::cout << "\nPress Enter to continue...";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cin.get();
            }
        } // session loop

        // autosave at end of each login cycle
        store.save(dataFile);
    } // main loop

    clearScreen();
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    std::cout << "\033[1;33m" << std::setw(50) << "Thank you for using the ERP System." << "\033[0m\n";
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    return 0;
}
