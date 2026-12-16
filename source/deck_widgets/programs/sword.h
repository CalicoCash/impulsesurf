#ifndef IMPULSESURF_SWORD_H
#define IMPULSESURF_SWORD_H

#include <string>
using namespace std;

#include "../widget.h"

class Sword : public Widget {
    public:
        Sword();
        string getDescription() override;
        string getName() override;
};

#endif