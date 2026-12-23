#ifndef IMPULSESURF_ROOT_H
#define IMPULSESURF_ROOT_H

#include <string>
using namespace std;

#include "arch_feature.h"

class Root : public ArchFeature {
    public:
        Root(string s, string id);
        string getDescription() override;
};

#endif