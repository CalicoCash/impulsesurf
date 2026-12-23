#include <string> //for general string stuff
#include <memory> //for shared ptr
#include <vector> //for vectors
#include <fstream> //for reading files
//json.hpp is a helluva file. compiling this cpp file will always take 10 billion years because of this
//it's too convenient to not use, though. so i'm using it. boo hoo 5 extra seconds of compiling. 
#include "json.hpp" //for parseing json file
using namespace std;
using nlohmann::json;

#include "json_parse.h"
#include "../entities/entity.h"
#include "../map.h"
#include "../deck_widgets/widget.h"
#include "../cyberdeck.h"

//expects full filename
//ex. to get "maps/test.json", filename should just be "test" and dir should be "maps"
//TODO: make work even when "test.json" is passed
json fileToJson(string fileName) {
    //create variable "jsonfile" as an ifstream
    ifstream jsonFile(fileName);
    //check if it actually worked
    if (!jsonFile.is_open()) {
        throw JsonReadException("Error: Unable to locate file \""+fileName+"\". ");
    }
    //parse file to json
    return json::parse(jsonFile);
}

//throws a JsonReadException if "field" isn't a key in the "thisJson" object
//otherwise does nothing. Helps validate that json files are properly formatted. 
//the jsonName field only affects the error message produced when it throws an exception
void affirmJsonContains(json& thisJson, string field, string jsonName) {
    if (!thisJson.contains(field)) {
        throw JsonReadException("Error: " + jsonName + " does not contain the field \""+field+"\".\n");
    }
}

//parses a json file into a Map object, filled with the proper floor & entity objects
//"filename" should be stripped of the "maps/" prefix and ".json" suffix
//  ex. to parse maps/test.json, pass "test" as the filename
//if the json file isn't formatted right, throws a JsonReadException. make sure to catch that in case of bad files. 
//required in json: a "name" attribute for the name of the architecture
//                  a "map" attribute holding all the floors of the architecture
Map parseJsonFileToMap(string fileName) {
    //create full filename
    string fullFileName = "maps/"+fileName+".json";
    //parse file to json
    json mapData = fileToJson(fullFileName);

    //check if the name and map attributes actually exist
    affirmJsonContains(mapData, "name", fullFileName);
    affirmJsonContains(mapData, "map", fullFileName);
    //if we haven't thrown an exception from those, we're good

    //extract name
    string mapName = mapData["name"];
    //attempt to recursively parse the floors
    try {
        shared_ptr<Floor> firstFloor = parseJsonToFloor(mapData["map"], 0, "");
        //success!
        return Map(mapName, firstFloor);
    } catch (const JsonReadException& e) {
        //if the parse fails somewhere down, print an error and the trace
        throw JsonReadException("Error during map parsing of \""+fullFileName+"\":\n" + e.what());
    }
}

//recursively parses a json object into a Floor object
//required in json: an "entities" attribute that's an array of strings representing entities
//                  a "subfloors" attribute that's an array of floor objects just like this one
//these arrays can be empty, but they must exist and be arrays
//floorData is the json object, floorNumber is the depth of this floor (zero-indexed), 
// floorSuffix is what (if any) column this floor is (ex. "a" or "bc" or "")
//if calling on the firstFloor of a map, use 0 for floorNumber and "" for floorSuffix
//can throw the JsonReadExceptions. handle those if you're calling it
shared_ptr<Floor> parseJsonToFloor(json& floorData, int floorNumber, string floorSuffix) {
    //assemble name for floor (for debug messages only, not actually useful if everything goes right)
    string floorName = to_string(floorNumber) + floorSuffix;

    //check if the entities and subfloors attributes actually exist
    affirmJsonContains(floorData, "entities", "Floor " + floorName);
    affirmJsonContains(floorData, "subfloors", "Floor " + floorName);

    //parse entities:
    vector<shared_ptr<Entity>> entities; //vector to be filled in the for loop
    //loop through all entities & parse them into an array
    int numEntities = size(floorData["entities"]); //number of entities in the array
    for (int i = 0; i < numEntities; i++) { //for every entity...
        try {
            //attempt to parse each string into an entity and add it to the list
            entities.push_back(strToEntity(floorData["entities"][i]));
        } catch (const EntityParseException& e) {
            //if the parsing fails: throw an error saying it failed and include the error out from strToEntity
            throw JsonReadException("Floor " + floorName+": Entity " + to_string(i) + " failed to parse:\n" + e.what());
        }
    }

    //parse subfloors:
    vector<shared_ptr<Floor>> subfloors; //vector to be filled in the for loop
    int numSubfloors = size(floorData["subfloors"]); //number of subfloors in the array
    for (int i = 0; i < numSubfloors; i++) { //for every subfloor...
        try {
            string nextSuffix = floorSuffix;
            //if there's only 1 subfloor, the suffix stays the same as it was for this floor (if statement never runs)
            if (numSubfloors > 1) { //if there's more than 1 subfloor...
                //add to the suffix of each subfloor. 'a' for the first, 'b' for the second...
                char suf = i+'a';
                nextSuffix.push_back(suf);
            }
            //parse subfloor as a floor and add it to the vector
            subfloors.push_back(parseJsonToFloor(floorData["subfloors"][i], floorNumber+1, nextSuffix));
        } catch (const JsonReadException& e) {
            //there was a problem somewhere in a lower subfloor
            //propagate the exception upward
            throw JsonReadException("Below floor " + floorName+"...\n" + e.what());
        }
    }

    //if all goes well, entities and subfloors will be filled with values by now
    //make the floor object and return it
    return make_shared<Floor>(floorNumber, floorSuffix, entities, subfloors);
}

Cyberdeck parseJsonFileToCyberdeck(string fileName) {
    //create full filename
    string fullFileName = "cyberdecks/"+fileName+".json";
    //parse file to json
    json deckData = fileToJson(fullFileName);

    //check if the name and map attributes actually exist
    affirmJsonContains(deckData, "name", fullFileName);
    affirmJsonContains(deckData, "interface", fullFileName);
    affirmJsonContains(deckData, "cyberdeck", fullFileName);
    //if we haven't thrown an exception from those, we're good

    //extract name & interface
    string deckName = deckData["name"];
    int deckInterface = deckData["interface"];
    //attempt to parse all deck widgets
    vector<shared_ptr<Widget>> widgets;
    int numWidgets = size(deckData["cyberdeck"]);
    for (int i = 0; i < numWidgets; i++) { //for each widget...
        //attempt to parse the widget
        try {
            widgets.push_back(strToWidget(deckData["cyberdeck"][i]));
            //if this works, amazing!
        } catch (const EntityParseException& e) { //if it doesn't work:
            //throw an error saying it failed and include the error out from strToEntity
            throw JsonReadException(fullFileName+": Widget " + to_string(i) + " failed to parse:\n" + e.what());
        }
    }
    
    //if all goes well, widgets will be filled with values by now
    //make the deck object and return it
    return Cyberdeck(deckName, deckInterface, widgets);
}