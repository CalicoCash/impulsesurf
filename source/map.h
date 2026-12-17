#ifndef IMPULSESURF_MAPS_H
#define IMPULSESURF_MAPS_H

#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
using namespace std;

#include "entities/entity_fwd.h"

struct Floor {
    string floorName;
    vector<shared_ptr<Entity>> entities;
    vector<Floor> subfloors;
    Floor(string floorName_val, vector<shared_ptr<Entity>> entities_val, vector<Floor> subfloors_val)
        : floorName(floorName_val), entities(entities_val), subfloors(subfloors_val) {}
};

struct Map {
    string mapName;
    Floor firstFloor;
    Map(string mapName_val, Floor firstFloor_val)
        : mapName(mapName_val), firstFloor(firstFloor_val) {}

    string floors_string(string path);
};

string spaced_line(string);

#endif