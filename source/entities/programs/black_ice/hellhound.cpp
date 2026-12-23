#include <string>
using namespace std;

#include "hellhound.h"
#include "black_ice.h"

Hellhound::Hellhound(string s, string id) : BlackICE(id, BlackICEType::AntiPersonnel, 6, 6, 6, 2, 20) {}

string Hellhound::getDescription() {
    return "a spooky silly dog!\n"; //TODO better text
}

shared_ptr<Event> Hellhound::badStuff(shared_ptr<Entity> target) {
    return make_shared<InfoEvent>(shared_from_this(), "this is where you would take damage. TODO\n"); //TODO fix
}