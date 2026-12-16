#ifndef IMPULSESURF_ROOT_H
#define IMPULSESURF_ROOT_H

#include <string>
using namespace std;

#include "../entity.h"

class Root : public Entity {
    public:
        Root(string s);
        string getDescription() override;
        string getName() override;
};

#endif