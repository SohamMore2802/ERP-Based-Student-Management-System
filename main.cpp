#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>
#include <cstdlib> 
#include <sstream> 

// --- Aesthetic Constants & Utilities ---
const std::string HEADER_LINE = "==========================================================";
const std::string SEPARATOR = "----------------------------------------------------------";

// Function to clear screen for better UI flow (works on most terminals)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        // Assumes Linux/macOS
        system("clear"); 
    #endif
}

// Function to display an aesthetic header
void displayHeader(const std::string& title) {
    clearScreen();
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n"; // Cyan, Bold
    std::cout << "\033[1;33m" << std::setw(59) << std::left << "| ERP Student Management System |\033[0m\n"; // Yellow, Bold
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    std::cout << "\033[1;37m" << std::setw(59) << std::left << ">> " + title + "\033[0m\n"; // White, Bold
    std::cout << SEPARATOR << "\n";
}

// --- GLOBAL DATA (To be managed by UserService) ---
const std::vector<std::string> AvailableSubjects = {
    "CS401 - Database Systems",
    "SE305 - Software Engineering",
    "MATH201 - Linear Algebra",
    "LIT100 - Technical Writing"
};

// --- INNOVATIVE FEATURE: Subject Grade Structure ---
// Represents a single subject enrollment with dynamic data
struct Subject {
    std::string name;
    std::string status = "Enrolled";
    int grade = 0; // Grade out of 100

    std::string getDisplayStatus() const {
        if (status == "Completed") {
            return "\033[1;32mCompleted\033[0m"; // Green
        } else if (status == "Failed") {
            return "\033[1;31mFailed\033[0m"; // Red
        } else {
            return "\033[33m" + status + "\033[0m"; // Yellow
        }
    }
};

// --- CORE OOP CLASSES ---

// Abstract Person base class
class Person {
protected:
    int userId;
    std::string name;
    std::string password;
    bool locked;
    int loginAttempts; 

public:
    Person(int id, std::string n, std::string pwd)
        : userId(id), name(n), password(pwd), locked(false), loginAttempts(0) {}

    virtual ~Person() {}

    virtual void login(const std::string& pwd) {
        if (locked) {
            std::cout << "\n\033[1;31m[ACCESS DENIED]\033[0m Account is permanently locked. Contact Admin.\n";
            return;
        }

        if (pwd == password) {
            std::cout << "\n\033[1;32m[SUCCESS]\033[0m Login successful for: \033[1m" << name << "\033[0m" << std::endl;
            loginAttempts = 0; // Reset on successful login
        }
        else {
            loginAttempts++;
            std::cout << "\n\033[1;31m[AUTH FAIL]\033[0m Incorrect password. Attempts: " << loginAttempts << ".\n";
            // Check for potential lock (concrete class implements specific lock logic)
        }
    }
    
    // Getters and Setters for Encapsulation (Fixes previous compilation errors)
    std::string getPassword() const { return password; }
    void setPassword(const std::string& newPwd) { password = newPwd; }

    virtual void resetPassword(const std::string& newPwd) = 0;
    virtual void showInfo() = 0;
    
    // Accessors
    int getUserId() const { return userId; }
    std::string getName() const { return name; }
    
    // Mutators
    void changeName(const std::string& newName) { name = newName; }
    bool isLocked() const { return locked; }
    void lock() { locked = true; }
    void unlock() { locked = false; }
};

// Student class derived from Person (Low Authority)
class Student : public Person {
private:
    std::vector<Subject> enrolledSubjects;
    const int MAX_ATTEMPTS = 5; 

public:
    Student(int id, std::string name, std::string pwd)
        : Person(id, name, pwd) {}

    void login(const std::string& pwd) override {
        if (locked) {
            std::cout << "\n\033[1;31m[ACCESS DENIED]\033[0m Account is permanently locked. Contact Mentor/Teacher.\n";
            return;
        }

        Person::login(pwd);

        if (loginAttempts >= MAX_ATTEMPTS && pwd != password) {
            lock();
            std::cout << "\033[1;31m!!! WARNING !!! Account locked after " << MAX_ATTEMPTS << " failed attempts.\033[0m\n";
        }
    }
    
