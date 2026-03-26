# CollabText - Terminal Based Collaborative Editor

## 🚀 Overview
CollabText is a terminal-based collaborative text editor built in C.  
It simulates real-world document collaboration with user authentication and role-based access control.

---

## 🚀 Features
- User Registration & Login System
- Role-Based Access (Admin, Editor, Viewer)
- Password Strength Validation
- Login Time Tracking
- Document Viewing & Editing
- Viewer Suggestion System
- File Handling using C

---

## 👥 User Roles
- **Admin/Editor**
  - Can view and edit the document
- **Viewer**
  - Can only view the document
  - Can suggest changes (stored separately)

---

## 📂 Files Used
- `users.txt` → stores user credentials and roles  
- `document.txt` → stores the main document content  
- `suggestions.txt` → stores viewer suggestions  

---

## 💡 Unique Points
- Role-based access control system
- Separate suggestion mechanism for viewers
- Simulates collaborative editing in a terminal environment
- Clean modular structure using functions

---

## 🛠 Technologies Used
- C Programming
- File Handling
- Structured Programming

---

## ▶️ How to Run
1. Compile the code: open main.c in Dev-C++