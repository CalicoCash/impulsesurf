#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
#include <unordered_map> //for lookup table
using namespace std;

#include "map.h"
#include "entities/entity.h"

//simple name getter for floor based on level and suffix
string Floor::getName() {
    return to_string(level) + suffix;
}

//constructor fills the LUT with initial values
Map::Map(string mapName_val, shared_ptr<Floor> firstFloor_val) : mapName(mapName_val), firstFloor(firstFloor_val) {
    fillLUTs(firstFloor);
}

//null constructor:
Map::Map() {}

//traverses the whole map and fills the entity to floor LUT and the id to entity LUT
//should be called once on the first floor when constructing the map
void Map::fillLUTs(shared_ptr<Floor> curFloor) {
    //log all entities in this floor
    for (shared_ptr<Entity> thisEntity : curFloor->entities) {
        entityFloorLUT.emplace(thisEntity->getID(), curFloor); //log that this entity lives on this floor
        idToEntityLUT.emplace(thisEntity->getID(), thisEntity); //log that this entity corresponds with this ID
    }
    //repeat for all subfloors
    for (shared_ptr<Floor> subfloor : curFloor->subfloors) {
        //recursive call to this function
        fillLUTs(subfloor);
    }
}

//returns a string showing one path downward through this map
//defaults to taking only the "a" branches, but that can be changed by changing this map's viewPath
//ex. viewPath being "b" means it will branch to b at the first crossroads. afterwards, it takes all the 'a' paths. 
//TODO: make it work with entity printOrderPriority
string Map::floors_string() {
    //"s" will be filled up with data over the course ofthis function, 
    // and eventually will be the return value at the very end
    string s = ""; 
    s += mapName + "\n"; //name of the architecture

    //step through the floors of the architecture
    shared_ptr<Floor> curFloor = firstFloor; //start at the top of the arch
    while (curFloor != nullptr) { //while there are still floors below:
        //add this floor's data to the string
        s += spaced_line("Floor " + curFloor->getName()); //name of the floor at the top
        for (size_t i = 0; i < curFloor->entities.size(); i++) { //print all entities in the floor
            //TODO: way for entities to be unimportant
            s += curFloor->entities[i]->getName() + "\n";
        }

        //if the currentFloor has a branching path below:
        if (curFloor->subfloors.size() > 1) { //more than 1 path down
            //add a line indicating the branch
            string branchText = "BRANCH a";
            //add onto that line based on how many branching paths there are
            for (size_t i = 1; i < curFloor->subfloors.size(); i++) {
                branchText.push_back('/');
                branchText.push_back(i+'a'); //adds on "/b" the first time, then "/c", then "/d", etc
            }
            s += spaced_line(branchText); //add to final string
        }
        //get next floor based on viewPath
        try {
            curFloor = floorBelowFromPath(curFloor, viewPath);
        } catch (const FloorNotFoundException& e) { //if the viewPath included an invalid branch:
            s += spaced_line("BRANCH NOT FOUND"); //tell the user that the branch they chose doesn't exist TODO better text
            break; //can't continue if the branch isn't real
        }
        //if this was the bottom floor, curFloor will be nullptr and the loop will exit 
    }
    //after reaching the final floor, s will be filled with this view of the map as a string

    return s;
}

