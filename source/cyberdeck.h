#ifndef IMPULSESURF_CYBERDECK_H
#define IMPULSESURF_CYBERDECK_H

#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
using namespace std;

#include "deck_widgets/widget.h"

//transitory storage of all the aspects of a player
//parses straight from json, then its attributes are quickly placed into a Player entity
//could probably remove this and make json parse straight to the Player entity, but it's fine this way
//what kind of code doesn't have legacy jank?

struct Cyberdeck {
    string deckName;
    int interface;
    vector<shared_ptr<Widget>> widgets;

    //regular constructor
    Cyberdeck(string deckName_val, int interface_val, vector<shared_ptr<Widget>> widgets_val)
        : deckName(deckName_val), interface(interface_val), widgets(widgets_val) {}
    //null constructor
    Cyberdeck() {}
};

#endif