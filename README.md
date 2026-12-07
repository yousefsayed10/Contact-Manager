# 📇 Contact Manager (C++)

A console-based **Contact Management System** built with **C++20**, demonstrating the practical use of multiple data structures to efficiently store, search, organize, and manage contacts.

---

## ✨ Features

| Feature | Description |
|---|---|
| ➕ Add Contact | Add a new contact with a name, phone number, and email. |
| 🔍 Search by Phone | Find contacts using their phone numbers. |
| 🔎 Search by Name | Search for contacts by name. |
| 🗑️ Delete Contact | Remove an existing contact. |
| 📋 Display All Contacts | Display all contacts in alphabetical order (A–Z). |
| ✏️ Update Contact | Modify existing contact information. |
| ↩️ Undo Last Action | Undo the last supported operation using a Stack. |
| 🕘 Recently Viewed | Keep track of the last 5 viewed contacts. |
| 🌳 Prefix Search | Search for contacts by name prefix using a Trie. |

---

## 🧠 Data Structures

This project demonstrates how different data structures can work together in a real-world application.

| Data Structure | Purpose |
|---|---|
| Hash Table | Fast contact lookup using phone numbers. |
| Binary Search Tree (BST) | Organizing and managing contacts. |
| Doubly Linked List | Maintaining contacts in sorted order. |
| Stack | Implementing the Undo feature. |
| Queue | Tracking recently viewed contacts. |
| Trie | Efficient prefix-based name searching. |

---

## 🛠️ Technologies

- **Language:** C++
- **Standard:** C++20
- **Build System:** CMake 3.30+
- **Programming Concepts:** Object-Oriented Programming (OOP)
- **Core Concepts:** Data Structures & Algorithms

---

## 📁 Project Structure

```text
Contact-Manager/
│
├── main.cpp
│
├── Contact_GX.h
├── Contact_GX.cpp
│
├── DoublyLinkedList_GX.h
├── DoublyLinkedList_GX.cpp
│
├── BST_GX.h
├── BST_GX.cpp
│
├── HashTable_GX.h
├── HashTable_GX.cpp
│
├── RecentlyViewed_GX.h
├── RecentlyViewed_GX.cpp
│
├── Trie_GX.h
├── Trie_GX.cpp
│
└── CMakeLists.txt
```

---

## 🚀 Getting Started

### Prerequisites

Before building the project, make sure you have:

- A C++ compiler that supports **C++20**.
- **CMake 3.30** or newer.
- Git installed on your machine.

### 1. Clone the Repository

```bash
git clone https://github.com/yousefsayed10/Contact-Manager.git
```

### 2. Navigate to the Project Directory

```bash
cd Contact-Manager
```

### 3. Configure the Project

```bash
cmake -S . -B build
```

### 4. Build the Project

```bash
cmake --build build
```

### 5. Run the Application

**Windows:**

```bash
.\build\Debug\Contact_Manager.exe
```

If the executable is generated directly inside the build directory:

```bash
.\build\Contact_Manager.exe
```

**Linux / macOS:**

```bash
./build/Contact_Manager
```

---

## 🖥️ Application Menu

Once you run the application, the following menu will appear:

```text
====================================
       CONTACT MANAGEMENT SYSTEM
====================================

1.  Add Contact
2.  Search by Phone
3.  Search by Name
4.  Delete Contact
5.  Display All (A-Z)
6.  Update Contact
7.  Undo Last Action
8.  Recently Viewed Contacts
9.  Search by Name Prefix
10. Exit

====================================
Enter your choice:
```

---

## 🎯 Learning Objectives

Through this project, you can explore:

- Implementing multiple data structures in C++.
- Combining different data structures in one application.
- Understanding efficient searching and sorting techniques.
- Managing contact records through CRUD operations.
- Implementing an Undo mechanism using a Stack.
- Using a Trie for efficient prefix-based searching.
- Applying Object-Oriented Programming principles.

---

## 📜 License

This project is available for educational purposes. Feel free to explore, learn from, and improve the implementation.

---

**Built with C++20 ❤️**
