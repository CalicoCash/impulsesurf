#ifndef IMPULSESURF_BLACK_ICE_H
#define IMPULSESURF_BLACK_ICE_H

#include <string>
using namespace std;

#include "../entity.h"

class BlackICE : public Entity {
    private:
        int per;
        int spd;
        int atk;
        int def;
        int rez;
    public:
        BlackICE(string id, int per_val, int spd_val, int atk_val, int def_val, int rez_val);
        Event onTurn(Map cyberspace) override;
        
};

#endif