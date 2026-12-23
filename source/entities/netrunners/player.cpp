#include <string>
using namespace std;

#include "player.h"
#include "netrunner.h"

Player::Player(string name, int interface, int health) 
    : Netrunner(name, 1, interface, health) {}

string Player::getDescription() {
    return "it's you!\n"; //TODO better text
}

//TODO ambushes for netrunners
//TODO reactions for netrunners
//TODO actions for netrunners
//TODO make cyberdecks work