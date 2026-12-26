#include <string>
#include <unordered_map> //for figuring out which widget is which
#include <functional> //for pointing to functions
#include <memory> // shared ptr & make_shared
using namespace std;

#include "widget.h"
//all widgets (the IWYU pragma is to get clangd to stop yelling at me):
#include "passives/all_passives.h" // IWYU pragma: keep
#include "actives/all_actives.h" // IWYU pragma: keep

shared_ptr<Widget> strToWidget(string name) {
    //lookup table mapping strings to constructor functions for entities
    //since constructor funtions are weird, each of them is wrapped in a lambda function
    const unordered_map<string, function<shared_ptr<Widget>()>> widgetLUT = {
        {"Worm",        [](){return make_shared<Worm>();}}, 
        {"Sword",       [](){return make_shared<Sword>();}}, 
    };

    auto it = widgetLUT.find(name); //try to find this item
    shared_ptr<Widget> myWidget;
    if (it != widgetLUT.end()) {
        //the widget was found in the lookup table
        //it->first will be name again, it->second is the constructor function
        myWidget = (it->second)(); //call constructor
    } else {
        //widget was not found in the lookup table. throw an error. 
        throw WidgetParseException("Error: Widget \""+name+"\" unable to be parsed.\n");
    }

    return myWidget;
}