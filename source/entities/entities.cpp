#include <string>
#include <unordered_map> //for figuring out which entity is which
#include <functional> //for pointing to functions
#include <memory> // shared ptr & make_shared
using namespace std;

//includes all the headers from every entity automatically
#include "entities.h"

//lookup table mapping strings to constructor functions for entities
//since constructor funtions are weird, each of them is wrapped in a lambda function
const unordered_map<string, function<shared_ptr<Entity>(string, string)>> entityLUT = {
    {"Hellhound",   [](string s, string id){return make_shared<Hellhound>(s,id);}}, 
    {"Root",        [](string s, string id){return make_shared<Root>(s,id);}}, 
    {"Password",    [](string s, string id){return make_shared<Password>(s,id);}}, 
    {"File",        [](string s, string id){return make_shared<File>(s,id);}}, 
};

//table for all entities that stores the number of instances that exist of each entity
//static, so maintains its values over multiple function calls
//constructed based on the entityLUT's keys, all values start at 0
static unordered_map<string, int> entityNumInstances = []() { //constructed via lambda function at startup
    unordered_map<string, int> map; //make the object
    map.reserve(entityLUT.size()); //reserve enough space for all entries
    for (const auto& [key, value] : entityLUT) { //for every entry in entityLUT:
        map.emplace(key, 0); //mirror the key, make the value 0 (no instances exist yet)
    }
    return map; //pass the value back out
}(); //immediately call the above lambda function

shared_ptr<Entity> strToEntity(string name) {
    string s = ""; //parameters for the Entity constructor
    //if the name has a hyphen in it (ex. Password-8), remove everything after the hyphen
    // from "name" and put it into "s"
    size_t hyphenLoc = name.find('-');
    if (hyphenLoc != string::npos) {
        s = name.substr(hyphenLoc + 1); //everything after the hyphen
        name = name.substr(0, hyphenLoc); //everything before the hyphen
    }

    auto lutIt = entityLUT.find(name); //try to find this item
    //affirm that the item was actually found in the lookup table
    if (lutIt == entityLUT.end()) { //if the name wasn't found in the LUT...
        //throw an exception
        throw EntityParseException("Error: Entity \""+name+"\" unable to be parsed.\n");
    }
    //if the code makes it down here, the entity was found! hooray!
    
    //calculate the new entity's ID based on name and instance number
    auto instIt = entityNumInstances.find(name); //assume that name can be found in entityNumInstances because it was found in entityLUT already
    string id = name; //id begins as the name of the entity type
    if (instIt->second != 0) { //if it isn't the first entity of its type...
        id += "(" + to_string(instIt->second) + ")"; //add its instance number to its ID. ex. 2nd hellhound is "Hellhound(1)"
    }
    instIt->second += 1; //increment instance number for this entity type

    return (lutIt->second)(s, id); //call the constructor from entityLUT with parameters s and id. 
    /*
    shared_ptr<Entity> myEntity;
    if (it != entityLUT.end()) {
        //the entity was found in the lookup table
        //also find its 
        //it->first will be name again, it->second is the constructor function
        myEntity = (it->second)(s); //pass variable s as a parameter to the constructor
        //TODO: try catch for incorrect parsing of s when calling the constructor
    } else {
        //entity was not found in the lookup table. throw an error. 
        throw EntityParseException("Error: Entity \""+name+"\" unable to be parsed.\n");
    }
    myEntity = (it->second)(s);
    return myEntity;
    */
}