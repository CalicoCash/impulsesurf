#ifndef IMPULSESURF_WIDGETS_H
#define IMPULSESURF_WIDGETS_H

#include <string>
#include <memory>
using namespace std;

#include "widget.h"
#include "programs/all_programs.h"

shared_ptr<Widget> strToWidget(string name);

class WidgetParseException : public runtime_error {
    public:
        explicit WidgetParseException(const string& message)
            : runtime_error(message) {}
};

#endif