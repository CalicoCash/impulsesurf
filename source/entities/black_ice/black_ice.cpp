#include <string>
#include <vector>
#include <memory>
using namespace std;

#include "black_ice.h"
#include "../entity.h"
#include "../../map.h"

BlackICE::BlackICE(string id, BlackICEType biType_val, int per_val, int spd_val, int atk_val, int def_val, int rez_val) 
    : Entity(id, EntityType::Program), biType(biType_val), per(per_val), spd(spd_val), atk(atk_val), def(def_val), rez(rez_val) {}

Event BlackICE::onTurn(Map cyberspace) {
    string infoText = ""; //will be filled up with lines as things progress. maybe.

    if (following == nullptr) { //if the black ice isn't already hot on something's tail
        //check all entities on this floor for possible targets
        shared_ptr<Floor> thisFloor = cyberspace.findFloorFromEntity(shared_from_this()); //find this floor on the map
        shared_ptr<Entity> possibleTarget = findTarget(thisFloor->entities); //find possible target from this floor's entities
        if (possibleTarget == nullptr) { //if no valid target was found:
            return NothingEvent(); //lie in wait
        } else { //if a valid target was found:
            following = possibleTarget; //attach to that target
            infoText += "black ice found a new toy!\n"; //TODO better text
            //continue on below
        }
    }
    //at this point in the code, the black ICE is definitively following a target

    //figure out precisely what we need to attack
    shared_ptr<Entity> attackTarget = nullptr;
    if (biType == BlackICEType::AntiPersonnel) { 
        //antiPersonnel ICE only attach to netrunners, so we can just attack what we're following
        attackTarget = following;
    } else if (biType == BlackICEType::AntiProgram) {
        //antiProgram black ICE could be following a netrunner or a program. 
        if (following->getEntityType() == EntityType::Program) { //if following a program:
            attackTarget = following; //attack what we're following
        } else if (following->getEntityType() == EntityType::Netrunner) { //if following a netrunner:
            //look through all entities in this floor, keep track of the enemy programs
            vector<shared_ptr<Entity>> programsOnNetrunner; //filled with values in the for loop
            vector<shared_ptr<Entity>> programsNotOnNetrunner; //filled with values in the for loop
            vector<shared_ptr<Entity>> entitiesOnThisFloor = cyberspace.findFloorFromEntity(shared_from_this())->entities;
            for (shared_ptr<Entity> thisEntity : entitiesOnThisFloor) {
                //if the entity is on the different team and is a program:
                if ((thisEntity->getTeam() != team) && (thisEntity->getEntityType() == EntityType::Program)) { 
                    //add to one of the lists, depending on whether it's attached to the netrunner we're following or not
                    if (thisEntity->getFollowing() == following) {programsOnNetrunner.push_back(thisEntity);} //this program is following our netrunner
                    else {programsNotOnNetrunner.push_back(thisEntity);} //this program is not connected to our netrunner
                }
            }
            if (!programsOnNetrunner.empty()) { //prioritize targeting programs attached to our netrunner, if they exist
                //attack random program attached to netrunner
            } else if (!programsNotOnNetrunner.empty()) { //if there aren't programs on the netrunner, but there are other programs:
                //un-attach from the netrunner, follow the first new program and attack it
                following = programsNotOnNetrunner[0]; //follow new program
                attackTarget = following; //attack it
                infoText += "changing focus to this program\n"; //TODO better text
            } else { //if there are no enemy programs at all in the floor
                //exit without attacking. print some info to the user, though
                infoText += "i'm so very hungry...waiting for food...\n"; //TODO better text
                return InfoEvent(shared_from_this(), infoText, nullptr);
            }
        }
    }
    int attackRoll = atk + d10(); //roll to attack!
    infoText += "black ice!! attacks!!\n"; //TODO better text
    return AttackEvent(shared_from_this(), infoText, nullptr, attackRoll, FaceoffType::Turn, attackTarget); //attack that fool

    //KNOWN BUGS:
    //if a black ICE fully kills its target, it will not attach to a new target until its next turn.
    //During this time, a smart program/netrunner can run away before the black ICE notices that it should be following them.
    //Typically not a problem for anti-program black ICE though, since they usually follow the netrunner instead of the individual programs
    //however, if the only programs they see aren't attached to the netrunner, they'll un-follow the netrunner and the runner can then escape...

    //Netrunners typically enter a new floor first, with their followers coming afterwards. This means they'll be found and followed first when
    //black ICE searches for a target. But if the netrunner can somehow get a friendly program down first, the black ICE will follow and attack it
    //instead of the runner. meaning the runner can pass by without a trace...

    //a couple edge-cases for the cunning netrunner to exploit, if they play their cards with extreme prudence. 
    //ACTUALLY NO: gonna make the black ice re-target immediately when their target dies
    //lol, lmao. TODO this once i get around to responding to events
}

//looks for a possible target among a list of entities (typically the list of entities on the same floor as this one)
//will only target entities on a different team than this black ICE
//returns the target if it finds one, returns "" if it doesn't find any valid targets
//antiPersonnel ICE will only search for Netrunner targets
//antiProgram ICE will target both Programs and Netrunners (to attack their programs) 
shared_ptr<Entity> BlackICE::findTarget(vector<shared_ptr<Entity>> entitiesHere) {
    //loop through all entities looking for a target
    for (shared_ptr<Entity> thisEntity : entitiesHere) { //loop through all entities on this floor
        if (thisEntity->getTeam() != team) { //if the entity isn't on the same team (might be a valid target):
            if (thisEntity->getEntityType() == EntityType::Netrunner) { //if the entity is personnel:
                //antiPersonnel want to attack netrunners, antiProgram follow them too. 
                return thisEntity;
            } else if (thisEntity->getEntityType() == EntityType::Program) { //if the entity is a program:
                if (biType == BlackICEType::AntiProgram) { //only consider as a target if this black ICE is anti-program
                    return thisEntity;
                }
            }
        }
    }
    //if no targets were found:
    return nullptr;
}