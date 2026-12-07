#include "Contact_GX.h"
#include "BST_GX.h"
#include "DoublyLinkedList_GX.h"
#include "HashTable_GX.h"
#include "RecentlyViewed_GX.h"
#include "Trie_GX.h"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <stack>
#include <limits>
#include <fstream>

using namespace std;

unordered_set<Contact_GX*> allContacts;
RecentlyViewed_GX recentViewed;
Trie_GX nameTrie;

enum ActionType { ACTION_ADD, ACTION_DELETE };

struct Action
{
    ActionType type;
    string name;
    string phone;
    string email;
};

stack<Action> undoStack;

const string DATA_FILE = "contacts.txt";

string readInput(const string& message)
{
    string input;
    cout << message << flush;
    getline(cin, input);
    return input;
}

void printContactLine(const Contact_GX* c)
{
    cout << "Name: " << c->name
         << " | Phone: " << c->phone
         << " | Email: " << c->email << "\n";
}

bool insertEverywhere(const string& name, const string& phone, const string& email,
                      HashTable_GX& hashTable,
                      DoublyLinkedList_GX& contactsList,
                      BST_GX& bst)
{
    if (hashTable.search_GX(phone) != nullptr)
        return false;

    Contact_GX* contact = new Contact_GX(name, phone, email);
    hashTable.insert_GX(contact);
    contactsList.insertSorted_GX(contact);
    bst.insert_GX(contact);
    allContacts.insert(contact);
    nameTrie.insert_GX(contact);
    return true;
}

bool removeEverywhere(const string& phone,
                      HashTable_GX& hashTable,
                      DoublyLinkedList_GX& contactsList,
                      BST_GX& bst)
{
    Contact_GX* contact = hashTable.search_GX(phone);
    if (contact == nullptr)
        return false;

    bst.deleteContact_GX(contact->name, contact->phone);
    contactsList.remove_GX(contact);
    hashTable.remove_GX(phone);

    nameTrie.remove_GX(contact->name, contact);
    recentViewed.remove_GX(contact);

    allContacts.erase(contact);
    delete contact;
    return true;
}

void addContact(HashTable_GX& hashTable,
                DoublyLinkedList_GX& contactsList,
                BST_GX& bst)
{
    string name  = readInput("Enter Name: ");
    string phone = readInput("Enter Phone: ");
    string email = readInput("Enter Email: ");

    if (name.empty() || phone.empty())
    {
        cout << "[Error] Name and phone cannot be empty.\n";
        return;
    }

    if (!insertEverywhere(name, phone, email, hashTable, contactsList, bst))
    {
        cout << "[Error] Phone number already exists.\n";
        return;
    }

    undoStack.push({ACTION_ADD, name, phone, email});

    cout << "[Success] Contact '" << name << "' added.\n";
}

void searchByPhone(HashTable_GX& hashTable)
{
    string phone = readInput("Enter Phone: ");

    Contact_GX* found = hashTable.search_GX(phone);
    if (found == nullptr)
    {
        cout << "[Not Found] No contact with phone: " << phone << "\n";
        return;
    }

    cout << "Found -> ";
    printContactLine(found);

    recentViewed.add_GX(found);
}

void searchByName(BST_GX& bst)
{
    string name = readInput("Enter Name: ");

    vector<Contact_GX*> results = bst.search_GX(name);
    if (results.empty())
    {
        cout << "[Not Found] No contact with name: " << name << "\n";
        return;
    }

    cout << "--- Match for '" << name << "' ---\n";
    for (Contact_GX* c : results) {
        printContactLine(c);
        recentViewed.add_GX(c);
    }

}

void deleteContact(HashTable_GX& hashTable,
                   DoublyLinkedList_GX& contactsList,
                   BST_GX& bst)
{
    string phone = readInput("Enter Phone to Delete: ");

    Contact_GX* contact = hashTable.search_GX(phone);
    if (contact == nullptr)
    {
        cout << "[Error] Contact not found.\n";
        return;
    }

    Action action{ACTION_DELETE, contact->name, contact->phone, contact->email};

    removeEverywhere(phone, hashTable, contactsList, bst);
    undoStack.push(action);

    cout << "[Deleted] Removed contact '" << action.name << "'.\n";
}

void displayAll(DoublyLinkedList_GX& contactsList)
{
    contactsList.displayAll_GX();
}

void updateContact(HashTable_GX& hashTable,
                   DoublyLinkedList_GX& contactsList,
                   BST_GX& bst)
{
    string oldPhone = readInput("Enter Phone of Contact to Update: ");

    Contact_GX* contact = hashTable.search_GX(oldPhone);
    if (contact == nullptr)
    {
        cout << "[Error] Contact not found.\n";
        return;
    }

    cout << "(Press Enter to keep the current value)\n";
    string newName  = readInput("New Name [" + contact->name + "]: ");
    string newPhone = readInput("New Phone [" + contact->phone + "]: ");
    string newEmail = readInput("New Email [" + contact->email + "]: ");

    if (newName.empty())  newName  = contact->name;
    if (newPhone.empty()) newPhone = contact->phone;
    if (newEmail.empty()) newEmail = contact->email;

    Contact_GX* existing = hashTable.search_GX(newPhone);
    if (existing != nullptr && existing != contact)
    {
        cout << "[Error] Phone number already exists.\n";
        return;
    }

    nameTrie.remove_GX(contact->name, contact);

    bst.deleteContact_GX(contact->name, contact->phone);
    contactsList.remove_GX(contact);
    hashTable.remove_GX(oldPhone);

    contact->name  = newName;
    contact->phone = newPhone;
    contact->email = newEmail;

    hashTable.insert_GX(contact);
    contactsList.insertSorted_GX(contact);
    bst.insert_GX(contact);

    nameTrie.insert_GX(contact);

    cout << "[Success] Contact '" << contact->name << "' updated.\n";
}
void undoLastAction(HashTable_GX& hashTable,
                    DoublyLinkedList_GX& contactsList,
                    BST_GX& bst)
{
    if (undoStack.empty())
    {
        cout << "[Error] Nothing to undo.\n";
        return;
    }

    Action action = undoStack.top();
    undoStack.pop();

    if (action.type == ACTION_ADD)
    {
        if (removeEverywhere(action.phone, hashTable, contactsList, bst))
            cout << "[Undo] Removed contact '" << action.name << "' (add undone).\n";
        else
            cout << "[Error] Cannot undo: contact was changed or removed.\n";
    }
    else
    {
        if (insertEverywhere(action.name, action.phone, action.email,
                             hashTable, contactsList, bst))
            cout << "[Undo] Restored contact '" << action.name << "'.\n";
        else
            cout << "[Error] Cannot undo: phone number is now used by another contact.\n";
    }
}

