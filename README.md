\# Contact Manager (C++)



A console-based Contact Management System built with \*\*C++20\*\*. The project allows users to add, search, update, delete, and organize contacts using multiple data structures.



\## Features



\- \*\*Add Contact:\*\* Add a new contact with a name, phone number, and email.

\- \*\*Search by Phone:\*\* Find a contact using their phone number.

\- \*\*Search by Name:\*\* Search for contacts by name.

\- \*\*Delete Contact:\*\* Remove an existing contact.

\- \*\*Display All Contacts:\*\* Display all contacts in alphabetical order (A–Z).

\- \*\*Update Contact:\*\* Modify an existing contact's information.

\- \*\*Undo Last Action:\*\* Undo the last supported operation using an Undo Stack.

\- \*\*Recently Viewed Contacts:\*\* Keep track of the last 5 viewed contacts.

\- \*\*Search by Name Prefix:\*\* Find contacts by entering the first characters of their names using a Trie.

&#x20; 

\## Data Structures Used



The project demonstrates the implementation and use of several data structures:



| Data Structure | Purpose |

|---|---|

| Hash Table | Fast contact lookup using phone numbers |

| Binary Search Tree (BST) | Organizing and managing contacts |

| Doubly Linked List | Maintaining contacts in sorted order |

| Stack | Supporting the Undo feature |

| Queue (Doubly Linked List) | Tracking recently viewed contacts |

| Trie | Efficient prefix-based name searching |



\## Technologies



\- C++

\- C++20

\- CMake 3.30+

\- Object-Oriented Programming (OOP)



\## Project Structure



```text

Contact\_Manager/

│

├── main.cpp

│

├── Contact\_GX.h

├── Contact\_GX.cpp

│

├── DoublyLinkedList\_GX.h

├── DoublyLinkedList\_GX.cpp

│

├── BST\_GX.h

├── BST\_GX.cpp

│

├── HashTable\_GX.h

├── HashTable\_GX.cpp

│

├── RecentlyViewed\_GX.h

├── RecentlyViewed\_GX.cpp

│

├── Trie\_GX.h

├── Trie\_GX.cpp

│

└── CMakeLists.txt

```



\## How to Build and Run



\### Requirements



Make sure you have installed:

\- A C++ compiler that supports C++20.

\- CMake version 3.30 or newer.



\### Build Instructions



1\. Clone the repository:



```bash

git clone https://github.com/yousefsayed10/Contact-Manager

```



2\. Navigate to the project directory:



```bash

cd Contact\_Manager

```



3\. Create a build directory:



```bash

cmake -S . -B build

```



4\. Build the project:



```bash

cmake --build build

```



5\. Run the executable:



\*\*Windows:\*\*

```bash

.\\build\\Debug\\Contact\_Manager.exe

```



If your generator places the executable directly inside `build`:



```bash

.\\build\\Contact\_Manager.exe

```



\*\*Linux / macOS:\*\*

```bash

./build/Contact\_Manager

```



\## Menu



When you run the program, the following menu is displayed:



```text

1\. Add Contact

2\. Search by Phone

3\. Search by Name

4\. Delete Contact

5\. Display All (A-Z)

6\. Update Contact

7\. Undo Last Action

8\. Recently Viewed Contacts

9\. Search by Name Prefix

10\. Exit

```



\## Learning Objectives



This project demonstrates practical applications of fundamental data structures, including:



\- Implementing and managing multiple data structures.

\- Understanding how different data structures work together.

\- Performing efficient searching and sorting operations.

\- Managing contact updates and deletions.

\- Implementing an Undo mechanism.

\- Using a Trie for prefix-based searching.



\## License



This project is available for educational purposes. You are welcome to explore, learn from, and improve the implementation.



