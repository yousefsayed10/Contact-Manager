#include "RecentlyViewed_GX.h"
#include <iostream>

using namespace std;

RecentlyViewed_GX::RecentlyViewed_GX()
    : head(nullptr), tail(nullptr), count(0) {}

RecentlyViewed_GX::~RecentlyViewed_GX() {
    clear_GX();
}

void RecentlyViewed_GX::remove_GX(Contact_GX* contact) {
    ViewNode* current = head;

    while (current != nullptr) {
        if (current->contact == contact) {
            if (current->prev)
                current->prev->next = current->next;
            else
                head = current->next;

            if (current->next)
                current->next->prev = current->prev;
            else
                tail = current->prev;

            delete current;
            --count;
            return;
        }

        current = current->next;
    }
}

void RecentlyViewed_GX::add_GX(Contact_GX* contact) {
    if (contact == nullptr)
        return;

    remove_GX(contact);

    ViewNode* node = new ViewNode(contact);

    node->next = head;

    if (head != nullptr)
        head->prev = node;
    else
        tail = node;

    head = node;
    ++count;

    if (count > MAX_SIZE) {
        ViewNode* old = tail;

        tail = tail->prev;
        tail->next = nullptr;

        delete old;
        --count;
    }
}

void RecentlyViewed_GX::display_GX() const {
    if (head == nullptr) {
        cout << "No recently viewed contacts.\n";
        return;
    }

    cout << "\nRecently Viewed Contacts:\n";
    cout << "----------------------------------------\n";

    ViewNode* current = head;

    while (current != nullptr) {
        cout << "Name : " << current->contact->name << '\n'
             << "Phone: " << current->contact->phone << '\n'
             << "Email: " << current->contact->email << '\n'
             << "----------------------------------------\n";

        current = current->next;
    }
}

void RecentlyViewed_GX::clear_GX() {
    ViewNode* current = head;

    while (current != nullptr) {
        ViewNode* next = current->next;
        delete current;
        current = next;
    }

    head = nullptr;
    tail = nullptr;
    count = 0;
}