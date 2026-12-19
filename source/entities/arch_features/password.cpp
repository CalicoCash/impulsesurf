#include <string>
using namespace std;

#include "password.h"

Password::Password(string s, string id) : Entity(id, EntityType::Other) {
    this->dv = stoi(s);
}

string Password::getName() {
    return id + " (DV"+to_string(dv)+")";
}

string Password::getDescription() {
    return "A password blocking the way. Requires a DV"+to_string(dv) + " Backdoor check to remove.";
}