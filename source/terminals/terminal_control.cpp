#include <iostream> //for cout
#include <memory> //for shared ptr
using namespace std;

#include "terminal_control.h"
#include "terminals.h"
#include "../map.h"
#include "../cyberdeck.h"
#include "../json_parse/json_parse.h"
#include "../entities/entity.h"
#include "../entities/netrunners/player.h"
#include "../event.h"

void control_main() {
    cout << "this is the control board!\n";

    //newTerminal("-map");
    
    try {
        //parse map
        Map arch = parseJsonFileToMap("test");
        //cout << arch.floors_string("a");

        //parse cyberdeck
        Cyberdeck deck = parseJsonFileToCyberdeck("zachary");
        //cout << deck.widgets[2]->getDescription() << " yessir!!!\n";

        shared_ptr<Entity> playerEntity = make_shared<Player>(deck.deckName, deck.interface, 40);
        arch.addEntityToFloor(playerEntity, arch.firstFloor);

        shared_ptr<Entity> hellhoundzero = arch.getEntityFromID("Hellhound");
        //move hellhound illegally
        arch.firstFloor->subfloors[0]->entities.erase(arch.firstFloor->subfloors[0]->entities.begin());
        arch.firstFloor->entities.push_back(hellhoundzero);
        hellhoundzero->follow(playerEntity);
        //Event result = hellhoundzero->onTurn(arch);
        shared_ptr<Event> result = hellhoundzero->respondToEvent(make_shared<MoveUpEvent>(playerEntity, "oh i'm goin", nullptr));
        cout << result->infoText;

        //cout << arch.floors_string("a");
    } catch (const JsonReadException& e) {
        cerr << e.what();
    }    

    string inp;
    getline(cin, inp);
}