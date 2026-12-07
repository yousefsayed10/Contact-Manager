#include "Trie_GX.h"
#include <cctype>
#include <algorithm>

using namespace std;

Trie_GX::Trie_GX() {
    root = new TrieNode();
}

Trie_GX::~Trie_GX() {
    delete root;
    root = nullptr;
    clear_GX();
}

string Trie_GX::normalize_GX(const string& name) const {
    string result = name;

    for (char& ch : result) {
        ch = static_cast<char>(
            tolower(static_cast<unsigned char>(ch))
        );
    }

    return result;
}

void Trie_GX::insert_GX(Contact_GX* contact) {
    if (contact == nullptr)
        return;

    string name = normalize_GX(contact->name);

    TrieNode* current = root;

    for (char ch : name) {
        if (current->children.find(ch) ==
            current->children.end()) {

            current->children[ch] = new TrieNode();
        }

        current = current->children[ch];
    }

    current->contacts.push_back(contact);
}

void Trie_GX::collect_GX(
    TrieNode* node,
    vector<Contact_GX*>& results
) const {
    if (node == nullptr)
        return;

    for (Contact_GX* contact : node->contacts)
        results.push_back(contact);

    for (auto& child : node->children)
        collect_GX(child.second, results);
}

vector<Contact_GX*> Trie_GX::searchPrefix_GX(
    const string& prefix
) const {
    vector<Contact_GX*> results;

    if (prefix.empty())
        return results;

    string key = normalize_GX(prefix);

    TrieNode* current = root;

    for (char ch : key) {
        auto it = current->children.find(ch);

        if (it == current->children.end())
            return results;

        current = it->second;
    }

    collect_GX(current, results);

    return results;
}

bool Trie_GX::removeHelper_GX(
    TrieNode* node,
    const string& name,
    size_t index,
    Contact_GX* contact
) {
    if (index == name.size()) {
        auto it = find(
            node->contacts.begin(),
            node->contacts.end(),
            contact
        );

        if (it != node->contacts.end())
            node->contacts.erase(it);

    } else {
        char ch = name[index];

        auto it = node->children.find(ch);

        if (it == node->children.end())
            return false;

        bool shouldDelete = removeHelper_GX(
            it->second, name, index + 1, contact
        );

        if (shouldDelete) {
            delete it->second;
            node->children.erase(it);
        }
    }

    return node->contacts.empty() &&
           node->children.empty();
}

void Trie_GX::remove_GX(
    const string& name,
    Contact_GX* contact
) {
    if (contact == nullptr)
        return;

    string key = normalize_GX(name);

    removeHelper_GX(root, key, 0, contact);
}

void Trie_GX::clear_GX() {
    delete root;
    root = new TrieNode();
}