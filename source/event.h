#ifndef IMPULSESURF_EVENT_H
#define IMPULSESURF_EVENT_H

#include <string>
#include <functional> //for storing functions as variables
using namespace std;

#include "map.h"
#include "entities/entity_fwd.h"

struct Event {
    shared_ptr<Entity> instigator;
    string infoText;
    function<shared_ptr<Event>(Map&)> nextAction; //can be nullptr
    Event(shared_ptr<Entity> instigator_val, string infoText_val, function<shared_ptr<Event>(Map&)> nextAction_val)
        : instigator(instigator_val), infoText(infoText_val), nextAction(nextAction_val) {}
    //virtual destructor (needed so we can cast pointers to subclasses...for some reason.)
    virtual ~Event() = default;
};

//moving:
struct MoveEvent : public Event {
    MoveEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction)
        : Event(instigator, infoText, nextAction) {}
};
struct MoveUpEvent : public MoveEvent {
    MoveUpEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction)
        : MoveEvent(instigator, infoText, nextAction) {}
};
struct MoveDownEvent : public MoveEvent {
    size_t direction; //0=a, 1=b, 2=c, etc.
    MoveDownEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, size_t direction_val)
        : MoveEvent(instigator, infoText, nextAction), direction(direction_val) {}
};
struct BlockMoveEvent : public Event {
    shared_ptr<Entity> target;
    BlockMoveEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, shared_ptr<Entity> target_val)
        : Event(instigator, infoText, nextAction), target(target_val) {}
};

//checks:
struct CheckEvent : public Event {
    int checkValue;
    CheckEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, int checkValue_val)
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
    FaceoffEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, int checkValue, FaceoffType foType_val)
        : CheckEvent(instigator, infoText, nextAction, checkValue), foType(foType_val) {}
};
struct AttackEvent : public FaceoffEvent {
    shared_ptr<Entity> target;
    AttackEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, int checkValue, FaceoffType foType, shared_ptr<Entity> target_val)
        : FaceoffEvent(instigator, infoText, nextAction, checkValue, foType), target(target_val) {}
};
struct DefendEvent : public FaceoffEvent {
    shared_ptr<AttackEvent> triggerEvent;
    DefendEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, int checkValue, shared_ptr<AttackEvent> triggerEvent_val)
        : FaceoffEvent(instigator, infoText, nextAction, checkValue, triggerEvent_val->foType), triggerEvent(triggerEvent_val) {}
};
//other checks
struct BackdoorEvent : public CheckEvent {
    BackdoorEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, int checkValue)
        : CheckEvent(instigator, infoText, nextAction, checkValue) {}
};
//TODO the rest of these, like pathfinder or eye-dee

//event that damages an entity
struct DamageEvent : public Event {
    shared_ptr<Entity> target;
    int damage;
    bool destroyOnDerezz;
    DamageEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction, shared_ptr<Entity> target_val, int damage_val, bool destroyOnDerezz_val)
        : Event(instigator, infoText, nextAction), target(target_val), damage(damage_val), destroyOnDerezz(destroyOnDerezz_val) {}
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
    InfoEvent(shared_ptr<Entity> instigator, string infoText)
        : Event(instigator, infoText, nullptr) {}
};

//event for doing nothing:
struct NothingEvent : public Event {
    //constructor doesn't need any info
    NothingEvent()
        : Event(nullptr, "", nullptr) {}
};

//events for dying:
struct DerezzedEvent : public Event {
    DerezzedEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction)
        : Event(instigator, infoText, nextAction) {}
};
struct DestroyedEvent : public Event {
    DestroyedEvent(shared_ptr<Entity> instigator, string infoText, function<shared_ptr<Event>(Map&)> nextAction)
        : Event(instigator, infoText, nextAction) {}
};
//TODO dying for netrunners

#endif