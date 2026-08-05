# 🎓 ERP-Based Student Management System

![C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![Frontend](https://img.shields.io/badge/Web-HTML5%20%7C%20CSS3%20%7C%20JS-orange.svg)
![Architecture](https://img.shields.io/badge/Architecture-OOP%20%26%20RBAC-green.svg)
![License](https://img.shields.io/badge/License-MIT-purple.svg)

An end-to-end **Enterprise Resource Planning (ERP) Student Management System** built with object-oriented **C++** core logic and an interactive **Web Frontend**. The application features robust **Role-Based Access Control (RBAC)**, academic record tracking, security protection, and persistent file storage.

---

## 🌟 Key Features

### 👥 Role-Based Access Control (RBAC)
- **Student Portal**:
  - View enrolled subjects, status, and numerical grades out of 100.
  - Enroll in new available courses.
  - Generate academic progress reports and transcript summaries.
  - Self-service password changes.
- **Teacher / Tutor Panel**:
  - Grade student subject submissions and update course status (*Enrolled*, *Completed*, *Failed*).
  - Search student records and issue password resets for locked student accounts.
- **Administrator Console**:
  - Full user management: Create, update, or lock/unlock Student and Teacher accounts.
  - System-wide subject allocation and user listing.
  - Financial & Fee payment tracking.

### 🔒 Security & Authentication
- **Account Lockout System**: Automatically locks accounts after repeated failed login attempts to prevent brute-force attacks.
- **Role Isolation**: Strict permission boundaries between Students, Teachers, and Admins.
- **Password Reset Mechanism**: Self-service for logged-in users and admin/tutor reset capabilities for locked accounts.

### 🖥️ Dual-Interface Support
- **CLI Console (C++)**: Rich interactive command-line interface with ANSI color highlights and formatted tables.
- **Web Dashboard**: Modern, responsive HTML/CSS/JavaScript web interface with dedicated panels per user role.

### 💾 Data Persistence
- Built-in file I/O system (`erp_data.txt`) to save user data, enrollments, and academic states across application restarts.

---

## 🏗️ Architecture & OOP Design

The core system is structured around fundamental Object-Oriented Programming (OOP) principles:

- **Abstraction**: Base class `Person` defines common properties (`userId`, `name`, `password`, `locked`) and pure virtual methods for polymorphic behavior.
- **Inheritance**: Specialized classes (`Student`, `Teacher`, `Admin`) extend `Person` to implement role-specific behaviors.
- **Encapsulation**: Protected member variables with public getter/setter accessors.
- **Polymorphism**: Dynamic dispatch for user authentication, dashboard displays, and info reporting.

---

## 📁 Project Structure

```
ERP-Based-Student-Management-System/
├── main.cpp              # Primary C++ CLI application with full RBAC & terminal UI
├── main2.cpp             # Enhanced C++ engine with extended OOP modules
├── ui_menu.cpp           # Terminal menu navigation and ANSI color formatting
├── erp_data.txt          # Persistent data store for user records and subjects
├── Web/                  # Web Interface & Backend Connectors
│   ├── cpp/              # C++ application logic modules for Web backend
│   │   ├── main.cpp
│   │   ├── erp_app.cpp
│   │   └── finale.cpp
│   └── web/              # Web Frontend files
│       ├── index.html    # Single-page dashboard interface
│       ├── style.css     # Clean responsive styling
│       └── script.js     # Interactivity, role handling & API connectors
└── .gitignore            # Excludes build binaries (*.exe) & temp files
```

---

## 🚀 Getting Started

### Prerequisites
- **C++ Compiler**: `g++` (GCC 7.0 or higher) or `clang++` supporting **C++17**.
- **Web Browser**: Any modern browser (Chrome, Firefox, Edge, Safari).

---

### 💻 Running the C++ CLI Application

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/SohamMore2802/ERP-Based-Student-Management-System.git
   cd ERP-Based-Student-Management-System
   ```

2. **Compile the Core Application**:
   ```bash
   g++ -std=c++17 main.cpp -o erp_system
   ```

3. **Run the Application**:
   - **Windows**:
     ```cmd
     erp_system.exe
     ```
   - **Linux / macOS**:
     ```bash
     ./erp_system
     ```

---

### 🌐 Running the Web Interface

1. Navigate to the `Web/web/` folder:
   ```bash
   cd Web/web
   ```
2. Open `index.html` directly in your web browser, or serve it using a local HTTP server:
   ```bash
   # Using Python 3 HTTP Server
   python -m http.server 8000
   ```
3. Open `http://localhost:8000` in your web browser.

---

## 🧪 Default Test Credentials

| Role | User ID | Password | Access Rights |
| :--- | :--- | :--- | :--- |
| **Student** | `101` | `pass123` | View grades, enroll subjects, report card |
| **Teacher** | `201` | `teach123` | View student list, grade subjects, account resets |
| **Admin** | `301` | `admin123` | Full user & system management |

---

## 🔮 Future Enhancements

- [ ] Integration with SQLite/MySQL database for scalable persistence.
- [ ] RESTful C++ Web Server wrapper (using Crow / Pistache).
- [ ] Attendance tracking and analytics chart visualizations.
- [ ] PDF Export capability for Student Transcripts and Fee Receipts.

---

## 📜 License

This project is licensed under the **MIT License** - feel free to modify and use it for learning and development.