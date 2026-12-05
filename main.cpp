
#include "Contact_GX.h"
#include "BST_GX.h"
#include "DoublyLinkedList_GX.h"
#include "HashTable_GX.h"
#include <iostream>

using namespace std;

int main() {

    DoublyLinkedList_GX contactsList;
    HashTable_GX hashTable;
    BST_GX bst;

    Contact_GX* sara = new Contact_GX("Sara", "01011111111", "sara@email.com");
    Contact_GX* ahmed = new Contact_GX("Ahmed", "01022222222", "ahmed@email.com");
    Contact_GX* mona = new Contact_GX("Mona", "01033333333", "mona@email.com");
    Contact_GX* youssef = new Contact_GX("Youssef", "01044444444", "youssef@email.com");

    // INSERT CONTACTS
    hashTable.insert_GX(sara);
    hashTable.insert_GX(ahmed);
    hashTable.insert_GX(mona);
    hashTable.insert_GX(youssef);

    contactsList.insertSorted_GX(sara);
    contactsList.insertSorted_GX(ahmed);
    contactsList.insertSorted_GX(mona);
    contactsList.insertSorted_GX(youssef);
    bst.insert_GX(sara);
    bst.insert_GX(ahmed);
    bst.insert_GX(mona);
    bst.insert_GX(youssef);

    cout << "Number of contacts: "
        << contactsList.getCount_GX() << '\n';

    cout << "Hash Table Count: "
        << hashTable.getCount_GX() << '\n';

    contactsList.displayAll_GX();


    // SEARCH BY PHONE
    cout << "\nSearching for Ahmed...\n";

    Contact_GX* found = hashTable.search_GX("01022222222");

    if (found != nullptr) {
        cout << found->name << " | "
            << found->phone << " | "
            << found->email << '\n';
    }
    else {
        cout << "Contact not found.\n";
    }


    // SEARCH FOR NON-EXISTENT CONTACT
    cout << "\nSearch missing phone: "
        << (hashTable.search_GX("00000000000") == nullptr
            ? "PASS (not found)" : "FAIL") << '\n';


    // REMOVE A CONTACT
   
cout << "\nRemoving Mona...\n";

bool hashRemoved = hashTable.remove_GX(mona->phone);
bool listRemoved = contactsList.remove_GX(mona);

if (hashRemoved && listRemoved)
{
    bst.deleteContact_GX(mona->name, mona->phone);

    cout << "Mona was removed.\n";

    delete mona;
    mona = nullptr;
}
else
{
    cout << "Delete failed.\n";
}

    contactsList.displayAll_GX();
    cout << "\nDisplaying contacts using BST:\n";
    bst.display_GX();

    cout << "\nHash Table Count: "
        << hashTable.getCount_GX() << endl;


    // UPDATE PHONE NUMBER
    cout << "\nUpdating Sara's phone...\n";

    if (hashTable.updatePhone_GX(
        "01011111111",
        "01099999999",
        sara)) {

        cout << "Phone updated successfully.\n";
    }
    else {
        cout << "Update failed.\n";
    }


    // SEARCH USING NEW PHONE
    cout << "\nSearching using new phone...\n";

    found = hashTable.search_GX("01099999999");

    if (found != nullptr) {
        cout << found->name << " | "
            << found->phone << " | "
            << found->email << endl;
    }
    else {
        cout << "Contact not found.\n";
    }
    cout << "\nSearching by name: Ahmed\n";

vector<Contact_GX*> results = bst.search_GX("Ahmed");

if (!results.empty())
{
    for (Contact_GX* c : results)
    {
        cout << c->name << " | "
             << c->phone << " | "
             << c->email << endl;
    }
}
else
{
    cout << "Contact not found.\n";
}



    // UPDATE NON-EXISTENT OLD PHONE
    cout << "Update missing phone: "
        << (!hashTable.updatePhone_GX(
            "00000000000", "01055555555", sara)
            ? "PASS" : "FAIL") << '\n';


    // FINAL COUNT
    cout << "\nFinal Hash Table Count: "
        << hashTable.getCount_GX();


    // CLEAR
    hashTable.clear_GX();
    contactsList.clear_GX();


    // DELETE CONTACT OBJECTS
    delete sara;
    delete ahmed;
    delete youssef;

    return 0;
}
