#include <algorithm>
#include <iostream> //for cout
#include <memory> //for shared ptr
#include <deque> //for queues
#include <vector>
using namespace std;

#include "terminal_control.h"
#include "terminals.h"
#include "../map.h"
#include "../cyberdeck.h"
#include "../json_parse/json_parse.h"
#include "../entities/entity.h"
#include "../entities/netrunners/player.h"
#include "../event.h"

int control_main() {
    cout << "this is the control board!\n";

    //newTerminal("-map");

    //parse json files into objects:
    Map arch;
    Cyberdeck deckParsed;
    try {
        //parse map
        arch = parseJsonFileToMap("test");
        //parse cyberdeck
        deckParsed = parseJsonFileToCyberdeck("zachary");
    } catch (const JsonReadException& e) { //if the parse failed:
        cerr << e.what(); //print error
        string inp; //wait for line so user can see error
        getline(cin, inp);
        return -1; //exit with a json error
    }    

    //add player to top of map
    shared_ptr<Entity> playerEntity = make_shared<Player>(deckParsed.deckName, deckParsed.interface, 40, deckParsed.widgets);
    arch.addEntityToFloor(playerEntity, arch.firstFloor);
    
    //start playing the game!!
    //string result = runInitiativeLoop(arch);

    arch.viewPath = "a";
    //cout << arch.floors_string();
    cout << arch.getFloor(1, "a")->entities[0]->getName();
    /*
    shared_ptr<Entity> hellhoundzero = arch.getEntityFromID("Hellhound");
    deque<shared_ptr<Entity>> dummyInitiative;
    //eventHandler(hellhoundzero->onTurn(arch), arch, dummyInitiative);
    //try to move down:
    eventHandler(make_shared<MoveDownEvent>(playerEntity, "moving down\n", nullptr, 0), arch, dummyInitiative);
    //fail cracking password:
    eventHandler(make_shared<BackdoorEvent>(playerEntity, "backdooring w/ 8\n", nullptr, 8), arch, dummyInitiative);
    //succeed cracking password:
    eventHandler(make_shared<BackdoorEvent>(playerEntity, "backdooring w/ 9\n", nullptr, 9), arch, dummyInitiative);
    //move down:
    eventHandler(make_shared<MoveDownEvent>(playerEntity, "moving down\n", nullptr, 0), arch, dummyInitiative);
    eventHandler(make_shared<MoveUpEvent>(playerEntity, "moving up\n", nullptr), arch, dummyInitiative);
    eventHandler(make_shared<MoveDownEvent>(playerEntity, "moving down\n", nullptr, 0), arch, dummyInitiative);
    */
    //cave johnson, we're done here.
    string inp;
    getline(cin, inp);
    return 0;
    
}

//fills the initiative queue (passed by reference) by traversing all the floors
// in the map and adding the entities marked with startsInInitiative as true. 
//recursive depth-first search, but it will almost always get the player (assumed at floor 1) first.
//that is, unless a startsInInitiative entity was added to the first floor by the map parseing. 
//then, that thing will go first and give the player a good spook upon entering the ARCH.
void fillInitiativeQueue(deque<shared_ptr<Entity>>& initiativeQueue, shared_ptr<Floor> curFloor) {
    //fill queue based on this floor
    for (shared_ptr<Entity> thisEntity : curFloor->entities) { //look through all entities in this floor
        if (thisEntity->getStartsInInitiative() == true) { //if this one should start in the initiative queue:
            initiativeQueue.push_back(thisEntity); //add this entity to the end of the initiative queue
        }
    }
    //fill queue based on all floors below
    for (shared_ptr<Floor> nextFloor : curFloor->subfloors) { //loop through all floors directly below this one
        fillInitiativeQueue(initiativeQueue, nextFloor); //recursively call on all of them
    }
}

string runInitiativeLoop(Map& arch) {
    //create beginning initiative queue
    deque<shared_ptr<Entity>> initiaiveQueue;
    fillInitiativeQueue(initiaiveQueue, arch.firstFloor);

    //run through initiative loop infinitely until stopped
    while (1) {
        //one cycle of the initiative loop:
        for (size_t i = 0; i < initiaiveQueue.size(); i++) { //uses indexes b/c things can be inserted & deleted sometimes, and iterators can't handle it
            //TODO call onTurn or whatever
        }

    }

    return "not done yet!!!\n";
}

