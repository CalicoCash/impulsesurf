#include <string>
using namespace std;

#include "file.h"

File::File(string s) : Entity() {
    this->dv = stoi(s);
}

string File::getName() {
    return "File (DV"+to_string(dv)+")";
}

string File::getDescription() {
    return "A data file. Requires a DV"+to_string(dv) + " Eye-Dee check to identify the contents.";
}