#ifndef IMPULSESURF_CYBERDECK_H
#define IMPULSESURF_CYBERDECK_H

#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
using namespace std;

#include "deck_widgets/widget.h"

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