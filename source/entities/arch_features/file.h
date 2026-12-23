#ifndef IMPULSESURF_FILE_H
#define IMPULSESURF_FILE_H

#include <string>
using namespace std;

#include "arch_feature.h"

class File : public ArchFeature {
    private: 
        int dv;
    public:
        File(string s, string id);
        string getDescription() override;
        string getName() override;
};

#endif