    // Allows Tutor/Teacher access to update grades
    std::vector<Subject>& getEnrolledSubjects() { return enrolledSubjects; }


    void enrollSubject(const std::string& subjectName) {
        // Check if already enrolled
        auto it = std::find_if(enrolledSubjects.begin(), enrolledSubjects.end(),
            [&subjectName](const Subject& s) { return s.name == subjectName; });

        if (it == enrolledSubjects.end()) {
            enrolledSubjects.push_back({subjectName});
            std::cout << "\033[32m[INFO]\033[0m Successfully enrolled in: " << subjectName << std::endl;
        } else {
            std::cout << "\033[33m[WARNING]\033[0m Already enrolled in: " << subjectName << std::endl;
        }
    }

    void resetPassword(const std::string& newPwd) override {
        std::cout << "\033[1;31m[RESTRICTED]\033[0m Students cannot self-reset password. Request a Mentor or Teacher.\n";
    }

    // Aesthetic Display
    void showInfo() override {
        double averageGrade = 0.0;
        int completedCount = 0;

        std::cout << "\n\033[1;34m<-- STUDENT PORTAL -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << userId << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << SEPARATOR << "\n";

        // Display formatted subject list with grades
        std::cout << std::setw(25) << std::left << "SUBJECT" 
                  << std::setw(15) << std::left << "STATUS" 
                  << std::setw(10) << std::right << "GRADE" << "\n";
        std::cout << "----------------------------------------------------------\n";

        for (const auto& s : enrolledSubjects) {
            std::cout << std::setw(25) << std::left << s.name
                      << std::setw(25) << std::left << s.getDisplayStatus() 
                      << std::setw(7) << std::right << (s.grade > 0 ? std::to_string(s.grade) : "--") << "\n\033[0m";
            if (s.status == "Completed" || s.status == "Failed") {
                averageGrade += s.grade;
                completedCount++;
            }
        }
        std::cout << SEPARATOR << "\n";
        
        // Show calculated average (Unique feature result)
        if (completedCount > 0) {
             std::cout << "\033[1;33mAVERAGE GRADE:\033[0m " << std::fixed << std::setprecision(2) << (averageGrade / completedCount) << "\n";
        } else {
             std::cout << "\033[1;33mPROGRESS:\033[0m No grades recorded yet.\n";
        }
        std::cout << "\n";
    }
};

// Tutor class derived from Person (Mid Authority)
class Tutor : public Person {
public:
    Tutor(int id, std::string name, std::string pwd)
        : Person(id, name, pwd) {}

    // Tutor can reset own password
    void resetPassword(const std::string& newPwd) override {
        setPassword(newPwd);
        std::cout << "\033[1;32m[SUCCESS]\033[0m Tutor password reset successfully.\n";
    }
    
    // Aesthetic Display
    void showInfo() override {
        std::cout << "\n\033[1;35m<-- TUTOR DASHBOARD -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << userId << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << SEPARATOR << "\n";
        std::cout << "  > Access Level: Mid-Level Administration.\n";
        std::cout << "\n";
    }
};

// Teacher class derived from Person (Highest Authority)
class Teacher : public Person {
public:
    Teacher(int id, std::string name, std::string pwd)
        : Person(id, name, pwd) {}

    // Teacher can reset own password
    void resetPassword(const std::string& newPwd) override {
        setPassword(newPwd);
        std::cout << "\033[1;32m[SUCCESS]\033[0m Teacher password reset successfully.\n";
    }
    
    void showInfo() override {
        std::cout << "\n\033[1;31m<-- TEACHER/ADMIN PORTAL -->\033[0m\n";
        std::cout << "  > ID:\t\t\033[1m" << userId << "\033[0m\n";
        std::cout << "  > Name:\t" << name << "\n";
        std::cout << SEPARATOR << "\n";
        std::cout << "  > Access Level: High-Level Administration.\n";
        std::cout << "\n";
    }
};


