#include <iostream> //for cout
#include <memory> //for shared ptr
#include <stdexcept> //for exception catching
using namespace std;

#include "terminal_control.h"
#include "terminals.h"
#include "../map.h"
#include "../cyberdeck.h"
#include "../json_parse/json_parse.h"

void control_main() {
    cout << "this is the control board!\n";

    //newTerminal("-map");
    try {
        Map arch = parseJsonFileToMap("test");
        cout << arch.floors_string("a");
    } catch (const JsonReadException& e) {
        cerr << e.what();
    }

    try {
        Cyberdeck deck = parseJsonFileToCyberdeck("zachary");
        cout << deck.widgets[2]->getDescription() << " yessir!!!\n";
    } catch (const JsonReadException& e) {
        cerr << e.what();
    }

    string inp;
    getline(cin, inp);
}