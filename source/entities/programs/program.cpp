#include <string>
#include <memory>
using namespace std;

#include "program.h"
#include "../entity.h"

shared_ptr<Event> Program::respondToEvent(shared_ptr<Event> eventHappening) {
    //taking damage:
   if (shared_ptr<DamageEvent> someoneDamaged = dynamic_pointer_cast<DamageEvent>(eventHappening)) { //if someone is getting damaged:
        if (someoneDamaged->target == shared_from_this()) { //if WE are getting damaged:
            string infoText = "rez dropped from " + to_string(rez) + " to " + to_string(rez - someoneDamaged->damage) + "!"; //TODO better text
            rez -= someoneDamaged->damage; //update rez after being damaged
            if (rez > 0) { //if still alive:
                return make_shared<InfoEvent>(shared_from_this(), infoText, nullptr);
            } else { //if rez dropped to 0 or lower:
                if (someoneDamaged->destroyOnDerezz == false) { 
                    //derezz normally
                    infoText += "program derezzes!"; //TODO better text
                    return make_shared<DerezzedEvent>(shared_from_this(), infoText, nullptr);
                } else {
                    //get destroyed
                    infoText += "program destroyed!"; //TODO better text
                    return make_shared<DestroyedEvent>(shared_from_this(), infoText, nullptr);
                }
            }
        }
    }

    //if none of that happened, pass execution to superclass
    return Entity::respondToEvent(eventHappening);
}