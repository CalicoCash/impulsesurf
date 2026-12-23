#ifndef IMPULSESURF_ARCH_FEATURE_H
#define IMPULSESURF_ARCH_FEATURE_H

#include <string>
using namespace std;

#include "../entity.h"

//abstract class for all netrunners
//everything that stays the same between types of netrunner will be defined by this class

class ArchFeature : public Entity {
    public:
        ArchFeature(string id)
            : Entity(id, 
                EntityType::Other, 
                0, 
                nullptr, 
                true, 
                -1, //appear at bottom of a floor
                false
            ) {}
};

#endif