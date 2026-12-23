#include <string>
using namespace std;

#include "root.h"
#include "arch_feature.h"

Root::Root(string s, string id) : ArchFeature(id) {}

string Root::getDescription() {
    return "The root node of this net architecture. Netrunners can leave viruses here.";
}