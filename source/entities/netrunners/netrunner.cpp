#include <string>
#include <memory>
using namespace std;

#include "netrunner.h"
#include "../entity.h"

Netrunner::Netrunner(string id, int team, int interface_val, int health_val) 
    : Entity(id, 
        EntityType::Netrunner, 
        team, 
        nullptr, 
        true, 
        1, //appear at top of a floor
        true //start in initiative
    ), 
    interface(interface_val), health(health_val) {}

//TODO take damage, do death's door checks