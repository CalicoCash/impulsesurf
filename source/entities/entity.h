#ifndef IMPULSESURF_ENTITY_H
#define IMPULSESURF_ENTITY_H

#include <string> //for general string stuff
#include <memory> //for shared_ptr
using namespace std;

#include "../event.h"
#include "../map.h"

//abstract class for all entities
//everything that exists on the board inherits from here

//list of types of entities
enum class EntityType {
    Program, //can be targeted by anti-program stuff
    Netrunner, //can be targeted by anti-personnel stuff
    Other, //cannot be traditionally targeted (ex. passwords, status effects)
};

class Entity : public enable_shared_from_this<Entity> {
    protected:
        const string id; //unique identifier for this entity. no other entity should have the same id.
        const EntityType eType; //what type of entity this is
        const int team = 0; //the NET architecture is team 0. usually, netrunner is team 1. opposite teams try to stop each other. 
        shared_ptr<Entity> following = nullptr; //if this entity is following another entity, it'll store a pointer to them here
        bool visibleOnMap = true; //whether or not this entity is important enough to be displayed on the map
        int printOrderPriority = 0; //if positive: will print higher up than others on a floor. if negative: will print lower. 
        bool startsInInitiative = false; //if true: program will enter initiative order when the architecture loads. if false, won't. 
    public:
        //standard constructor 
        Entity(string id_val, EntityType eType_val)
            : id(id_val), eType(eType_val) {}
        
        //full constructor
        Entity(
            string id_val, 
            EntityType eType_val, 
            int team_val, 
            shared_ptr<Entity> following_val, 
            bool visibleOnMap_val, 
            int printOrderPriority_val, 
            bool startsInInitiative_val
        ) :
            id(id_val), 
            eType(eType_val), 
            team(team_val), 
            following(following_val), 
            visibleOnMap(visibleOnMap_val), 
            printOrderPriority(printOrderPriority_val), 
            startsInInitiative(startsInInitiative_val) {}

        //basic getters:
        string getID() {return id;}
        EntityType getEntityType() {return eType;}
        int getTeam() {return team;}
        shared_ptr<Entity> getFollowing() {return following;}
        bool getVisibleOnMap() {return visibleOnMap;}
        int getPrintOrderPriority() {return printOrderPriority;}
        bool getStartsInInitiative() {return startsInInitiative;}

        void follow(shared_ptr<Entity> e) {following = e;}
        void unfollow() {following = nullptr;}

        //functions that can be overloaded:
        virtual string getName() {return id;}
        virtual string getDescription() = 0;
        virtual shared_ptr<Event> onTurn(Map& cyberspace) {return make_shared<NothingEvent>();}
        virtual void modifyEvent(shared_ptr<Event>& eventPending) {return;} //change or override the event before it happens
        virtual shared_ptr<Event> respondToEvent(shared_ptr<Event> eventHappening); //react to the consequences of the event
        virtual shared_ptr<Event> respondToEntityMovingHere(shared_ptr<Entity> entityMovingHere, Map& cyberspace) {return make_shared<NothingEvent>();}
};

//casting strings to entities:
shared_ptr<Entity> strToEntity(string name);

class EntityParseException : public runtime_error {
    public:
        explicit EntityParseException(const string& message)
            : runtime_error(message) {}
};

#endif