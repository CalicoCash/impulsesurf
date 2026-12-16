#include <string>
using namespace std;

#include "hellhound.h"

Hellhound::Hellhound(string s) : Entity() {}

string Hellhound::getName() {
    return "Hellhound";
}

string Hellhound::getDescription() {
    return "a spooky silly dog!\n";
}