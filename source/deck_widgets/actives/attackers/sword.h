#ifndef IMPULSESURF_SWORD_H
#define IMPULSESURF_SWORD_H

#include <string>
using namespace std;

#include "attacker.h"
#include "../../../event.h"
#include "../../../entities/netrunners/netrunner.h" 

class Sword : public Attacker {
    public:
        Sword();
        string getDescription() override;
        string getName() override;
        shared_ptr<Event> attackResult(shared_ptr<Entity> target, shared_ptr<Netrunner> user) override;
};

#endif