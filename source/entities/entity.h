#ifndef IMPULSESURF_ENTITY_H
#define IMPULSESURF_ENTITY_H

#include <string> //for general string stuff
#include <memory> //for shared_ptr
using namespace std;

#include "../event.h"
#include "../map.h"

//abstract class for all entities
//everything else that exists on the board inherits from here

enum class EntityType {
    Program,
    Netrunner, //ex. netrunners
    Other,
};

class Entity : public enable_shared_from_this<Entity> {
    protected:
        string id; 
        EntityType eType;
        int team = 0;
        shared_ptr<Entity> following = nullptr;
    public:
        //standard constructor 
        Entity(string id_val, EntityType eType_val)
            : id(id_val), eType(eType_val) {}

        //basic getters:
        string getID() {return id;}
        EntityType getEntityType() {return eType;}
        int getTeam() {return team;}
        shared_ptr<Entity> getFollowing() {return following;}

        //functions that can be overloaded:
        virtual string getName() {return id;}
        virtual string getDescription() = 0;
        virtual Event onTurn(Map cyberspace) {return NothingEvent();}
        
};

int d10();

#endif