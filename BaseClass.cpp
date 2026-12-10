#include "BaseClass.h"

int BaseClass::totalCount = 0;

BaseClass::BaseClass() : id(0), name("N/A"), status("Active") {
    totalCount++;
}

BaseClass::BaseClass(int id, const string& name, const string& status) : id(id), name(name), status(status) {
    if (id <= 0 || name.empty()) throw invalid_argument("Valid positive ID and non-empty name required.");
    totalCount++;
}

BaseClass::BaseClass(const BaseClass& o) : id(o.id), name(o.name), status(o.status) {
    totalCount++;
}

BaseClass::~BaseClass() {}

void BaseClass::setName(const string& n) {
    if (n.empty()) throw invalid_argument("Name cannot be blank.");
    this->name = n;
}

void BaseClass::setStatus(const string& s) {
    if (s.empty()) throw invalid_argument("Status cannot be blank.");
    this->status = s;
}
