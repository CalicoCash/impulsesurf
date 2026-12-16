#include <string>
#include <unordered_map> //for figuring out which entity is which
#include <functional> //for pointing to functions
#include <memory> // shared ptr & make_shared
using namespace std;

//includes all the headers from every entity automatically
#include "entities.h"

shared_ptr<Entity> strToEntity(string name) {
    //lookup table mapping strings to constructor functions for entities
    //since constructor funtions are weird, each of them is wrapped in a lambda function
    const unordered_map<string, function<shared_ptr<Entity>(string)>> entityLUT = {
        {"Hellhound",   [](string s){return make_shared<Hellhound>(s);}}, 
        {"Root",        [](string s){return make_shared<Root>(s);}}, 
        {"Password",    [](string s){return make_shared<Password>(s);}}, 
        {"File",        [](string s){return make_shared<File>(s);}}, 
    };
    
    string s = ""; //parameters for the Entity constructor
    //if the name has a hyphen in it (ex. Password-8), remove everything after the hyphen
    // from "name" and put it into "s"
    size_t hyphenLoc = name.find('-');
    if (hyphenLoc != string::npos) {
        s = name.substr(hyphenLoc + 1); //everything after the hyphen
        name = name.substr(0, hyphenLoc); //everything before the hyphen
    }

    auto it = entityLUT.find(name); //try to find this item
    shared_ptr<Entity> myEntity;
    if (it != entityLUT.end()) {
        //the entity was found in the lookup table
        //it->first will be name again, it->second is the constructor function
        myEntity = (it->second)(s); //pass variable s as a parameter to the constructor
        //TODO: try catch for incorrect parsing of s when calling the constructor
    } else {
        //entity was not found in the lookup table. throw an error. 
        throw EntityParseException("Error: Entity \""+name+"\" unable to be parsed.\n");
    }

    return myEntity;
}