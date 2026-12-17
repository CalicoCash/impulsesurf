#ifndef IMPULSESURF_EVENT_H
#define IMPULSESURF_EVENT_H

struct Event {
    string instigatorId;
    string infoText;
    Event(string instigatorId_val, string infoText_val)
        : instigatorId(instigatorId_val), infoText(infoText_val) {}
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
    CheckEvent(string instigatorID, string infoText, int checkValue_val)
        : Event(instigatorID, infoText), checkValue(checkValue_val) {}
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
    FaceoffEvent(string instigatorID, string infoText, int checkValue, FaceoffType foType_val)
        : CheckEvent(instigatorID, infoText, checkValue), foType(foType_val) {}
};
struct AttackEvent : public FaceoffEvent {
    string targetID;
    AttackEvent(string instigatorID, string infoText, int checkValue, FaceoffType foType, string targetID_val)
        : FaceoffEvent(instigatorID, infoText, checkValue, foType), targetID(targetID_val) {}
};
struct DefendEvent : public FaceoffEvent {
    AttackEvent triggerEvent;
    DefendEvent(string instigatorID, string infoText, int checkValue, FaceoffType foType, AttackEvent triggerEvent_val)
        : FaceoffEvent(instigatorID, infoText, checkValue, foType), triggerEvent(triggerEvent_val) {}
};
//other checks
struct BackdoorEvent : public CheckEvent {};
//TODO the rest of these

//event that damages an entity
struct DamageEvent : public Event {
    string targetID;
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
struct InfoEvent : public Event {};

//event for doing nothing:
struct NothingEvent : public Event {
    //constructor that doesn't need info text
    NothingEvent(string instigatorID)
        : Event(instigatorID, "") {}
};

#endif