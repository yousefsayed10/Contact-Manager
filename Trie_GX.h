#pragma once

#include "Contact_GX.h"
#include <string>
#include <vector>
#include <unordered_map>

class Trie_GX {
private:
    struct TrieNode {
        std::unordered_map<char, TrieNode*> children;
        std::vector<Contact_GX*> contacts;

        ~TrieNode() {
            for (auto& child : children)
                delete child.second;
        }
    };

    TrieNode* root;

    std::string normalize_GX(const std::string& name) const;

    void collect_GX(
        TrieNode* node,
        std::vector<Contact_GX*>& results
    ) const;

    bool removeHelper_GX(
        TrieNode* node,
        const std::string& name,
        size_t index,
        Contact_GX* contact
    );

public:
    Trie_GX();
    ~Trie_GX();

    void insert_GX(Contact_GX* contact);

    void remove_GX(
        const std::string& name,
        Contact_GX* contact
    );

    std::vector<Contact_GX*> searchPrefix_GX(
        const std::string& prefix
    ) const;

    void clear_GX();
};