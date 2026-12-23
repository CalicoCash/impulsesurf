#ifndef IMPULSESURF_TERMINAL_CONTROL_H
#define IMPULSESURF_TERMINAL_CONTROL_H

#include <memory>
#include <deque>

#include "../map.h"
#include "../entities/entity.h"
#include "../cyberdeck.h"

int control_main();
void fillInitiativeQueue(deque<shared_ptr<Entity>>& initiativeQueue, shared_ptr<Floor> curFloor);
string runInitiativeLoop(Map& arch, Cyberdeck& deck);
void eventHandler(shared_ptr<Event> e, Map& arch, deque<shared_ptr<Entity>>& initiaiveQueue);
shared_ptr<Floor> findFloorToMoveTo(shared_ptr<Floor> curFloor, shared_ptr<MoveEvent> e, Map& arch);

#endif