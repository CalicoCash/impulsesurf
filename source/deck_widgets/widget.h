#ifndef IMPULSESURF_WIDGET_H
#define IMPULSESURF_WIDGET_H

#include <string> //for general string stuff
using namespace std;

//abstract class for all entities
//everything else that exists on the board inherits from here

class Widget {
    private:
        //string name;
        //int health;
    public:
        //constructor? maybe?
        //Entity(string name_val, int health_val) 
        //    : name(name_val), health(health_val) {}
        Widget() {}

        virtual string getName() = 0;
        virtual string getDescription() = 0;
};

#endif