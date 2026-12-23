#ifndef IMPULSESURF_PASSWORD_H
#define IMPULSESURF_PASSWORD_H

#include <string>
using namespace std;

#include "arch_feature.h"

class Password : public ArchFeature {
    private: 
        int dv;
        bool operational; //true at first, false when cracked
    public:
        Password(string s, string id);
        string getDescription() override;
        string getName() override;
        void modifyEvent(shared_ptr<Event>& eventPending) override; //for blocking descents
        shared_ptr<Event> respondToEvent(shared_ptr<Event> eventHappening) override; //for being cracked by backdoor....pause.
};

#endif