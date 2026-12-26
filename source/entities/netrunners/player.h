#ifndef IMPULSESURF_PLAYER_H
#define IMPULSESURF_PLAYER_H

#include <string>
using namespace std;

#include "netrunner.h"

class Player : public Netrunner {
    public:
        Player(string name, int interface, int health,  vector<shared_ptr<Widget>> deck); //constructor doesn't follow typical pattern. special case for Players.
        string getDescription() override;
};

#endif