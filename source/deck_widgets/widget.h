#ifndef IMPULSESURF_WIDGET_H
#define IMPULSESURF_WIDGET_H

#include <string> //for general string stuff
#include <memory>
#include <stdexcept>
using namespace std;

//abstract class for all entities
//everything else that exists on the board inherits from here

class Widget {
    private:
        //string name;
        //int health;
    public:
        Widget() {}

        virtual string getName() = 0;
        virtual string getDescription() = 0;
};

//turn a string into a widget
shared_ptr<Widget> strToWidget(string name);

class WidgetParseException : public runtime_error {
    public:
        explicit WidgetParseException(const string& message)
            : runtime_error(message) {}
};

#endif