#ifndef IMPULSESURF_ACTIVE_H
#define IMPULSESURF_ACTIVE_H

#include <string>
using namespace std;

#include "../widget.h"
#include "../../event.h"

class Active : public Widget {
    private:
        bool usedThisTurn = false;
    public:
        Active() : Widget() {}
        virtual shared_ptr<Event> activateWidget() = 0;
        virtual bool canBeActivated();
};

#endif