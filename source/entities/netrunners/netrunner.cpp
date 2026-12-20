#include <string>
#include <memory>
using namespace std;

#include "netrunner.h"
#include "../entity.h"

Netrunner::Netrunner(string id, int team, int interface_val, int health_val) 
    : Entity(id, EntityType::Netrunner, team, nullptr), interface(interface_val), health(health_val) {}