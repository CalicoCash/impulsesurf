#include <iostream> //for cout
#include <cstring> //for comparing strings
#include <cstdlib> //for initializing rand
#include <ctime> //for time()
//#include <string> //for general string stuff
using namespace std;

#include "main.h"
#include "terminals/all_terminals.h" // IWYU pragma: keep

int main(int argc, char* argv[]) {
    //initialize rand() generator
    srand(time(0));

    //branch functionality based on what flags were provided
    if (argc == 1) {
        //no flags: open the control terminal
        newTerminal("-control");
        cout << "new terminal opened\n";
    } else if (strcmp(argv[1], "-control") == 0) {
        //run control terminal code
        return control_main();
    } else if (strcmp(argv[1], "-map") == 0) {
        //run map terminal code
        return map_main();
    }

    return 0;
}