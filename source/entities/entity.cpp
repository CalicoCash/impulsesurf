#include <string>
#include <cstdlib> //for rand()
using namespace std;

#include "entity.h"

//returns a random value from 1 to 10
int d10() {
    return (rand() % 10)+1;
}