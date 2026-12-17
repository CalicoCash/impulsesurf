#ifndef IMPULSESURF_FILE_H
#define IMPULSESURF_FILE_H

#include <string>
using namespace std;

#include "../entity.h"

class File : public Entity {
    private: 
        int dv;
    public:
        File(string s, string id);
        string getDescription() override;
        string getName() override;
};

#endif