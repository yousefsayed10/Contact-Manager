
#include "BST_GX.h"
#include <iostream>
Node_GX::Node_GX(Contact_GX* c)
{
    contacts.push_back(c);
    left = nullptr;
    right = nullptr;
}
BST_GX::BST_GX()
{
    root = nullptr;
}


BST_GX::~BST_GX()
{
    clear(root);
    root = nullptr;
}

void BST_GX::clear(Node_GX* r)
{
    if (r == nullptr)
        return;

    clear(r->left);
    clear(r->right);

    delete r;
}

Node_GX* BST_GX::insert_GX(Node_GX* r, Contact_GX* c)
{
    if (c == nullptr)
        return r;

    if (r == nullptr)
    {
        return new Node_GX(c);
    }

    if (c->name < r->contacts[0]->name)
    {
        r->left = insert_GX(r->left, c);
    }
    else if (c->name > r->contacts[0]->name)
    {
        r->right = insert_GX(r->right, c);
    }
    else
    {
        r->contacts.push_back(c);
    }

    return r;
}


void BST_GX::insert_GX(Contact_GX* c)
{
    if (c == nullptr)
        return;

    root = insert_GX(root, c);
}
Node_GX* BST_GX::search_GX(Node_GX* r, const std::string& name)
{
    if (r == nullptr)
        return nullptr;

    if (name < r->contacts[0]->name)
        return search_GX(r->left, name);

    if (name > r->contacts[0]->name)
        return search_GX(r->right, name);

    return r;
}
std::vector<Contact_GX*> BST_GX::search_GX(const std::string& name)
{
    Node_GX* temp = search_GX(root, name);

    if (temp == nullptr)
        return {};

    return temp->contacts;
}

void BST_GX::inorder_GX(Node_GX* r)
{
    if (r == nullptr)
        return;

    inorder_GX(r->left);

    for (Contact_GX* c : r->contacts)
    {
        std::cout << c->name << std::endl;
    }

    inorder_GX(r->right);
}


void BST_GX::display_GX()
{
    inorder_GX(root);
}

Node_GX* BST_GX::Findmax_GX(Node_GX* r)
{
    if (r == nullptr)
        return nullptr;

    if (r->right == nullptr)
        return r;

    return Findmax_GX(r->right);
}


Node_GX* BST_GX::deleteNode_GX(Node_GX* r, const std::string& name)
{
    if (r == nullptr)
        return nullptr;

    if (name < r->contacts[0]->name)
    {
        r->left = deleteNode_GX(r->left, name);
    }
    else if (name > r->contacts[0]->name)
    {
        r->right = deleteNode_GX(r->right, name);
    }
    else
    {
        if (r->left == nullptr && r->right == nullptr)
        {
            delete r;
            return nullptr;
        }
        else if (r->left != nullptr && r->right == nullptr)
        {
            Node_GX* temp = r->left;
            delete r;
            return temp;
        }
        else if (r->left == nullptr && r->right != nullptr)
        {
            Node_GX* temp = r->right;
            delete r;
            return temp;
        }
        else
        {
            Node_GX* temp = Findmax_GX(r->left);

            r->contacts = temp->contacts;

            r->left = deleteNode_GX(
                r->left,
                temp->contacts[0]->name
            );
        }
    }

    return r;
}


void BST_GX::deleteContact_GX(
    const std::string& name,
    const std::string& phone)
{
    Node_GX* temp = search_GX(root, name);

    if (temp == nullptr)
    {
        std::cout << "Contact not found" << std::endl;
        return;
    }
    for (std::size_t i = 0; i < temp->contacts.size(); i++)
    {
        if (temp->contacts[i]->phone == phone)
        {
            temp->contacts.erase(temp->contacts.begin() + i);

            
            if (temp->contacts.empty())
            {
                root = deleteNode_GX(root, name);
            }

            std::cout << "Contact deleted successfully" << std::endl;
            return;
        }
    }

    std::cout << "Contact not found" << std::endl;
}

