#include "spawner.h"
#include "../../../event.h"

bool Spawner::canBeActivated() {
    return false; //TODO this
}

shared_ptr<Event> Spawner::activateWidget() {
    return make_shared<NothingEvent>(); //TODO this
}