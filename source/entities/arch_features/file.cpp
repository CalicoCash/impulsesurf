#include <string>
using namespace std;

#include "file.h"
#include "arch_feature.h"

File::File(string s, string id) : ArchFeature(id) {
    this->dv = stoi(s);
}

string File::getName() {
    return id + " (DV"+to_string(dv)+")";
}

string File::getDescription() {
    return "A data file. Requires a DV"+to_string(dv) + " Eye-Dee check to identify the contents.";
}