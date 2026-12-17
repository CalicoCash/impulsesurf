#ifndef IMPULSESURF_ENTITY_FWD_H
#define IMPULSESURF_ENTITY_FWD_H

//forward declaration of Entity
//makes it so that map.h can exist without circular dependencies, 
//since entities have functions on maps and maps contain entities
//this way, map.h can know what an entity is without needing entities to already know what maps are
class Entity;

#endif