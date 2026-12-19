#ifndef IMPULSESURF_BLACK_ICE_H
#define IMPULSESURF_BLACK_ICE_H

#include <string>
using namespace std;

#include "../entity.h"

enum class BlackICEType {
    AntiProgram,
    AntiPersonnel,
};

class BlackICE : public Entity {
    private:
        BlackICEType biType;
        int per;
        int spd;
        int atk;
        int def;
        int rez;
    public:
        BlackICE(string id, BlackICEType biType_val, int per_val, int spd_val, int atk_val, int def_val, int rez_val);
        Event onTurn(Map cyberspace) override;
        shared_ptr<Entity> findTarget(vector<shared_ptr<Entity>> entitiesHere);
        
};

#endif