// --- INNOVATIVE FEATURE: UserService (Encapsulates user management and business logic) ---
class UserService {
private:
    std::vector<std::shared_ptr<Person>> users;

public:
    UserService() {
        // Initialize Sample Users
        users.push_back(std::make_shared<Student>(101, "Soham More", "pass123"));
        users.push_back(std::make_shared<Student>(102, "Samarth Patil", "testpass"));
        users.push_back(std::make_shared<Tutor>(201, "Mentor Virajas", "tutorpass"));
        users.push_back(std::make_shared<Teacher>(301, "Professor Abhinav", "teachpass"));

        // Initial Enrollment and dummy grades
        dynamic_cast<Student*>(users[0].get())->enrollSubject("MATH205 - Calculus");
        dynamic_cast<Student*>(users[0].get())->enrollSubject("PHYS110 - Mechanics");
        dynamic_cast<Student*>(users[1].get())->enrollSubject(AvailableSubjects[0]);
        
        // Set a dummy grade for demonstration
        dynamic_cast<Student*>(users[0].get())->getEnrolledSubjects()[0].grade = 85;
        dynamic_cast<Student*>(users[0].get())->getEnrolledSubjects()[0].status = "Completed";
        dynamic_cast<Student*>(users[1].get())->getEnrolledSubjects()[0].grade = 40;
        dynamic_cast<Student*>(users[1].get())->getEnrolledSubjects()[0].status = "Failed";
    }

    // Finds a user by ID
    std::shared_ptr<Person> findUser(int id) const {
        auto it = std::find_if(users.begin(), users.end(),
            [id](const std::shared_ptr<Person>& p) { return p->getUserId() == id; });
        return (it != users.end() ? *it : nullptr);
    }
    
    // Gets reference to all users
    const std::vector<std::shared_ptr<Person>>& getAllUsers() const {
        return users;
    }

    // --- Admin Authority Functions ---

    void resetStudentAccount(int studentId, const std::string& newPwd) {
        std::shared_ptr<Person> user = findUser(studentId);
        Student* targetStudent = dynamic_cast<Student*>(user.get());

        if (targetStudent) {
            targetStudent->unlock(); 
            targetStudent->setPassword(newPwd); 
            std::cout << "\033[1;32m[SUCCESS]\033[0m Student ID " << studentId << " unlocked and password reset.\n";
        } else {
            std::cout << "\033[1;31m[ERROR]\033[0m User ID " << studentId << " not found or is not a Student.\n";
        }
    }

    void updateStudentGrade(int studentId, int subjectIndex, int newGrade) {
        std::shared_ptr<Person> user = findUser(studentId);
        Student* targetStudent = dynamic_cast<Student*>(user.get());

        if (targetStudent && (size_t)subjectIndex > 0 && (size_t)subjectIndex <= targetStudent->getEnrolledSubjects().size()) {
            Subject& subject = targetStudent->getEnrolledSubjects()[subjectIndex - 1];
            
            std::string newStatus;
            if (newGrade >= 40) newStatus = "Completed"; else newStatus = "Failed";
            
            subject.grade = newGrade;
            subject.status = newStatus;
            std::cout << "\033[1;32m[GRADE UPDATE SUCCESS]\033[0m Grade set to " << newGrade << " (" << newStatus << ") for " << subject.name << ".\n";
        } else {
            std::cout << "\033[1;31m[ERROR]\033[0m Invalid Student ID or subject index.\n";
        }
    }
};

// --- MAIN APPLICATION LOGIC ---