void searchByPrefix() {
    string prefix = readInput("Enter Name Prefix: ");

    vector<Contact_GX*> results =
        nameTrie.searchPrefix_GX(prefix);

    if (results.empty()) {
        cout << "[Not Found] No matching contacts.\n";
        return;
    }

    cout << "\nContacts starting with '"
         << prefix << "':\n";

    for (Contact_GX* c : results) {
        printContactLine(c);
        recentViewed.add_GX(c);
    }
}

void displayRecentlyViewed() {
    recentViewed.display_GX();
}

string askFileName()
{
    string file = readInput("File name [" + DATA_FILE + "]: ");
    if (file.empty())
        return DATA_FILE;
    return file;
}

bool saveToFile(const string& filename)
{
    ofstream out(filename);
    if (!out)
    {
        cout << "[Error] Cannot open '" << filename << "' for writing.\n";
        return false;
    }

    int saved = 0;
    for (Contact_GX* c : allContacts)
    {
        string name = c->name, phone = c->phone, email = c->email;
        for (string* field : { &name, &phone, &email })
            for (char& ch : *field)
                if (ch == '\t' || ch == '\n' || ch == '\r')
                    ch = ' ';

        out << name << '\t' << phone << '\t' << email << '\n';
        ++saved;
    }

    out.flush();
    if (!out)
    {
        cout << "[Error] Writing to '" << filename << "' failed.\n";
        return false;
    }

    cout << "[Saved] " << saved << " contact(s) written to '" << filename << "'.\n";
    return true;
}

bool loadFromFile(const string& filename,
                  HashTable_GX& hashTable,
                  DoublyLinkedList_GX& contactsList,
                  BST_GX& bst)
{
    ifstream in(filename);
    if (!in)
    {
        cout << "[Error] Cannot open '" << filename << "' for reading.\n";
        return false;
    }

    string line;
    int loaded = 0, skipped = 0;

    while (getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        size_t p1 = line.find('\t');
        size_t p2 = (p1 == string::npos) ? string::npos : line.find('\t', p1 + 1);
        if (p1 == string::npos || p2 == string::npos)
        {
            ++skipped;
            continue;
        }

        string name  = line.substr(0, p1);
        string phone = line.substr(p1 + 1, p2 - p1 - 1);
        string email = line.substr(p2 + 1);

        if (name.empty() || phone.empty())
        {
            ++skipped;
            continue;
        }

        if (insertEverywhere(name, phone, email, hashTable, contactsList, bst))
            ++loaded;
        else
            ++skipped;
    }

    cout << "[Loaded] " << loaded << " contact(s) from '" << filename << "'";
    if (skipped > 0)
        cout << " (" << skipped << " skipped)";
    cout << ".\n";
    return true;
}

void printMenu() {
    cout << "\n1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Delete Contact\n"
         << "5. Display All (A-Z)\n"
         << "6. Update Contact\n"
         << "7. Undo Last Action\n"
         << "8. Recently Viewed Contacts\n"
         << "9. Search by Name Prefix\n"
         << "10. Save to File\n"
         << "11. Load from File\n"
         << "12. Exit\n";
}

int main()
{
    cout << unitbuf;

    DoublyLinkedList_GX contactsList;
    HashTable_GX hashTable;
    BST_GX bst;

    {
        ifstream probe(DATA_FILE);
        if (probe)
        {
            probe.close();
            loadFromFile(DATA_FILE, hashTable, contactsList, bst);
        }
    }

    int choice = 0;

    do
    {
        printMenu();
        cout << "Choice: " << flush;

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;

            cout << "[Error] Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1: addContact(hashTable, contactsList, bst);    break;
            case 2: searchByPhone(hashTable);                    break;
            case 3: searchByName(bst);                           break;
            case 4: deleteContact(hashTable, contactsList, bst); break;
            case 5: displayAll(contactsList);                    break;
            case 6: updateContact(hashTable, contactsList, bst); break;
            case 7: undoLastAction(hashTable, contactsList, bst); break;
            case 8: displayRecentlyViewed(); break;
            case 9: searchByPrefix(); break;
            case 10: saveToFile(askFileName());                  break;
            case 11: loadFromFile(askFileName(), hashTable, contactsList, bst); break;
            case 12: break;
            default: cout << "[Error] Invalid choice. Choose 1-12.\n";
        }

    } while (choice != 12);

    saveToFile(DATA_FILE);

    contactsList.clear_GX();
    hashTable.clear_GX();
    for (Contact_GX* c : allContacts)
        delete c;
    allContacts.clear();

    return 0;
}