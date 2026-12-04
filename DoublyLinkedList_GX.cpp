#include "DoublyLinkedList_GX.h"

#include <iostream>
#include <string>

DoublyLinkedList_GX::DoublyLinkedList_GX()
    : head(nullptr), tail(nullptr), count(0) {
}

DoublyLinkedList_GX::~DoublyLinkedList_GX() {

    clear_GX();
}

void DoublyLinkedList_GX::insertSorted_GX(Contact_GX* contact) {
    if (contact == nullptr) {
        return;
    }

    Contact_GX* check = head;
    while (check != nullptr) {
        if (check == contact) {
            return;
        }
        check = check->next;
    }

    if (contact->prev != nullptr || contact->next != nullptr) {
        return;
    }


    if (head == nullptr) {
        head = tail = contact;
        ++count;
        return;
    }

    if (contact->name < head->name) {
        contact->next = head;
        head->prev = contact;
        head = contact;
        ++count;
        return;
    }

    Contact_GX* current = head;
    while (current != nullptr && current->name <= contact->name) {
        current = current->next;
    }

    if (current == nullptr) {
        contact->prev = tail;
        tail->next = contact;
        tail = contact;
        ++count;
        return;
    }

    Contact_GX* previous = current->prev;
    contact->next = current;
    contact->prev = previous;
    previous->next = contact;
    current->prev = contact;
    ++count;
}

bool DoublyLinkedList_GX::remove_GX(Contact_GX* contact) {
    if (contact == nullptr) {
        return false;
    }

    Contact_GX* current = head;
    while (current != nullptr && current != contact) {
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (contact == head) {
        head = contact->next;
    } else {
        contact->prev->next = contact->next;
    }

    if (contact == tail) {
        tail = contact->prev;
    } else {
        contact->next->prev = contact->prev;
    }

    contact->prev = nullptr;
    contact->next = nullptr;
    --count;

    return true;
}

void DoublyLinkedList_GX::displayAll_GX() const {
    if (head == nullptr) {
        std::cout << "Contact list is empty.\n";
        return;
    }

    std::cout << "\nContacts (A-Z):\n";
    std::cout << "----------------------------------------\n";

    Contact_GX* current = head;
    while (current != nullptr) {
        std::cout << "Name : " << current->name << '\n'
                  << "Phone: " << current->phone << '\n'
                  << "Email: " << current->email << '\n'
                  << "----------------------------------------\n";
        current = current->next;
    }
}

int DoublyLinkedList_GX::getCount_GX() const {
    return count;
}

bool DoublyLinkedList_GX::isEmpty_GX() const {
    return head == nullptr;
}

void DoublyLinkedList_GX::clear_GX() {
    Contact_GX* current = head;

    while (current != nullptr) {
        Contact_GX* nextContact = current->next;
        current->prev = nullptr;
        current->next = nullptr;
        current = nextContact;
    }

    head = nullptr;
    tail = nullptr;
    count = 0;
}
