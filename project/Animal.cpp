#include "Animal.h"
#include "World.h"
#include <cstdlib>
#include <string>
#include <iostream>

//constructor
Animal::Animal(int strength, int initiative, int x, int y, World *world) 
: Organism(strength, initiative, x, y, world) {
    //from the base Organism constructor
}

void Animal::action() {

    int direction = rand() % 4; // 0-top, 1-right, 2-down, 3-left

    int newX = this->getX();
    int newY = this->getY();

    if(direction == 0) {
        newY = newY - 1; //going up
    } else if (direction == 1) {
        newX = newX + 1; //going right
    } else if (direction == 2) {
        newY = newY + 1; //going down
    } else if (direction == 3) {
        newX = newX - 1; //going left
    }

    //checking board limits
    if (newX >= 0 && newX < world->getWidth() && newY >= 0 && newY < world->getHeight()) {
        //checking if sth is already there
        Organism *other = world->getOrganismfromPosition(newX, newY);

        if (other != nullptr) {
            this->collision(other);
        } else {
            this->setPosition(newX, newY);
        }
    }
}

void Animal::collision(Organism *other) {

    //breeding of animals
    if(this->draw() == other->draw()) {
        if (this->getBreedingCooldown() == 0 && other->getBreedingCooldown() == 0) {
            int currentX = this->getX();
            int currentY = this->getY();

            //directions to check in
            int dx[] = {0, 0, -1, 1};
            int dy[] = {-1, 1, 0, 0};

            for(int i = 0; i < 4; i++) {
                int checkX = currentX + dx[i];
                int checkY = currentY + dy[i];

                //map limitations
                if(checkX >= 0 && checkX < world->getWidth() && checkY >= 0 && checkY < world->getHeight()) {
                    //is this field empty?
                    if(world->getOrganismfromPosition(checkX, checkY) == nullptr) {
                        Organism *baby = this->createChild(checkX, checkY);

                        //raport message
                        std::string msg = "New organism: ";
                        msg += this->getName();
                        msg += " was born";
                        this->world->addMess(msg);


                        baby->setBreedingCooldown(5);
                        this->setBreedingCooldown(5);
                        other->setBreedingCooldown(5);

                        world->addOrganism(baby);
                        break;
                    }
                }
            }
        }

    } else {
        //checking if the victim can deflect our attack (turtle)
        if(other->hasDeflectedAttack(this)) {
            //nothing happens
            std::string msg ="";
            msg += other->getName();
            msg += " has deflected attack from ";
            msg += this->getName();
            this->world->addMess(msg);
        }
        //checking if the victim can escape attack (antelope)
        else if (other->escapes()) {
            this->setPosition(other->getX(), other->getY()); //antelope escaped so we are going on its position
        }

        //stronger one wins
        //if equal, attacker is winning 
        else if(this->getStrength() >= other->getStrength()) {

            if(other->isPlant()) {
                other->collision(this); //message animal ate plant
            } else {
                //message: animal kill animall
                std::string msg = "Attacker: ";
                msg += this->getName();
                msg += " killed ";
                msg += other->getName();
                this->world->addMess(msg);
            }

            other->kill();
            this->setPosition(other->getX(), other->getY());

        } else {
            if(other->isPlant()) {
                other->collision(this);
            } else {
                std::string msg ="Victim of the attack: ";
                msg += other->getName();
                msg += " killed ";
                msg += this->getName();
                world->addMess(msg);
            }

            this->kill();
        }
    }
}