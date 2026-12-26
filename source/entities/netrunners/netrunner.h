#ifndef IMPULSESURF_NETRUNNER_H
#define IMPULSESURF_NETRUNNER_H

#include <string>
#include <vector>
#include <memory>
using namespace std;

#include "../entity.h"
#include "../../deck_widgets/widget.h"
#include "../../deck_widgets/actives/attackers/attacker.h"

//abstract class for all netrunners
//everything that stays the same between types of netrunner will be defined by this class

class Netrunner : public Entity {
    private:
        int interface;
        int health;
        vector<shared_ptr<Widget>> deck;
        shared_ptr<Attacker> attackingWith;
    public:
        Netrunner(string id, int team, int interface_val, int health_val, vector<shared_ptr<Widget>> deck_val);
        shared_ptr<Event> respondToEvent(shared_ptr<Event> eventHappening) override;

        int getInterface() {return interface;}
};

#endif