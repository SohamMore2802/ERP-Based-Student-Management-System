// menu_ui.cpp
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <limits>

// ---------- Minimal Menu Framework ----------
struct MenuItem {
    std::string label;
    std::function<void()> action;
    bool is_separator = false;

    static MenuItem separator() { return {"", []{}, true}; }
};

class Menu {
    std::string title_;
    std::vector<MenuItem> items_;
    bool show_back_;
    std::function<void()> on_back_;
public:
    Menu(std::string title, bool show_back = false, std::function<void()> on_back = nullptr)
        : title_(std::move(title)), show_back_(show_back), on_back_(std::move(on_back)) {}

    void add(const std::string& label, std::function<void()> action) {
        items_.push_back({label, std::move(action), false});
    }
    void add_separator() { items_.push_back(MenuItem::separator()); }

    static void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        std::cout << "\x1b[2J\x1b[H";
    #endif
    }

    static int readInt(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            int x;
            if (std::cin >> x) return x;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n[!] Invalid input. Please enter a number.\n\n";
        }
    }

    void run() {
        while (true) {
            clearScreen();
            std::cout << "\n==================== " << title_ << " ====================\n";
            int idx = 1;
            for (const auto& it : items_) {
                if (it.is_separator) {
                    std::cout << "----------------------------------------------------------\n";
                } else {
                    std::cout << "  " << idx++ << ". " << it.label << "\n";
                }
            }
            if (show_back_) {
                std::cout << "  0. " << "Back\n";
            } else {
                std::cout << "  0. " << "Exit\n";
            }
            std::cout << "----------------------------------------------------------\n";

            int choice = readInt("Select option: ");
            if (choice == 0) {
                if (on_back_) on_back_();
                break;
            }

            // Map visible index to items_ skipping separators
            int visible = 0;
            bool handled = false;
            for (const auto& it : items_) {
                if (it.is_separator) continue;
                ++visible;
                if (visible == choice) {
                    // consume trailing newline if any
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    try {
                        it.action();
                    } catch (const std::exception& e) {
                        std::cout << "\n[ERROR] " << e.what() << "\n";
                        std::cout << "Press Enter to continue..."; std::cin.get();
                    }
                    handled = true;
                    break;
                }
            }
            if (!handled) {
                std::cout << "\n[!] Invalid choice. Press Enter to try again...";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cin.get();
            }
        }
    }
};

// ---------- Demo wiring (replace with your ERP actions) ----------
// In your project, you can call service methods inside these lambdas.
// For example: service.updateStudentGrade(...), currentUser->resetPassword(...), etc.

void pauseLine() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

// Simulated actions
void enrollSubjectDemo() {
    std::cout << "\n[STUDENT] Enroll Subject\n";
    std::cout << "Available: 1) DBMS  2) SE  3) Linear Algebra  4) Tech Writing\n";
    int sel = Menu::readInt("Pick (1-4): ");
    std::cout << "Enrolled in option #" << sel << " successfully.\n";
    pauseLine();
}
void viewGradesDemo() {
    std::cout << "\n[STUDENT] My Grades\n";
    std::cout << " - DBMS: 85 (Completed)\n - SE:  -- (Enrolled)\n";
    pauseLine();
}
void updateGradeDemo() {
    std::cout << "\n[ADMIN] Update Student Grade\n";
    int sid = Menu::readInt("Student ID: ");
    int sub = Menu::readInt("Subject Index: ");
    int g   = Menu::readInt("New Grade (0-100): ");
    std::cout << "Grade updated for Student " << sid << ", Subject " << sub << " -> " << g << "\n";
    pauseLine();
}
void unlockResetDemo() {
    std::cout << "\n[ADMIN] Unlock & Reset Student Password\n";
    int sid = Menu::readInt("Student ID: ");
    std::string npwd;
    std::cout << "New Password: ";
    std::cin >> npwd;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Student " << sid << " unlocked and password reset.\n";
    pauseLine();
}
void listUsersDemo() {
    std::cout << "\n[ADMIN] Users (Filtered)\n";
    std::cout << "ID: 101 | Role: Student | Name: Soham More  (Active)\n";
    std::cout << "ID: 102 | Role: Student | Name: Samarth     (LOCKED)\n";
    std::cout << "ID: 201 | Role: Tutor   | Name: Virajas     (Active)\n";
    std::cout << "ID: 301 | Role: Teacher | Name: Abhinav     (Active)\n";
    pauseLine();
}
void changeOwnPasswordDemo() {
    std::cout << "\n[SELF] Change My Password\n";
    std::string npwd;
    std::cout << "Enter new password: ";
    std::cin >> npwd;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Password changed successfully.\n";
    pauseLine();
}

int main() {
    // --- Top-level role selection (you can plug in your login flow here) ---
    Menu roleMenu("ERP Student Management - Role Selection");
    roleMenu.add("Login as Student", [] {
        Menu student("Student Menu", /*show_back=*/true);
        student.add("Enroll in a Subject", enrollSubjectDemo);
        student.add("View My Grades",      viewGradesDemo);
        student.add_separator();
        student.add("Logout", []{ /* fallthrough to back */ });
        student.run();
    });
    roleMenu.add("Login as Mentor", [] {
        Menu mentor("Tutor Menu", /*show_back=*/true);
        mentor.add("View & Filter All Users", listUsersDemo);
        mentor.add("Update Student Grade",    updateGradeDemo);
        mentor.add("Change My Password",      changeOwnPasswordDemo);
        mentor.add_separator();
        mentor.add("Logout", []{});
        mentor.run();
    });
    roleMenu.add("Login as Teacher", [] {
        Menu teacher("Teacher/Admin Menu", /*show_back=*/true);
        teacher.add("View & Filter All Users", listUsersDemo);
        teacher.add("Update Student Grade",    updateGradeDemo);
        teacher.add("Unlock/Reset Student Account", unlockResetDemo);
        teacher.add("Change My Password",      changeOwnPasswordDemo);
        teacher.add_separator();
        teacher.add("Logout", []{});
        teacher.run();
    });
    roleMenu.run();

    std::cout << "\nThank you for using the ERP System.\n";
    return 0;
}
