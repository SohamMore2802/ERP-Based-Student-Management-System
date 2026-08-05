let users = JSON.parse(localStorage.getItem("erp_users") || "[]");
if (users.length === 0) seedDefaults();
let currentUser = null;

function seedDefaults() {
  users = [
    {id:101, name:"Soham More", role:"Student", password:"pass123", locked:false, loginAttempts:0,
      subjects:[{name:"MATH205 - Calculus", status:"Completed", grade:85},
                {name:"PHYS110 - Mechanics", status:"Enrolled", grade:0}]},
    {id:102, name:"Samarth Patil", role:"Student", password:"testpass", locked:false, loginAttempts:0,
      subjects:[{name:"CS401 - Database Systems", status:"Failed", grade:40}]},
    {id:201, name:"Mentor Virajas", role:"Tutor", password:"tutorpass", locked:false, loginAttempts:0, subjects:[]},
    {id:301, name:"Professor Abhinav", role:"Teacher", password:"teachpass", locked:false, loginAttempts:0, subjects:[]}
  ];
  save();
}

function save() { localStorage.setItem("erp_users", JSON.stringify(users)); }
function findUser(id) { return users.find(u => u.id == id); }

// -------- LOGIN ----------
function login() {
  const id = parseInt(document.getElementById("login-id").value);
  const pass = document.getElementById("login-pass").value;
  const msg = document.getElementById("login-msg");
  const u = findUser(id);

  if(!u) return msg.textContent = "User not found.";
  if(u.locked) return msg.textContent = "Account locked.";

  if(u.password === pass) {
    u.loginAttempts = 0;
    currentUser = u;
    save();
    showDashboard();
  } else {
    u.loginAttempts++;
    if(u.role === "Student" && u.loginAttempts >= 5) u.locked = true;
    save();
    msg.textContent = "Invalid password.";
  }
}

function logout() {
  currentUser = null;
  document.getElementById("dashboard").classList.add("hidden");
  document.getElementById("login-section").classList.remove("hidden");
}

// -------- DASHBOARD ----------
function showDashboard() {
  document.getElementById("login-section").classList.add("hidden");
  document.getElementById("dashboard").classList.remove("hidden");
  document.getElementById("welcome").textContent = `Welcome, ${currentUser.name} (${currentUser.role})`;

  document.getElementById("student-panel").classList.toggle("hidden", currentUser.role !== "Student");
  document.getElementById("tutor-panel").classList.toggle("hidden", currentUser.role !== "Tutor");
  document.getElementById("teacher-panel").classList.toggle("hidden", currentUser.role !== "Teacher");

  if(currentUser.role === "Student") renderSubjects();
}

// -------- STUDENT ----------
function renderSubjects() {
  const table = document.getElementById("subject-table");
  table.innerHTML = "<tr><th>#</th><th>Subject</th><th>Status</th><th>Grade</th></tr>";
  currentUser.subjects.forEach((s, i) => {
    table.innerHTML += `<tr><td>${i+1}</td><td>${s.name}</td><td>${s.status}</td><td>${s.grade}</td></tr>`;
  });
}

function enroll() {
  const sub = document.getElementById("new-subject").value.trim();
  if(!sub) return alert("Enter a subject name.");
  if(currentUser.subjects.some(x => x.name === sub)) return alert("Already enrolled.");
  currentUser.subjects.push({name: sub, status: "Enrolled", grade: 0});
  save(); renderSubjects(); alert("Enrolled successfully.");
}

function changePassword() {
  const np = document.getElementById("new-pass").value.trim();
  if(!np) return alert("Enter a new password.");
  currentUser.password = np;
  save();
  alert("Password changed!");
}

function generateReport() {
  let txt = `=== REPORT CARD ===\nName: ${currentUser.name}\nID: ${currentUser.id}\n-------------------\n`;
  let sum = 0, count = 0;
  currentUser.subjects.forEach(s => {
    txt += `${s.name} | Grade: ${s.grade} | Status: ${s.status}\n`;
    if(s.status !== "Enrolled") { sum += s.grade; count++; }
  });
  txt += count ? `Average: ${(sum/count).toFixed(2)}` : "Average: N/A";
  document.getElementById("report").textContent = txt;
}

// -------- TUTOR ----------
function resetPassword() {
  const id = parseInt(document.getElementById("reset-id").value);
  const np = document.getElementById("reset-pass").value.trim();
  const s = findUser(id);
  if(!s || s.role !== "Student") return alert("Invalid student ID.");
  s.locked = false; s.loginAttempts = 0; s.password = np;
  save();
  alert("Password reset successfully.");
}

// -------- TEACHER ----------
function viewUsers() {
  const list = document.getElementById("user-list");
  let html = "<table><tr><th>ID</th><th>Name</th><th>Role</th><th>Locked</th><th>Attempts</th><th>Subjects</th></tr>";
  users.forEach(u => {
    html += `<tr><td>${u.id}</td><td>${u.name}</td><td>${u.role}</td><td>${u.locked}</td><td>${u.loginAttempts}</td><td>${u.subjects.length}</td></tr>`;
  });
  html += "</table>";
  list.innerHTML = html;
}

function updateGrade() {
  const sid = parseInt(document.getElementById("grade-id").value);
  const subIndex = parseInt(document.getElementById("grade-index").value);
  const grade = parseInt(document.getElementById("grade-val").value);
  const s = findUser(sid);
  if(!s || s.role !== "Student") return alert("Invalid student ID.");
  if(subIndex <= 0 || subIndex > s.subjects.length) return alert("Invalid subject index.");
  s.subjects[subIndex-1].grade = grade;
  s.subjects[subIndex-1].status = (grade >= 40 ? "Completed" : "Failed");
  save();
  alert("Grade updated!");
}

function addStudent() {
  const id = parseInt(document.getElementById("add-id").value);
  const name = document.getElementById("add-name").value.trim();
  const pass = document.getElementById("add-pass").value.trim();
  if(findUser(id)) return alert("ID already exists.");
  users.push({id, name, role:"Student", password:pass, locked:false, loginAttempts:0, subjects:[]});
  save();
  alert("Student added successfully.");
}

function removeUser() {
  const id = parseInt(document.getElementById("remove-id").value);
  const index = users.findIndex(u => u.id === id);
  if(index === -1) return alert("User not found.");
  users.splice(index, 1);
  save();
  alert("User removed.");
}
