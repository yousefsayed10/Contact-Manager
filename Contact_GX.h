#pragma once

#include <string>

class Contact_GX {
public:
    std::string name;
    std::string phone;
    std::string email;
    Contact_GX* prev;
    Contact_GX* next;

    Contact_GX(const std::string& contactName,
               const std::string& contactPhone,
               const std::string& contactEmail);
};
