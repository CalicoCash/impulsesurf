#include <string>
using namespace std;

#include "worm.h" 

Worm::Worm() : Spawner("Worm") {}

string Worm::getName() {
    return "Worm";
}

string Worm::getDescription() {
    return "plus 2 to backdoor checks, i think?";
}