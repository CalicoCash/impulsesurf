#ifndef IMPULSESURF_PROGRAM_H
#define IMPULSESURF_PROGRAM_H

#include <string>
#include <memory>
using namespace std;

#include "../entity.h"

//abstract class for all programs
//everything that stays the same between types of program will be defined by this class

class Program : public Entity {
    protected:
        int rez; //resolution. health, basically. 
    public:
        Program(string id, int rez_val)
            : Entity(id, EntityType::Program), rez(rez_val) {}

        shared_ptr<Event> respondToEvent(shared_ptr<Event> eventHappening) override; //for taking damage & derezzing
};

#endif