//finds the floor below this floor, according to what part of the map we're looking at
//if no floors below, returns nullptr. if a single floor below, returns that floor. 
//if multiple floors below, returns whatever floor our path should see. 
// ^^^ during multiple floors looking, if the curFloor's suffix doesn't match the early parts
//     of path, throw an MalformedPathException
// if the path points to a floor that doesn't exist, throw a FloorNotFoundException
//if the path is unspecified beyond a point, the 'a' path will be defaulted to. 
shared_ptr<Floor> Map::floorBelowFromPath(shared_ptr<Floor> curFloor, string path) {
    int numSubfloors = curFloor->subfloors.size();
    if (numSubfloors == 0) { //no floors below this one
        return nullptr; //end of the line
    } else if (numSubfloors == 1) { //a single floor below this one
        return curFloor->subfloors[0]; //return that one floor 
    } else { //multiple branching paths
        //check that path would actually lead us to this floor
        string curFloorPath = curFloor->getSuffix();
        if (path.length() <= curFloorPath.length()) { //if path is smaller than or equal to curFloorPath:
            //add in assumed 'a's to the end of path, make path one longer than curFloorPath
            int numCharsToAdd = curFloorPath.length() - path.length() + 1;
            string charsToAdd(numCharsToAdd, 'a'); 
            path = path + charsToAdd;
        }
        if (curFloorPath != (path.substr(0, curFloorPath.length()))) { //if the curFloorPath doesn't match the start of path:
            //throw an error, because we don't know which path to take
            throw MalformedPathException("Error: Floor " + curFloor->getName() + " not contained within path " + path+".\n");
        } 
        //if we're here, curFloorPath does match the start of path. perfect. 
        char pathDown = path[curFloorPath.length()]; //character indicating what path down we should take
        size_t pathDownInt = pathDown - 'a'; //convert character to integer (a=0, b=1, c=2...)

        if (pathDownInt >= curFloor->subfloors.size()) { //if the path specified is out of bounds:
            //throw an error saying that path below doesn't exist
            throw FloorNotFoundException("Error: branch '" + to_string(pathDown) + "' does not exist below floor " + curFloor->getName() 
                                        + " (provided path was " + path+").\n");
        }
        //if nothing failed:
        return curFloor->subfloors[pathDownInt]; //return the floor below in the correct direction
    }
}

string spaced_line(string s) {
    //TODO: make each spaced line the same width
    const string spacing = "-----";
    return spacing + " " + s + " " + spacing + "\n";
}

//returns the floor of this map which this entity resides on
//because searching the whole map every time would be extremely performance-intensive, uses a lookup table for most cases
//throws EntityNotFoundException if the entity isn't anywhere on the map
shared_ptr<Floor> Map::findFloorFromEntity(shared_ptr<Entity> entityToFind) {
    //first, check if entityID is in the lookup table
    auto lutIt = entityFloorLUT.find(entityToFind->getID()); //try to find entityID in the LUT
    if (lutIt == entityFloorLUT.end()) { //if entityID wasn't found in the LUT:
        //reasonably, this should never happen. entities should be added to the LUT when they're added to the map.
        //TODO warn if this happens
        //in the offchance that someone messes up though, this logic is here as a safety
        //find it manually by traversing the map
        return manualFindFloorFromEntityID(entityToFind->getID(), firstFloor);
    }
    //if that above code didn't run, that means we did find the entity in the LUT
    shared_ptr<Floor> allegedFloor = lutIt->second; //the result from the LUT
    //check if the entity actually does exist in that floor
    for (shared_ptr<Entity> thisEntity : allegedFloor->entities) { //check every entity in allegedFloor:
        if (thisEntity == entityToFind) { //if the entity does exist in this floor:
            return allegedFloor; //the LUT did its job! return the floor where the entity is
        }
    }
    //if we didn't return a value after finishing the above for loop, that means the LUT was wrong. the entity isn't in allegedFloor. 
    //before panicking and doing a manual check, see if the entity is following anyone. 
    //if we have the position of the entity we're following in the LUT, it will be the same as this one's position!
    if (entityToFind->getFollowing() != nullptr) { //if this entity is following someone:
        shared_ptr<Floor> followeeFloor = findFloorFromEntity(entityToFind->getFollowing()); //find the entity that this one is following instead
        //assumes that this entity and the one it's following are on the same floor. if not, problems. big problems.
        lutIt->second = followeeFloor; //update the LUT to point to this floor
        return followeeFloor; //return the floor that was found
    }
    //if there is no entity that we're following...uh oh

    //last resort: search ALL the floors one by one to try to find this entity in the map
    //ideally, this almost never runs. 
    //TODO warn if this happens
    return manualFindFloorFromEntityID(entityToFind->getID(), firstFloor); //if this fails, it'll throw an EntityNotFoundException
}

