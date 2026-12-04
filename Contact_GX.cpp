#include "Contact_GX.h"

Contact_GX::Contact_GX(const std::string& contactName,
                       const std::string& contactPhone,
                       const std::string& contactEmail)
    : name(contactName),
      phone(contactPhone),
      email(contactEmail),
      prev(nullptr),
      next(nullptr) {
}
