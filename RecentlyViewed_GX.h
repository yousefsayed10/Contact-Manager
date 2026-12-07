#pragma once
#include "Contact_GX.h"

class RecentlyViewed_GX {
private:
    struct ViewNode {
        Contact_GX* contact;
        ViewNode* prev;
        ViewNode* next;

        ViewNode(Contact_GX* c)
            : contact(c), prev(nullptr), next(nullptr) {}
    };

    ViewNode* head;
    ViewNode* tail;
    int count;
    static const int MAX_SIZE = 5;

public:
    RecentlyViewed_GX();
    ~RecentlyViewed_GX();

    void add_GX(Contact_GX* contact);
    void remove_GX(Contact_GX* contact);
    void display_GX() const;
    void clear_GX();
};