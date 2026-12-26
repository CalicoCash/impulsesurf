#ifndef IMPULSESURF_BLACK_ICE_H
#define IMPULSESURF_BLACK_ICE_H

#include <string>
#include <memory>
using namespace std;

#include "../program.h"

//abstract class for all black ICE
//everything that stays the same between types of black ICE will be defined by this class

enum class BlackICEType {
    AntiProgram,
    AntiPersonnel,
};

class BlackICE : public Program {
    private:
        const BlackICEType biType;
        const int per; //perception. rolled against sliding netrunners
        const int spd; //speed. rolled during ambushes
        const int atk; //attack. rolled when attacking normally. 
        const int def; //defense. rolled when defending normally. 
        virtual shared_ptr<Event> badStuff(shared_ptr<Entity> target) = 0; //what happens when the black ICE hits
        bool ambushing = false; //flag enables when this black ICE has a target that it's going to ambush after other events resolve
    public:
        BlackICE(string id, BlackICEType biType_val, int rez, int per_val, int spd_val, int atk_val, int def_val)
            : Program(id, rez), biType(biType_val), per(per_val), spd(spd_val), atk(atk_val), def(def_val) {}
        shared_ptr<Event> onTurn(Map& cyberspace) override;
        shared_ptr<Event> respondToEvent(shared_ptr<Event> eventHappening) override;
        shared_ptr<Entity> findTarget(Map& cyberspace);
        shared_ptr<Event> respondToEntityMovingHere(shared_ptr<Entity> entityMovingHere, Map& cyberspace) override;
        
};

#endif