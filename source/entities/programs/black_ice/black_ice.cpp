#include <string>
#include <vector>
#include <memory>
#include <cstdlib> //for rand()
using namespace std;

#include "black_ice.h"
#include "../program.h" 
#include "../../../dice.h"
#include "../../../map.h"

shared_ptr<Event> BlackICE::onTurn(Map& cyberspace) {
    string infoText = ""; //will be filled up with lines as things progress. maybe.

    if (following == nullptr) { //if the black ice isn't already hot on something's tail
        //check for possible targets
        shared_ptr<Entity> possibleTarget = findTarget(cyberspace); //find possible target entity 
        if (possibleTarget == nullptr) { //if no valid target was found:
            return make_shared<NothingEvent>(); //lie in wait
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
                attackTarget = programsOnNetrunner[rand() % programsOnNetrunner.size()];
            } else if (!programsNotOnNetrunner.empty()) { //if there aren't programs on the netrunner, but there are other programs:
                //un-attach from the netrunner, follow the first new program and attack it
                following = programsNotOnNetrunner[0]; //follow new program
                attackTarget = following; //attack it
                infoText += "changing focus to this program\n"; //TODO better text
            } else { //if there are no enemy programs at all in the floor
                //exit without attacking. print some info to the user, though
                infoText += "i'm so very hungry...waiting for food...\n"; //TODO better text
                return make_shared<InfoEvent>(shared_from_this(), infoText);
            }
        }
    }
    int attackRoll = atk + d10(); //roll to attack!
    infoText += "black ice!! attacks!!\n"; //TODO better text
    return make_shared<AttackEvent>(shared_from_this(), infoText, nullptr, attackRoll, FaceoffType::Turn, attackTarget); //attack that fool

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

