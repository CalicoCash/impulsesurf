#include <string>
using namespace std;

#include "black_ice.h"
#include "../entity.h"

BlackICE::BlackICE(string id, int per_val, int spd_val, int atk_val, int def_val, int rez_val) 
    : Entity(id), per(per_val), spd(spd_val), atk(atk_val), def(def_val), rez(rez_val) {}

Event BlackICE::onTurn(Map cyberspace) {
    if (followingID.empty()) { //if the black ice isn't hot on something's tail
        return NothingEvent(id); //lie in wait
    } else { //if the black ice has a target:
        int attackRoll = atk + d10(); //roll to attack!
        string infoText = "black ice!! attacks!!\n";
        return AttackEvent(id, infoText, attackRoll, FaceoffType::Turn, followingID); //attack that fool
        //TODO: make work for anti-program black ice
    }
}