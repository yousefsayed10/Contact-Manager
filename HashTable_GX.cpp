
#include "HashTable_GX.h"

bool HashTable_GX::insert_GX(Contact_GX* contact) {
    if (contact == nullptr) {
        return false;
    }

    // Prevent duplicate phone numbers
    if (table.find(contact->phone) != table.end()) {
        return false;
    }

    table[contact->phone] = contact;
    return true;
}


Contact_GX* HashTable_GX::search_GX(const std::string& phone) {
    auto it = table.find(phone);

    if (it != table.end()) {
        return it->second;
    }

    return nullptr;
}


bool HashTable_GX::remove_GX(const std::string& phone) {
    auto it = table.find(phone);

    if (it == table.end()) {
        return false;
    }

    table.erase(it);
    return true;
}


bool HashTable_GX::updatePhone_GX(
    const std::string& oldPhone,
    const std::string& newPhone,
    Contact_GX* contact) {

    if (contact == nullptr) {
        return false;
    }

    // Check if the old phone exists
    auto oldIt = table.find(oldPhone);

    if (oldIt == table.end() || oldIt->second != contact) {
        return false;
    }

    // Check if the new phone already belongs to another contact
    if (oldPhone != newPhone && table.find(newPhone) != table.end()) {
        return false;
    }

    table.erase(oldIt);

    contact->phone = newPhone;
    table[newPhone] = contact;

    return true;
}


int HashTable_GX::getCount_GX() const {
    return static_cast<int>(table.size());
}


void HashTable_GX::clear_GX() {
    table.clear();
}
