#ifndef IMPULSESURF_ENTITY_H
#define IMPULSESURF_ENTITY_H

#include <string> //for general string stuff
using namespace std;

#include "../event.h"
#include "../map.h"

//abstract class for all entities
//everything else that exists on the board inherits from here

class Entity {
    protected:
        string id; 
        string followingID = "";
    public:
        //constructor when not following something by default
        Entity(string id_val)
            : id(id_val) {}

        //constructor for when this entity is following something immediately when created
        Entity(string id_val, string followingID_val)
            : id(id_val), followingID(followingID_val) {}

        virtual string getName() {return id;}
        virtual string getDescription() = 0;
        virtual Event onRoundEnd(Map cyberspace) {
            return NothingEvent(id);
        }
};

int d10();

#endif