void eventHandler(shared_ptr<Event> e, Map& arch, deque<shared_ptr<Entity>>& initiaiveQueue) {
    //check whether or not the event is anything
    if (shared_ptr<NothingEvent> eventIsNothing = dynamic_pointer_cast<NothingEvent>(e)) { //if this event is a nothingEvent:
        return; //no need to do anything, just end the function here
    }
    //if that didn't end the function, something's actually happening!

    //get the floor of the entity who's acting
    shared_ptr<Floor> floorOfInstigator = arch.findFloorFromEntity(e->instigator);

    //allow all other entities on this floor to make necessary modifications to the event
    for (shared_ptr<Entity> thisEntity : floorOfInstigator->entities) { //for every entity on the floor...
        thisEntity->modifyEvent(e); //mutate the event, if applicable
    }
    
    //resolve this event, if it requires external/manual intervention that entities can't do themselves
    if (shared_ptr<MoveEvent> eventIsMove = dynamic_pointer_cast<MoveEvent>(e)) { //if the entity is moving:
        try {
            shared_ptr<Floor> newFloor = findFloorToMoveTo(floorOfInstigator, eventIsMove, arch); //the floor which we're moving to
            //if this fails, we enter the catch statement below
            
            //actually move the entity
            vector<shared_ptr<Entity>> eVec = floorOfInstigator->entities;
            eVec.erase(remove(eVec.begin(), eVec.end(), e->instigator), eVec.end()); //remove from previous floor
            newFloor->entities.push_back(e->instigator); //add to new floor
            arch.updateEntityFloorLUT(e->instigator->getID(), newFloor); //update lookup table in the map

            //see if any of the denizens of the new floor have a response:
            for (shared_ptr<Entity> entityHere : newFloor->entities) { //loop through entities in new floor:
                shared_ptr<Event> response = entityHere->respondToEntityMovingHere(e->instigator, arch); //get response to new entity
                shared_ptr<NothingEvent> eventIsNothing = dynamic_pointer_cast<NothingEvent>(response); //check if the response is nothing
                if (!eventIsNothing) { //if the response wasn't nothing:
                    //the logic here is a bit fucked up and hacky, bear with me for this mess
                    //hijack the "next action" system to make the ambush happen after everything else
                    //assume the response event has no nextAction, overwrite it with the nextAction of this original event
                    response->nextAction = e->nextAction; 
                    //make this event's next action to evaluate the response first. then, after response is evaluated, its nextAction will be executed as well.
                    e->nextAction = [response](Map& arch) {return response;}; //lambda function to always execute response
                }
            }
        } catch (const FloorNotFoundException& err) { //if the floor we're moving to couldn't be found:
            //replace the event with a BlockMoveEvent, because that can't happen
            *e = BlockMoveEvent(e->instigator, "", e->nextAction, e->instigator);
        }
    } //TODO the rest

    //print the info text of this event
    cout << e->infoText; //TODO make it cool and slow for each line it prints

    //allow other entities to react to this event with their own event(s)
    for (shared_ptr<Entity> thisEntity : floorOfInstigator->entities) { //for every entity on the floor...
        eventHandler(thisEntity->respondToEvent(e), arch, initiaiveQueue); //react to this event with their own
    }

    //execute & handle any followup function to this event, if it exists
    if (e->nextAction != nullptr) { //if there is a followup function:
        eventHandler(e->nextAction(arch), arch, initiaiveQueue);
    }

    //finally done!
    return;
}

//finds the floor you're moving to, given a moveEvent and a floor (and the map too)
//throws a FloorNotFoundException if the input parameters are malformed
shared_ptr<Floor> findFloorToMoveTo(shared_ptr<Floor> curFloor, shared_ptr<MoveEvent> e, Map& arch) {
    if (shared_ptr<MoveUpEvent> eventIsMoveUp = dynamic_pointer_cast<MoveUpEvent>(e)) { //move up event:
        if (curFloor->getLevel() == 0) { //if there aren't any floors above this one:
            throw FloorNotFoundException("Error: Cannot move upwards when in the top floor.\n");
        }
        //get floor one above this one:
        return arch.getFloor(curFloor->getLevel() - 1, curFloor->getSuffix());
    } else if (shared_ptr<MoveDownEvent> eventIsMoveDown = dynamic_pointer_cast<MoveDownEvent>(e)) { //move down event
        if (eventIsMoveDown->direction >= curFloor->subfloors.size()) { //if the subfloor specified doesn't exist:
            char direction = eventIsMoveDown->direction + 'a'; //turn 0 into a, 1 into b, etc
            throw FloorNotFoundException("Error: Subfloor " + to_string(direction) + " not found below floor " + curFloor->getName()+".\n");
        }
        //get floor down from this one, according to index in moveDownEvent
        return curFloor->subfloors[eventIsMoveDown->direction];
    } else { //neither a moveUp or moveDown event:
        //throw an error, because this shouldn't happen
        throw FloorNotFoundException("Error: Provided MoveEvent was neither a MoveUpEvent nor a MoveDownEvent.\n");
    }
}