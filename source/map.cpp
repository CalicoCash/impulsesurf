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
//defaults to taking only the "a" branches, but that can be changed with the "path" parameter
//ex. providing "b" to path means it will branch to b at the first crossroads. afterwards, it takes all the a paths. 
//TODO: make it work with entity printOrderPriority
string Map::floors_string(string path) {
    //"s" will be filled up with data over the course ofthis function, 
    // and eventually will be the return value at the very end
    string s = ""; 
    s += mapName + "\n"; //name of the architecture

    //convert "path" to easier to work with data
    int pathSize = path.length(); //number of path forks that are provided
    int pathBranches[pathSize]; //path, but in integer array form rather than string
    for (int i = 0; i < pathSize; i++) { //fill out pathSize
        pathBranches[i] = path.c_str()[i] - 'a'; //convert characters to integers
    }

    //step through the floors of the architecture
    shared_ptr<Floor> curFloor = firstFloor; //start at the top of the arch
    int branchesTaken = 0; //index variable for pathBranches. iterates every time a branch is taken
    while (1) {
        //add this floor's data to the string
        s += spaced_line("Floor " + curFloor->getName()); //name of the floor at the top
        for (size_t i = 0; i < curFloor->entities.size(); i++) { //print all entities in the floor
            //TODO: way for entities to be unimportant
            s += curFloor->entities[i]->getName() + "\n";
        }

        //figure out what the next floor is
        int numSubfloors = curFloor->subfloors.size(); //number of subfloors directly below this floor
        if (numSubfloors == 0) { //no floors below
            break; //bottom of the arch, nothing left to print
        } else if (numSubfloors == 1) { //non-branching, a single floor below this one
            curFloor = curFloor->subfloors[0]; //only one way to go down
        } else { //multiple subfloors, a branching choice
            //add a line indicating the branch
            string branchText = "BRANCH a";
            //add onto that line based on how many branching paths there are
            for (int i = 1; i < numSubfloors; i++) {
                branchText.push_back('/');
                branchText.push_back(i+'a'); //adds on "/b" the first time, then "/c", then "/d", etc
            }
            s += spaced_line(branchText); //add to final string

            //lots of logic to figure out the next floor
            if (branchesTaken >= pathSize) { //if there's no specified path to take:
                curFloor = curFloor->subfloors[0]; //take the "a" path by default
                branchesTaken += 1; //technically useless here, but whatever
            } else if (pathBranches[branchesTaken] >= numSubfloors) { //if the specified branch path doesn't exist (out of bounds of the subfloors array):
                //onerous two-line casting to turn an int into a char into a string
                char invalidPathChar = pathBranches[branchesTaken] + 'a'; //the character associated with the branch that doesn't exist
                string invalidPathStr{invalidPathChar}; //as above, but a string!
                s += spaced_line("BR."+invalidPathStr+" NOT FOUND"); //tell the user that the branch they chose doesn't exist
                break; //can't continue if the branch isn't real
            } else { //when the branch is specified and exists:
                curFloor = curFloor->subfloors[pathBranches[branchesTaken]];
                branchesTaken += 1;
            }
        }
    }

    return s;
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
//suffix can be longer than necessary, but cannot be shorter than necessary.
//if the floor doesn't exist, throws a FloorNotFoundException
shared_ptr<Floor> Map::getFloor(int level, string suffix) {
    if (level < 0) {
        throw FloorNotFoundException("Error: floor level \""+to_string(level)+"\" illegal. Level cannot be negative.\n");
    }
    //figure out the path we should take from suffix
    int crossroadsPathsLen = suffix.length();
    int crossroadsPaths[crossroadsPathsLen]; //array of ints, each representing a direction to take at a crossroads
    for (int i = 0; i < crossroadsPathsLen; i++) {
        char c = suffix[i]; //get character at index i of suffix
        int direction = c - 'a'; //turn that character into an integer (a=0, b=1, c=2, etc)
        crossroadsPaths[i] = direction; //store that in crossroadsPaths
    }
    //crossoradsPaths is now filled with values

    shared_ptr<Floor> curFloor = firstFloor;
    int crossroadsIndex = 0;
    //loop, descending one floor per loop, until reaching the desired depth
    while (curFloor->getLevel() < level) { 
        int numSubfloors = curFloor->subfloors.size();
        if (numSubfloors == 0) { //no floors below:
            //can't progress further, throw an error
            throw FloorNotFoundException("Error when finding floor " + to_string(level) + suffix + 
                ": No floors found below " + curFloor->getName()+"\n");
        } else if (numSubfloors == 1) { //one floor below:
            curFloor = curFloor->subfloors[0]; //go to that one floor
        } else { //multiple floors below:
            if (crossroadsIndex >= crossroadsPathsLen) { //if there are no more specified directions:
                //throw an error asking for more direction specifications
                throw FloorNotFoundException("Error when finding floor " + to_string(level) + suffix + 
                    ": " + curFloor->getName() + " has branching paths below, but the suffix provided was only " + suffix+"\n");
            }
            int suggestedPath = crossroadsPaths[crossroadsIndex]; //path that we should take
            if (suggestedPath >= numSubfloors) { //if the suggested path doesn't exist:
                char pathAsChar = suggestedPath + 'a';
                throw FloorNotFoundException("Error when finding floor " + to_string(level) + suffix + 
                ": path " + to_string(pathAsChar) + "does not exist below floor " + curFloor->getName()+"\n");
            }
            //if there are no problems:
            curFloor = curFloor->subfloors[suggestedPath]; //take the suggested path downwards
            crossroadsIndex++; //increment the index for what paths to take
        }
    }
    //at the end of the loop, we've descended far enough to get to the required floor, taking all necessary paths to get there
    return curFloor; 
}

//update the known position of an entity in the entityFloorLUT
void Map::updateEntityFloorLUT(string entityID, shared_ptr<Floor> newFloor) {
    entityFloorLUT.find(entityID)->second = newFloor;
}