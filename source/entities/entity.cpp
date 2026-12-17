#include <string>
#include <ctsdlib> //for rand()
#include <ctime> //for time()
using namespace std;

#include "entity.h"

//seed the random number generator
namespace {
    const bool runOnce = []() {
        srand(time(0));
        return true;
    }();
}

//returns a random value from 1 to 10
int d10() {
    return (rand() % 10)+1;
}