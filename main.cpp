#include "Contact_GX.h"
#include "DoublyLinkedList_GX.h"

#include <iostream>

int main() {
    DoublyLinkedList_GX contactsList;
    Contact_GX* sara = new Contact_GX("Sara", "01011111111", "sara@email.com");
    Contact_GX* ahmed = new Contact_GX("Ahmed", "01022222222", "ahmed@email.com");
    Contact_GX* mona = new Contact_GX("Mona", "01033333333", "mona@email.com");
    Contact_GX* youssef = new Contact_GX("Youssef", "01044444444", "youssef@email.com");

    contactsList.insertSorted_GX(sara);
    contactsList.insertSorted_GX(ahmed);
    contactsList.insertSorted_GX(mona);
    contactsList.insertSorted_GX(youssef);

    std::cout << "Number of contacts: " << contactsList.getCount_GX() << '\n';
    contactsList.displayAll_GX();

    std::cout << "\nRemoving Mona...\n";
    if (contactsList.remove_GX(mona)) {
        std::cout << "Mona was removed from the list.\n";
    }
    delete mona;
    contactsList.displayAll_GX();
    contactsList.clear_GX();
    delete sara;
    delete ahmed;
    delete youssef;

    return 0;
}
