#include <string>
#include <cstdlib> //for rand()
#include <memory> //for shared_ptr
#include <unordered_map> //for figuring out which entity is which
#include <functional> //for pointing to functions
using namespace std;

#include "entity.h"
//all entities (the IWYU pragma is to get clangd to stop yelling at me):
#include "programs/all_programs.h" // IWYU pragma: keep
#include "arch_features/all_arch_features.h" // IWYU pragma: keep
#include "netrunners/all_netrunners.h" // IWYU pragma: keep

//returns a random value from 1 to 10
int d10() {
    return (rand() % 10)+1;
}

//return the sum result of a number of 6-sided dice rolls
int nd6(int num) {
    int total = 0; 
    //loop "num" times, rolling a d6 each time
    for (int i = 0; i < num; i++) {
        total += (rand() % 6)+1; //add a number from 1-6 to the total
    }
    return total;
}

//basic follow logic
shared_ptr<Event> Entity::respondToEvent(shared_ptr<Event> eventHappening) {
    //if the entity we're following is moving, move in the same direction. 
    if ((eventHappening->instigator == following) && (eventHappening->instigator != nullptr)) { //if the event is being done by the entity we're following:
        if (shared_ptr<MoveEvent> eventIsMove = dynamic_pointer_cast<MoveEvent>(eventHappening)) { //if the entity we're following is moving:
            shared_ptr<MoveEvent> followingMove = make_shared<MoveEvent>(*eventIsMove); //duplicate the movement event
            followingMove->instigator = shared_from_this(); //alter the instigator, making this entity the one that's moving
            followingMove->infoText = "following!!\n"; //TODO better text
            return followingMove; //return the event of this entity moving in the same direction
        }
    }
    //if we were following an entity and our movement was blocked, we're no longer following that entity
    if (shared_ptr<BlockMoveEvent> movementBlocked = dynamic_pointer_cast<BlockMoveEvent>(eventHappening)) { //if someone's movement was blocked:
        if (movementBlocked->target == shared_from_this()) { //if OUR movement was blocked:
            if (following != nullptr) { //if we were following someone:
                following = nullptr; //can't follow them anymore, we were blocked
                //let the player know that this entity can't follow anymore
                return make_shared<InfoEvent>(shared_from_this(), "lost the trail...\n"); //TODO better text
            }
        }
    }
    //if none of those happened, we do nothing
    return make_shared<NothingEvent>();
}



//lookup table mapping strings to constructor functions for entities
//since constructor funtions are weird, each of them is wrapped in a lambda function
const unordered_map<string, function<shared_ptr<Entity>(string, string)>> entityLUT = {
    {"Hellhound",   [](string s, string id){return make_shared<Hellhound>(s,id);}}, 
    {"Root",        [](string s, string id){return make_shared<Root>(s,id);}}, 
    {"Password",    [](string s, string id){return make_shared<Password>(s,id);}}, 
    {"File",        [](string s, string id){return make_shared<File>(s,id);}}, 
};

//table for all entities that stores the number of instances that exist of each entity
//static, so maintains its values over multiple function calls
//constructed based on the entityLUT's keys, all values start at 0
static unordered_map<string, int> entityNumInstances = []() { //constructed via lambda function at startup
    unordered_map<string, int> map; //make the object
    map.reserve(entityLUT.size()); //reserve enough space for all entries
    for (const auto& [key, value] : entityLUT) { //for every entry in entityLUT:
        map.emplace(key, 0); //mirror the key, make the value 0 (no instances exist yet)
    }
    return map; //pass the value back out
}(); //immediately call the above lambda function

//makes an entity from a string
shared_ptr<Entity> strToEntity(string name) {
    string s = ""; //parameters for the Entity constructor
    //if the name has a hyphen in it (ex. Password-8), remove everything after the hyphen
    // from "name" and put it into "s"
    size_t hyphenLoc = name.find('-');
    if (hyphenLoc != string::npos) {
        s = name.substr(hyphenLoc + 1); //everything after the hyphen
        name = name.substr(0, hyphenLoc); //everything before the hyphen
    }

    auto lutIt = entityLUT.find(name); //try to find this item
    //affirm that the item was actually found in the lookup table
    if (lutIt == entityLUT.end()) { //if the name wasn't found in the LUT...
        //throw an exception
        throw EntityParseException("Error: Entity \""+name+"\" unable to be parsed.\n");
    }
    //if the code makes it down here, the entity was found! hooray!
    
    //calculate the new entity's ID based on name and instance number
    auto instIt = entityNumInstances.find(name); //assume that name can be found in entityNumInstances because it was found in entityLUT already
    string id = name; //id begins as the name of the entity type
    if (instIt->second != 0) { //if it isn't the first entity of its type...
        id += "(" + to_string(instIt->second) + ")"; //add its instance number to its ID. ex. 2nd hellhound is "Hellhound(1)"
    }
    instIt->second += 1; //increment instance number for this entity type

    return (lutIt->second)(s, id); //call the constructor from entityLUT with parameters s and id. 
}