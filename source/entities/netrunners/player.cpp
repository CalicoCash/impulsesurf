#include <string>
using namespace std;

#include "player.h"
#include "netrunner.h"

Player::Player(string name, int interface, int health,  vector<shared_ptr<Widget>> deck) 
    : Netrunner(name, 1, interface, health, deck) {}

string Player::getDescription() {
    return "it's you!\n"; //TODO better text
}

//TODO ambushes for netrunners 
//TODO make cyberdecks work
//TODO actions for netrunners
