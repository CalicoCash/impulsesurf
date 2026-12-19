#ifndef IMPULSESURF_EVENT_H
#define IMPULSESURF_EVENT_H

#include <string>
#include <functional> //for storing functions as variables
using namespace std;

#include "map.h"
#include "entities/entity.h"

struct Event {
    shared_ptr<Entity> instigator;
    string infoText;
    function<Event(Map)> nextAction; //can be nullptr
    Event(shared_ptr<Entity> instigator_val, string infoText_val, function<Event(Map)> nextAction_val)
        : instigator(instigator_val), infoText(infoText_val), nextAction(nextAction_val) {}
};

//moving:
struct MoveEvent : public Event {};
struct MoveUpEvent : public MoveEvent {};
struct MoveDownEvent : public MoveEvent {
    string direction; //a, b, c, etc.
};

//checks:
struct CheckEvent : public Event {
    int checkValue;
    CheckEvent(shared_ptr<Entity> instigator, string infoText, function<Event(Map)> nextAction, int checkValue_val)
        : Event(instigator, infoText, nextAction), checkValue(checkValue_val) {}
};

//a faceoff is whenever two entities roll against each other
//ex. black ice rolls to ambush, player rolls speed to avoid. 
// or player rolls to slide, black ice rolls to stay on their tail, etc
enum class FaceoffType {
    Ambush, //speed test
    Turn, //atk / def test
    Slide, //per test
};
struct FaceoffEvent : public CheckEvent {
    FaceoffType foType;
    FaceoffEvent(shared_ptr<Entity> instigator, string infoText, function<Event(Map)> nextAction, int checkValue, FaceoffType foType_val)
        : CheckEvent(instigator, infoText, nextAction, checkValue), foType(foType_val) {}
};
struct AttackEvent : public FaceoffEvent {
    shared_ptr<Entity> target;
    AttackEvent(shared_ptr<Entity> instigator, string infoText, function<Event(Map)> nextAction, int checkValue, FaceoffType foType, shared_ptr<Entity> target_val)
        : FaceoffEvent(instigator, infoText, nextAction, checkValue, foType), target(target_val) {}
};
struct DefendEvent : public FaceoffEvent {
    AttackEvent triggerEvent;
    DefendEvent(shared_ptr<Entity> instigator, string infoText, function<Event(Map)> nextAction, int checkValue, FaceoffType foType, AttackEvent triggerEvent_val)
        : FaceoffEvent(instigator, infoText, nextAction, checkValue, foType), triggerEvent(triggerEvent_val) {}
};
//other checks
struct BackdoorEvent : public CheckEvent {};
//TODO the rest of these

//event that damages an entity
struct DamageEvent : public Event {
    shared_ptr<Entity> target;
    int damage;
};

//spawn an entity:
struct EntitySpawnEvent : public Event {
    string entityName;
};
struct EntitySpawnFollowingEvent : public EntitySpawnEvent {
    string targetId;
};

//event that only serves to print some info:
struct InfoEvent : public Event {
    InfoEvent(shared_ptr<Entity> instigator, string infoText, function<Event(Map)> nextAction)
        : Event(instigator, infoText, nextAction) {}
};

//event for doing nothing:
struct NothingEvent : public Event {
    //constructor doesn't need any info
    NothingEvent()
        : Event(nullptr, "", nullptr) {}
};

#endif