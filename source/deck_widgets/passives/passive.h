#ifndef IMPULSESURF_PASSIVE_H
#define IMPULSESURF_PASSIVE_H

#include <string>
using namespace std;

#include "../widget.h"
#include "../../event.h"

class Passive : public Widget {
    public:
        virtual shared_ptr<Entity> spawnAtJackIn() = 0;
};

#endif