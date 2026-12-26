#include <string>
#include <memory>
using namespace std;

#include "netrunner.h"
#include "../entity.h"
#include "../../dice.h"

Netrunner::Netrunner(string id, int team, int interface_val, int health_val, vector<shared_ptr<Widget>> deck_val) 
    : Entity(id, 
        EntityType::Netrunner, 
        team, 
        nullptr, 
        true, 
        1, //appear at top of a floor
        true //start in initiative
    ), 
    interface(interface_val), health(health_val), deck(deck_val) {}

shared_ptr<Event> Netrunner::respondToEvent(shared_ptr<Event> eventHappening) {
    //defending against incoming attack:
    if (shared_ptr<AttackEvent> incAttack = dynamic_pointer_cast<AttackEvent>(eventHappening)) { //if someone is attacking:
        if (incAttack->target == shared_from_this()) { //if they're attacking US:
            int checkResult = d10() + interface; //roll a d10. added to based on type of faceoff
            string infoText = ""; //changes based on type of faceoff
            //determine type of faceoff
            if (incAttack->foType == FaceoffType::Ambush) { //someone is ambushing us
                infoText = "defending against ambush! got a " + to_string(checkResult) + "\n"; //TODO better text
            } else if (incAttack->foType == FaceoffType::Turn) { //someone's attacking us normally on their turn
                infoText = "defending against attack! got a " + to_string(checkResult) + "\n"; //TODO better text
            } else if (incAttack->foType == FaceoffType::Slide) { //a netrunner is trying to slide away
                infoText = "...trying to keep track of netrunner? got a " + to_string(checkResult) + "\n"; //TODO better text
            }
            //return an event for defending 
            return make_shared<DefendEvent>(shared_from_this(), infoText, nullptr, checkResult, incAttack); 
        } 
    }
    
    //resolving finished faceoff:
    if (shared_ptr<DefendEvent> oppDefense = dynamic_pointer_cast<DefendEvent>(eventHappening)) { //if someone is defending:
        if (oppDefense->triggerEvent->instigator == shared_from_this()) { //if they're defending from US:
            if (oppDefense->foType == FaceoffType::Slide) { //if they're defending against our slide:
                if (oppDefense->checkValue >= oppDefense->triggerEvent->checkValue) { //if their perception was equal or better than our slide:
                    //slide failed. tragic.
                    return make_shared<InfoEvent>(shared_from_this(), "they're still on me!\n"); //TODO better text
                } else { //if our slide was better than their perception:
                    oppDefense->instigator->unfollow(); //make them stop following us
                    return make_shared<InfoEvent>(shared_from_this(), "slide successful.\n"); //TODO better text
                }
            } else { //if they're defending against our attack:
                if (oppDefense->checkValue >= oppDefense->triggerEvent->checkValue) { //if their defense was equal or better than our attack:
                    //attack missed. tragic.
                    return make_shared<InfoEvent>(shared_from_this(), "i missed...\n"); //TODO better text
                } else { //if our attack was better than their defense:
                    //they suffer the effect of the program we're using to attack
                    return attackingWith->attackResult(oppDefense->instigator, dynamic_pointer_cast<Netrunner>(shared_from_this())); 
                }
            }
        }
    }

    //if none of those happened: defer to superclass implementation
    return Entity::respondToEvent(eventHappening);
}