//helper function for findFloorFromEntity for when the LUT fails
//traverses the entire map searching for the entityID
//if it fails, throws a EntityNotFoundException
shared_ptr<Floor> Map::manualFindFloorFromEntityID(string entityID, shared_ptr<Floor> curFloor) {
    //look for entity on this floor
    for (shared_ptr<Entity> thisEntity : curFloor->entities) {
        if (thisEntity->getID() == entityID) { //if this is the correct entity:
            //bingo! now, try to add this result to the LUT for future reference
            auto result = entityFloorLUT.emplace(thisEntity->getID(), curFloor); //this will work if the value doesn't already exist in the LUT
            if (result.second == false) { //if the emplace() failed: 
                //this means the entityID already exists inside the LUT, and no insertion took place
                entityFloorLUT.find(entityID)->second = curFloor; //update the entry inside the LUT to point to this floor
            } 
            //we've found the entity, return the floor it's on
            return curFloor;
        }
    }
    //if we didn't find it on this floor, check all subfloors
    for (shared_ptr<Floor> subfloor : curFloor->subfloors) {
        //recursive call to this function
        try { //will throw an error if it fails
            //will provide the correct floor if it succeeds
            return manualFindFloorFromEntityID(entityID, subfloor);
        } catch (const EntityNotFoundException& e) {} //ignore errors from subfloors until we've checked every subfloor branch
    }
    //if this floor and all subfloors haven't worked:
    throw EntityNotFoundException("Error: Entity \"" + entityID + "\" could not be located.\n"); //throw error
}

//function to add an entity to a floor in this map
//ensures that all relevant LUTs are updated to know that this entity is here now
void Map::addEntityToFloor(shared_ptr<Entity> entityToAdd, shared_ptr<Floor> floorForEntity) {
    entityFloorLUT.emplace(entityToAdd->getID(), floorForEntity); //log that this entity lives on this floor
    idToEntityLUT.emplace(entityToAdd->getID(), entityToAdd); //log that this entity corresponds with this ID
    floorForEntity->entities.push_back(entityToAdd); //actually put the entity in the map
    return;
}

//finds an entity object within the map by searching up its ID
//O(1) execution, because it just uses a LUT that should always be correct
//if the entity wasn't found, throws an EntityNotFoundException
shared_ptr<Entity> Map::getEntityFromID(string entityID) {
    auto lutIt = idToEntityLUT.find(entityID); //try to find entityID in the LUT
    if (lutIt == idToEntityLUT.end()) { //if entityID wasn't found in the LUT:
        throw EntityNotFoundException("Error: Entity \"" + entityID + "\" does not exist in the idToEntity lookup table.\n"); //throw error
    }
    return lutIt->second; //if the entity was found: return it
}

//returns a floor on the map. 
//goes down "level" times. at crossroads, reffers to "suffix" for directions. 
//suffix can be longer than necessary. if shorter than necessary, assumes that all further paths taken are 'a' paths
//if the floor doesn't exist, throws a FloorNotFoundException
shared_ptr<Floor> Map::getFloor(int level, string suffix) {
    //check that the level provided is positive
    if (level < 0) {
        throw FloorNotFoundException("Error: floor level \""+to_string(level)+"\" illegal. Level cannot be negative.\n");
    }

    shared_ptr<Floor> curFloor = firstFloor;
    //loop, descending one floor per loop, until reaching the desired depth
    while (curFloor->getLevel() < level) { 
        //sometimes this throws FloorNotFoundException on its own, when the path from suffix doesn't exist
        //shouldn't ever throw MalformedPathException, i don't think
        curFloor = floorBelowFromPath(curFloor, suffix);

        if (curFloor == nullptr) { //if there was no floor below curFloor:
            //can't progress further, throw an error
            throw FloorNotFoundException("Error when finding floor " + to_string(level) + suffix + 
                ": No floors found below " + curFloor->getName()+"\n");
        }
    }
    //at the end of the loop, we've descended far enough to get to the required floor, taking all necessary paths to get there
    return curFloor; 
}

//update the known position of an entity in the entityFloorLUT
void Map::updateEntityFloorLUT(string entityID, shared_ptr<Floor> newFloor) {
    entityFloorLUT.find(entityID)->second = newFloor;
}