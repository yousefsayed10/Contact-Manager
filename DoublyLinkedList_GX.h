#pragma once

#include "Contact_GX.h"

class DoublyLinkedList_GX {
private:
    Contact_GX* head;
    Contact_GX* tail;
    int count;

public:
    DoublyLinkedList_GX();
    ~DoublyLinkedList_GX();

    DoublyLinkedList_GX(const DoublyLinkedList_GX&) = delete;
    DoublyLinkedList_GX& operator=(const DoublyLinkedList_GX&) = delete;

    void insertSorted_GX(Contact_GX* contact);
    bool remove_GX(Contact_GX* contact);
    void displayAll_GX() const;
    int getCount_GX() const;
    bool isEmpty_GX() const;

    void clear_GX();
};
