#ifndef IMPULSESURF_HELLHOUND_H
#define IMPULSESURF_HELLHOUND_H

#include <string>
using namespace std;

#include "../entity.h"

class Hellhound : public Entity {
    public:
        Hellhound(string s);
        string getDescription() override;
        string getName() override;
};

#endif