#ifndef IMPULSESURF_MAPS_H
#define IMPULSESURF_MAPS_H

#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
#include <unordered_map> //for lookup table
#include <stdexcept> //for custom exception throwing
using namespace std;

#include "entities/entity_fwd.h"

struct Floor {
    string floorName;
    vector<shared_ptr<Entity>> entities;
    vector<shared_ptr<Floor>> subfloors;
    Floor(string floorName_val, vector<shared_ptr<Entity>> entities_val, vector<shared_ptr<Floor>> subfloors_val)
        : floorName(floorName_val), entities(entities_val), subfloors(subfloors_val) {}
};

struct Map {
    private:
        unordered_map<string, shared_ptr<Floor>> entityFloorLUT;
        unordered_map<string, shared_ptr<Entity>> idToEntityLUT;
        void fillLUTs(shared_ptr<Floor> curFloor);
        shared_ptr<Floor> manualFindFloorFromEntityID(string entityID, shared_ptr<Floor> curFloor);
    public:
        string mapName;
        shared_ptr<Floor> firstFloor;
        Map(string mapName_val, shared_ptr<Floor> firstFloor_val);

        string floors_string(string path);
        shared_ptr<Floor> findFloorFromEntity(shared_ptr<Entity> entityToFind);
        void addEntityToFloor(shared_ptr<Entity> entityToAdd, shared_ptr<Floor> floorForEntity);
        shared_ptr<Entity> getEntityFromID(string entityID);
};

class EntityNotFoundException : public runtime_error {
    public:
        explicit EntityNotFoundException(const string& message)
            : runtime_error(message) {}
};

string spaced_line(string);

#endif