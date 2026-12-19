#include <string>
using namespace std;

#include "hellhound.h"
#include "../entity.h"

Hellhound::Hellhound(string s, string id) : BlackICE(id, BlackICEType::AntiPersonnel, 6, 6, 6, 2, 20) {}

string Hellhound::getDescription() {
    return "a spooky silly dog!\n";
}