#include <string>
using namespace std;

#include "attacker.h"
#include "../../../event.h"
#include "../../../entities/netrunners/netrunner.h"
#include "../../../dice.h"

shared_ptr<Event> Attacker::attack(shared_ptr<Entity> target, shared_ptr<Netrunner> user, FaceoffType fotype) {
    int attackRoll = user->getInterface() + atk + d10(); //roll to attack!
    string infoText = getName() + " attacks!!\n"; //TODO better text 
    return make_shared<AttackEvent>(user, infoText, nullptr, attackRoll, fotype, target); //attack that fool
}

shared_ptr<Event> Attacker::activateWidget() {
    return make_shared<NothingEvent>(); //TODO this
}