#pragma once

#pragma once

#include <string>
#include <unordered_map>
#include "Contact_GX.h"

class HashTable_GX {
private:
    std::unordered_map<std::string, Contact_GX*> table;

public:
    bool insert_GX(Contact_GX* contact);
    Contact_GX* search_GX(const std::string& phone);
    bool remove_GX(const std::string& phone);
    bool updatePhone_GX(const std::string& oldPhone,
        const std::string& newPhone,
        Contact_GX* contact);
    int getCount_GX() const;
    void clear_GX();
};
