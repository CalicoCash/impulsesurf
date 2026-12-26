#ifndef IMPULSESURF_WORM_H
#define IMPULSESURF_WORM_H

#include <string>
using namespace std;

#include "spawner.h"

class Worm : public Spawner {
    public:
        Worm();
        string getDescription() override;
        string getName() override;
};

#endif