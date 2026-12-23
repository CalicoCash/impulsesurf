#include <string>
using namespace std;

#include "password.h"
#include "arch_feature.h"

Password::Password(string s, string id) : ArchFeature(id) {
    this->dv = stoi(s);
}

string Password::getName() {
    if (operational) {
        return id + " (DV"+to_string(dv)+")";
    } else {
        return id + " (cracked)";
    }   
}

string Password::getDescription() {
    return "A password blocking the way. Requires a DV"+to_string(dv) + " Backdoor check to remove.";
}

void Password::modifyEvent(shared_ptr<Event>& eventPending) {
    //only works if this password hasn't been cracked yet
    if (operational) {
        //block enemy team moving deeper
        if (shared_ptr<MoveDownEvent> movingDown = dynamic_pointer_cast<MoveDownEvent>(eventPending)) { //if someone is moving down:
            if (movingDown->instigator->getTeam() != team) { //if the entity moving down isn't on our team:
                string infoText = "move down blocked by password!\n"; //TODO better text
                //replace move event with an event that says "i blocked your movement"
                eventPending = make_shared<BlockMoveEvent>(shared_from_this(), infoText, nullptr, movingDown->instigator); 
            }
        }
    }
}

shared_ptr<Event> Password::respondToEvent(shared_ptr<Event> eventHappening) {
    if (shared_ptr<BackdoorEvent> incBackdoor = dynamic_pointer_cast<BackdoorEvent>(eventHappening)) { //if someone is backdooring:
        if (incBackdoor->instigator->getTeam() != team) { //if the backdoorer is on the enemy team:
            string infoText;
            //test the backdoor check vs personal DV
            if (incBackdoor->checkValue > dv) { //if they beat the DV:
                infoText = "password CRACKED!!\n"; //TODO better text
                operational = false; //disable password
            } else {
                infoText = "stupid idiot can't break me\n"; //TODO better text
            }
            return make_shared<InfoEvent>(shared_from_this(), infoText);
        }
    }
    //otherwise, defer to superclass
    return ArchFeature::respondToEvent(eventHappening);
}