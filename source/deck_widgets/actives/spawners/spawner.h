#ifndef IMPULSESURF_SPAWNER_H
#define IMPULSESURF_SPAWNER_H

#include <string>
using namespace std;

#include "../active.h"
#include "../../../event.h"

class Spawner : public Active {
    private:
        shared_ptr<Entity> spawnee = nullptr;
        const string entityName; //must be exactly what's in the entityLUT over in entities.cpp
    public:
        Spawner(string entityName_val) 
            : Active(), entityName(entityName_val) {}
        bool canBeActivated() override;
        shared_ptr<Event> activateWidget() override;
};

#endif