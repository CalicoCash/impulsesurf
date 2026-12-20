#ifndef IMPULSESURF_HELLHOUND_H
#define IMPULSESURF_HELLHOUND_H

#include <string>
using namespace std;

#include "black_ice.h"

class Hellhound : public BlackICE {
    public:
        Hellhound(string s, string id);
        string getDescription() override;
        shared_ptr<Event> badStuff(shared_ptr<Entity> target) override;
};

#endif