#ifndef IMPULSESURF_WIDGET_H
#define IMPULSESURF_WIDGET_H

#include <string> //for general string stuff
#include <memory>
#include <stdexcept>
using namespace std;

//abstract class for all widgets
//very sparse. widget functionality really lives in the subclasses. 

class Widget {
    private:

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