//looks for a possible target on the floor that the black ICE is on
//will only target entities on a different team than this black ICE
//returns the target if it finds one, returns "" if it doesn't find any valid targets
//antiPersonnel ICE will only search for Netrunner targets
//antiProgram ICE will target both Programs and Netrunners (to attack their programs) 
shared_ptr<Entity> BlackICE::findTarget(Map& cyberspace) {
    shared_ptr<Floor> thisFloor = cyberspace.findFloorFromEntity(shared_from_this()); //find this floor on the map
    vector<shared_ptr<Entity>> entitiesHere = thisFloor->entities; //entities on this floor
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

shared_ptr<Event> BlackICE::respondToEvent(shared_ptr<Event> eventHappening) {
    //defending against incoming attack (or recognizing completed ambush):
    if (shared_ptr<AttackEvent> incAttack = dynamic_pointer_cast<AttackEvent>(eventHappening)) { //if someone is attacking:
        if (incAttack->target == shared_from_this()) { //if they're attacking US:
            int checkResult = d10(); //roll a d10. added to based on type of faceoff
            string infoText = ""; //changes based on type of faceoff
            //determine type of faceoff
            if (incAttack->foType == FaceoffType::Ambush) { //someone is ambushing us
                checkResult += spd; //add speed stat to check
                infoText = "defending against ambush! got a " + to_string(checkResult) + "\n"; //TODO better text
            } else if (incAttack->foType == FaceoffType::Turn) { //someone's attacking us normally on their turn
                checkResult += def; //add defense stat to check
                infoText = "defending against attack! got a " + to_string(checkResult) + "\n"; //TODO better text
            } else if (incAttack->foType == FaceoffType::Slide) { //a netrunner is trying to slide away
                checkResult += per; //add perception stat to check
                infoText = "trying to keep track of netrunner! got a " + to_string(checkResult) + "\n"; //TODO better text
            }
            //return an event for defending 
            return make_shared<DefendEvent>(shared_from_this(), infoText, nullptr, checkResult, incAttack); 
        } else if (incAttack->instigator == shared_from_this()) { //if WE are the one attacking someone:
            ambushing = false; //disable the ambushing flag
            //this allows us to ambush again next time something rolls up on this block
        }
    }
    
    //resolving finished faceoff:
    if (shared_ptr<DefendEvent> oppDefense = dynamic_pointer_cast<DefendEvent>(eventHappening)) { //if someone is defending:
        if (oppDefense->triggerEvent->instigator == shared_from_this()) { //if they're defending from US:
            if (oppDefense->checkValue >= oppDefense->triggerEvent->checkValue) { //if their defense was equal or better than our attack:
                //attack missed. tragic.
                return make_shared<InfoEvent>(shared_from_this(), "i missed...\n"); //TODO better text
            } else { //if our attack was better than their defense:
                return badStuff(oppDefense->instigator); //they suffer the effect of this black ICE
            }
        }
    }
    
    //if none of that happened, pass execution to superclass
    return Program::respondToEvent(eventHappening);
}

//ambush logic
shared_ptr<Event> BlackICE::respondToEntityMovingHere(shared_ptr<Entity> entityMovingHere, Map& cyberspace) {
    if (following == nullptr) { //only ambush when lying in wait and not actively hunting something
        if (ambushing == false) { //only ambush if not immediately ambushing anyone else right now 
            if (entityMovingHere->getTeam() != team) { //if they're on the enemy team:
                //if they're a netrunner (everyone attacks netrunners) or they're a program and this black ice is anti-program:
                if ((entityMovingHere->getEntityType() == EntityType::Netrunner) || 
                ((entityMovingHere->getEntityType() == EntityType::Program) && (biType == BlackICEType::AntiProgram))) { 
                    ambushing = true; //set ambushing flag, to be disabled after the ambush takes place
                    following = entityMovingHere; //attach to the thing we're ambushing
                    //figure out precisely what we need to attack
                    shared_ptr<Entity> attackTarget = nullptr; //will be changed by the following logic
                    if (biType == BlackICEType::AntiPersonnel) { //if anti-personnel:
                        attackTarget = entityMovingHere; //attack what came here. has to be a netrunner if we ambushed it. 
                    } else if (biType == BlackICEType::AntiProgram) { //if anti-program:
                        if (entityMovingHere->getEntityType() == EntityType::Program) { //if we're ambushing a program:
                            attackTarget = entityMovingHere; //attack the program we're ambushing
                        } else if (entityMovingHere->getEntityType() == EntityType::Netrunner) { //if we're ambushing a netrunner:
                            //find all programs attached to the netrunner, attack one at random. 
                            //look through all entities on this floor
                            vector<shared_ptr<Entity>> entitiesOnThisFloor = cyberspace.findFloorFromEntity(shared_from_this())->entities;
                            vector<shared_ptr<Entity>> programsOnNetrunner; //fills with values in the for loop
                            for (shared_ptr<Entity> thisEntity : entitiesOnThisFloor) { //for each entity on this floor:
                                if ((thisEntity->getTeam() != team) //if the entity is on a different team...
                                && (thisEntity->getEntityType() == EntityType::Program) //and is a program...
                                && (thisEntity->getFollowing() == entityMovingHere)) { //and is following the netrunner we're ambushing...
                                    programsOnNetrunner.push_back(thisEntity); //add to the list of possible targets
                                }
                            }
                            //now, programsOnNetrunner is full of all the programs currently following the netrunner
                            if (!programsOnNetrunner.empty()) { //if the netrunner has programs to attack:
                                //attack random program attached to netrunner
                                attackTarget = programsOnNetrunner[rand() % programsOnNetrunner.size()];
                            } else { //if there are no programs on the netrunner to attack:
                                return make_shared<InfoEvent>(shared_from_this(), "black ICE tries to ambush, but there are no programs!\n");
                            }
                        } //we wouldn't ambush something that's neither netrunner nor program, so one of those if statements always executes
                    } //black ICE must be either antipersonnel or antiprogram, so one of those if statements always executes
                    //attackTarget should have a non-null value now

                    string infoText = "get ambushed, nerd!\n";
                    int ambushRoll = spd + d10(); //roll speed to ambush!
                    //return the attackEvent
                    return make_shared<AttackEvent>(shared_from_this(), infoText, nullptr, ambushRoll, FaceoffType::Ambush, attackTarget); 
                }
            }
        }
    }
    
    //if the above conditions were not met, no ambush takes place
    return make_shared<NothingEvent>();
}