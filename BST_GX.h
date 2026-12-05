
#pragma once
#include "Contact_GX.h"
#include <string>
#include <vector>

using namespace std;

class Node_GX {
public:
    vector<Contact_GX*> contacts;
    Node_GX* left;
    Node_GX* right;

    Node_GX(Contact_GX* c);
};

class BST_GX {
private:
    Node_GX* root;

    void clear(Node_GX* r);

    Node_GX* insert_GX(Node_GX* r, Contact_GX* c);

    Node_GX* search_GX(Node_GX* r, string name);

    void inorder_GX(Node_GX* r);

    Node_GX* Findmax_GX(Node_GX* r);

    Node_GX* deleteNode_GX(Node_GX* r, string name);

public:
    BST_GX();
    ~BST_GX();

    void insert_GX(Contact_GX* c);

    vector<Contact_GX*> search_GX(string name);

    void display_GX();

    void deleteContact_GX(string name, string phone);
};

};
