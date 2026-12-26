#include <cstdlib> //for rand()

//returns a random value from 1 to 10
int d10() {
    return (rand() % 10)+1;
    //TODO crit succeed and fail
}

//return the sum result of a number of 6-sided dice rolls
int nd6(int num) {
    int total = 0; 
    //loop "num" times, rolling a d6 each time
    for (int i = 0; i < num; i++) {
        total += (rand() % 6)+1; //add a number from 1-6 to the total
    }
    return total;
}