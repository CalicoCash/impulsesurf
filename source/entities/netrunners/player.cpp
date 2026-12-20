#include <string>
using namespace std;

#include "player.h"
#include "netrunner.h"

Player::Player(string name, int interface, int health) 
    : Netrunner(name, 1, interface, health) {}

string Player::getDescription() {
    return "it's you!\n"; //TODO better text
}