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
    private:
        int level;
        string suffix;
    public:
        vector<shared_ptr<Entity>> entities;
        vector<shared_ptr<Floor>> subfloors;
        Floor(int level_val, string suffix_val, vector<shared_ptr<Entity>> entities_val, vector<shared_ptr<Floor>> subfloors_val)
            : level(level_val), suffix(suffix_val), entities(entities_val), subfloors(subfloors_val) {}

        string getName();
        int getLevel() {return level;}
        string getSuffix() {return suffix;}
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
        string viewPath = ""; //the path through the branches of the map that we're looking at
        //regular constructor:
        Map(string mapName_val, shared_ptr<Floor> firstFloor_val);
        Map();

        string floors_string();
        shared_ptr<Floor> floorBelowFromPath(shared_ptr<Floor> curFloor, string path);
        shared_ptr<Floor> findFloorFromEntity(shared_ptr<Entity> entityToFind);
        void addEntityToFloor(shared_ptr<Entity> entityToAdd, shared_ptr<Floor> floorForEntity);
        shared_ptr<Entity> getEntityFromID(string entityID);
        shared_ptr<Floor> getFloor(int level, string suffix);
        void updateEntityFloorLUT(string entityID, shared_ptr<Floor> newFloor);
};

class EntityNotFoundException : public runtime_error {
    public:
        explicit EntityNotFoundException(const string& message)
            : runtime_error(message) {}
};

class FloorNotFoundException : public runtime_error {
    public:
        explicit FloorNotFoundException(const string& message)
            : runtime_error(message) {}
};

class MalformedPathException : public runtime_error {
    public:
        explicit MalformedPathException(const string& message)
            : runtime_error(message) {}
};

string spaced_line(string);

#endif