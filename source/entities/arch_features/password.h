#ifndef IMPULSESURF_PASSWORD_H
#define IMPULSESURF_PASSWORD_H

#include <string>
using namespace std;

#include "../entity.h"

class Password : public Entity {
    private: 
        int dv;
    public:
        Password(string s, string id);
        string getDescription() override;
        string getName() override;
};

#endif