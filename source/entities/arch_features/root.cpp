#include <string>
using namespace std;

#include "root.h"

Root::Root(string s, string id) : Entity(id) {}
/*
string Root::getName() {
    return "Root";
}*/

string Root::getDescription() {
    return "The root node of this net architecture. Netrunners can leave viruses here.";
}