#ifndef IMPULSESURF_ATTACKER_H
#define IMPULSESURF_ATTACKER_H

#include <string>
using namespace std;

#include "../active.h"
#include "../../../event.h"
#include "../../../entities/netrunners/netrunner_fwd.h"

//active widgets. when activated, they initiate an attack against a valid target. they can also be used to ambush.

class Attacker : public Active {
    private:
        const int atk;
    public:
        Attacker(int atk_val) 
            : Active(), atk(atk_val) {}

        shared_ptr<Event> activateWidget() override;
        
        shared_ptr<Event> attack(shared_ptr<Entity> target, shared_ptr<Netrunner> user, FaceoffType fotype);
        virtual shared_ptr<Event> attackResult(shared_ptr<Entity> target, shared_ptr<Netrunner> user) = 0;
};

#endif