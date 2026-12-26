#include <string>
using namespace std;

#include "sword.h"
#include "../../../event.h"
#include "../../../entities/netrunners/netrunner.h" 
#include "../../../entities/programs/black_ice/black_ice.h"
#include "../../../dice.h"


Sword::Sword() : 
    Attacker(1) {}

string Sword::getName() { 
    return "Sword";
}

string Sword::getDescription() {
    return "slashy slashy";
}

shared_ptr<Event> Sword::attackResult(shared_ptr<Entity> target, shared_ptr<Netrunner> user) {
    int damage;
    string infoText;
    //deal more damage if target is black ICE:
    if (shared_ptr<BlackICE> targetIsBlackICE = dynamic_pointer_cast<BlackICE>(target)) {
        infoText = "Sword deals 3d6 damage to c r e t i n\n"; //TODO better text
        damage = nd6(3);
    } else {
        infoText = "Sword deals 3d6 damage to goober\n"; //TODO better text
        damage = nd6(2);
    }
    //return damage event
    return make_shared<DamageEvent>(user, infoText, nullptr, target, damage, false); 
}