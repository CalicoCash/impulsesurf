#ifndef IMPULSESURF_WORM_H
#define IMPULSESURF_WORM_H

#include <string>
using namespace std;

#include "../widget.h"

class Worm : public Widget {
    public:
        Worm();
        string getDescription() override;
        string getName() override;
};

#endif