#ifndef IMPULSESURF_NETRUNNER_H
#define IMPULSESURF_NETRUNNER_H

#include <string>
using namespace std;

#include "../entity.h"

//abstract class for all netrunners
//everything that stays the same between types of netrunner will be defined by this class

class Netrunner : public Entity {
    private:
        int interface;
        int health;
    public:
        Netrunner(string id, int team, int interface_val, int health_val);
};

#endif