int main() {
    #ifdef _WIN32
        system("color");
    #endif

    // Instantiate the Service layer
    UserService service;
    std::shared_ptr<Person> currentUser = nullptr;

    bool running = true;
    while (running) {
        displayHeader("LOGIN / USER SELECTION");

        // Display user list for selection (read directly from the service)
        std::cout << "\033[1;37m" << std::setw(10) << "ROLE" << std::setw(10) << "ID" << "NAME\033[0m\n";
        std::cout << "----------------------------------------------------------\n";
        for (const auto& p : service.getAllUsers()) {
            std::string role;
            if (dynamic_cast<Student*>(p.get())) role = "Student";
            else if (dynamic_cast<Tutor*>(p.get())) role = "Tutor";
            else if (dynamic_cast<Teacher*>(p.get())) role = "Teacher";

            std::cout << std::setw(10) << role
                      << std::setw(10) << p->getUserId()
                      << p->getName() 
                      << (p->isLocked() ? "\033[1;31m (LOCKED)\033[0m" : "") 
                      << "\n";
        }
        std::cout << "----------------------------------------------------------\n";
        
        std::cout << "Enter User ID to log in (or 0 to exit): ";
        int sel;
        if (!(std::cin >> sel)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "\033[1;31mInvalid input. Please enter a number.\033[0m\n";
            continue;
        }
        
        if (sel == 0) {
            running = false;
            continue;
        }

        currentUser = service.findUser(sel);

        if (currentUser == nullptr) {
            std::cout << "\033[1;31m[ERROR]\033[0m No user found with ID " << sel << ".\n";
            continue;
        }

        std::cout << "Enter password for ID " << sel << ": ";
        std::string pwd;
        std::cin >> pwd;
        currentUser->login(pwd);

        if (currentUser->isLocked() || pwd != currentUser->getPassword()) {
             std::cin.ignore(10000, '\n'); 
             continue; // Go back to the main menu if login failed
        }
        
        // --- Successful Login - Start Session Loop ---
        while (currentUser != nullptr) {
            clearScreen();
            displayHeader("USER SESSION: " + currentUser->getName());
            currentUser->showInfo();
            
            Tutor* tutorPtr = dynamic_cast<Tutor*>(currentUser.get());
            Teacher* teacherPtr = dynamic_cast<Teacher*>(currentUser.get());
            Student* studentPtr = dynamic_cast<Student*>(currentUser.get());

            int choice = 0;

            if (tutorPtr || teacherPtr) {
                 // --- ADMIN MENU ---
                 std::cout << "\033[1;33m[ADMIN MENU]\033[0m\n";
                 std::cout << "  1. View & Filter All Users.\n";
                 std::cout << "  2. Update Student Subject Grade.\n"; 
                 std::cout << "  3. Unlock/Reset Student Account.\n";
                 std::cout << "  4. Change My Own Password.\n";
                 std::cout << "  0. Logout.\n";
                 
                 std::cout << "Select action: ";
                 if (!(std::cin >> choice)) choice = 0;

                 if (choice == 1) {
                     clearScreen();
                     displayHeader("ALL REGISTERED USERS (Filtering)");
                     std::cout << "Filter by Status:\n  1. All Users\n  2. Locked Users\n  3. Students Only\nSelect filter: ";
                     int filter_choice;
                     if (!(std::cin >> filter_choice)) filter_choice = 1;
                     
                     std::cout << "----------------------------------------------------------\n";
                     
                     // Filter Logic
                     for (const auto& p : service.getAllUsers()) {
                        bool should_display = true;
                        if (filter_choice == 2 && !p->isLocked()) {
                            should_display = false; 
                        } else if (filter_choice == 3 && dynamic_cast<Student*>(p.get()) == nullptr) {
                            should_display = false; 
                        }
                        
                        if (should_display) {
                            std::string role;
                            if (dynamic_cast<Student*>(p.get())) role = "Student";
                            else if (dynamic_cast<Tutor*>(p.get())) role = "Tutor";
                            else if (dynamic_cast<Teacher*>(p.get())) role = "Teacher";
                            
                            std::cout << "ID: " << std::setw(4) << p->getUserId() 
                                      << " | Role: " << std::setw(10) << role
                                      << " | Name: " << std::setw(20) << p->getName() 
                                      << (p->isLocked() ? "\033[1;31m (LOCKED)\033[0m" : "\033[32m (Active)\033[0m")
                                      << "\n";
                        }
                     }
                     std::cout << "\nPress Enter to return to admin menu...";
                     std::cin.ignore(); 
                     std::cin.get();
                 } else if (choice == 2) {
                     std::cout << "Enter Student ID to update grade: ";
                     int sid;
                     std::cin >> sid;

                     std::shared_ptr<Person> studentUser = service.findUser(sid);
                     Student* targetStudent = dynamic_cast<Student*>(studentUser.get());
                     
                     if (targetStudent) {
                         std::cout << "\nSubjects for " << targetStudent->getName() << ":\n";
                         
                         std::vector<Subject>& subjects = targetStudent->getEnrolledSubjects();
                         for(size_t i = 0; i < subjects.size(); ++i) {
                             std::cout << "  [" << i + 1 << "] " << subjects[i].name << " (Current Grade: " << subjects[i].grade << ")\n";
                         }
                         
                         int sub_index;
                         std::cout << "Select subject number (1-" << subjects.size() << "): ";
                         std::cin >> sub_index;

                         if (sub_index > 0 && (size_t)sub_index <= subjects.size()) {
                             int new_grade;
                             std::cout << "Enter new numerical grade (0-100): ";
                             std::cin >> new_grade;
                             
                             service.updateStudentGrade(sid, sub_index, new_grade);
                         } else {
                             std::cout << "\033[1;31m[ERROR]\033[0m Invalid subject number.\n";
                         }
                     } else {
                         std::cout << "\033[1;31m[ERROR]\033[0m Student ID not found.\n";
                     }
                     std::cout << "\nPress Enter to continue...";
                     std::cin.ignore(); std::cin.get();

                 } else if (choice == 3) {
                     std::cout << "Enter Student ID to unlock/reset: ";
                     int sid;
                     std::cin >> sid;
                     std::cout << "Enter new password for student ID " << sid << ": ";
                     std::string npwd;
                     std::cin >> npwd;
                     service.resetStudentAccount(sid, npwd);
                     std::cout << "\nPress Enter to continue...";
                     std::cin.ignore(); std::cin.get();
                 } else if (choice == 4) {
                     std::cout << "Enter new password for your account: ";
                     std::string npwd;
                     std::cin >> npwd;
                     currentUser->resetPassword(npwd);
                     std::cout << "\nPress Enter to continue...";
                     std::cin.ignore(); std::cin.get();
                 } else if (choice == 0) {
                     currentUser = nullptr; // Logout
                 }
            } 
            
            else if (studentPtr) {
                // --- STUDENT MENU ---
                std::cout << "\033[1;33m[STUDENT MENU]\033[0m\n";
                std::cout << "  1. Enroll in a new subject (Unique Feature).\n";
                std::cout << "  0. Logout.\n";

                std::cout << "Select action: ";
                if (!(std::cin >> choice)) choice = 0;
                
                if (choice == 1) {
                    clearScreen();
                    displayHeader("SUBJECT ENROLLMENT");
                    
                    std::cout << "Available Subjects:\n";
                    for(size_t i = 0; i < AvailableSubjects.size(); ++i) {
                        std::cout << "  [" << i + 1 << "] " << AvailableSubjects[i] << "\n";
                    }
                    std::cout << "----------------------------------------------------------\n";
                    std::cout << "Select subject number to enroll: ";
                    
                    int sub_choice;
                    if (std::cin >> sub_choice && sub_choice > 0 && (size_t)sub_choice <= AvailableSubjects.size()) {
                        studentPtr->enrollSubject(AvailableSubjects[sub_choice - 1]);
                    } else {
                         std::cout << "\033[1;31m[ERROR]\033[0m Invalid selection.\n";
                    }
                    std::cout << "\nPress Enter to continue...";
                    std::cin.ignore(); 
                    std::cin.get();
                } else if (choice == 0) {
                    currentUser = nullptr; // Logout
                }
            }
            
            std::cin.ignore(10000, '\n'); 
        } // End Session Loop
    } // End Main Loop

    clearScreen();
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";
    std::cout << "\033[1;33m" << std::setw(50) << "Thank you for using the ERP System." << "\033[0m\n";
    std::cout << "\033[1;36m" << HEADER_LINE << "\033[0m\n";

    return 0;
}
