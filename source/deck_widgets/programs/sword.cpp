#include <string>
using namespace std;

#include "sword.h"

Sword::Sword() : Widget() {}

string Sword::getName() {
    return "Worm";
}

string Sword::getDescription() {
    return "slashy slashy";
}