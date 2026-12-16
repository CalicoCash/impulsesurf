#include <string> //for general string stuff
#include <vector> //for vectors
#include <memory> //for shared_ptr
using namespace std;

#include "map.h"
#include "entities/entity.h"

//returns a string showing one path downward through this map
//defaults to taking only the "a" branches, but that can be changed with the "path" parameter
//ex. providing "b" to path means it will branch to b at the first crossroads. afterwards, it takes all the a paths. 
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
    Floor curFloor = firstFloor; //start at the top of the arch
    int branchesTaken = 0; //index variable for pathBranches. iterates every time a branch is taken
    while (1) {
        //TODO: make spacing dependent on character amount within the thingy
        //add this floor's data to the string
        s += spaced_line("Floor " + curFloor.floorName); //name of the floor at the top
        for (size_t i = 0; i < curFloor.entities.size(); i++) { //print all entities in the floor
            //TODO: way for entities to be unimportant
            s += curFloor.entities[i]->getName() + "\n";
        }

        //figure out what the next floor is
        int numSubfloors = curFloor.subfloors.size(); //number of subfloors directly below this floor
        if (numSubfloors == 0) { //no floors below
            break; //bottom of the arch, nothing left to print
        } else if (numSubfloors == 1) { //non-branching, a single floor below this one
            curFloor = curFloor.subfloors[0]; //only one way to go down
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
                curFloor = curFloor.subfloors[0]; //take the "a" path by default
                branchesTaken += 1; //technically useless here, but whatever
            } else if (pathBranches[branchesTaken] >= numSubfloors) { //if the specified branch path doesn't exist (out of bounds of the subfloors array):
                //onerous two-line casting to turn an int into a char into a string
                char invalidPathChar = pathBranches[branchesTaken] + 'a'; //the character associated with the branch that doesn't exist
                string invalidPathStr{invalidPathChar}; //as above, but a string!
                s += spaced_line("BR."+invalidPathStr+" NOT FOUND"); //tell the user that the branch they chose doesn't exist
                break; //can't continue if the branch isn't real
            } else { //when the branch is specified and exists:
                curFloor = curFloor.subfloors[pathBranches[branchesTaken]];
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