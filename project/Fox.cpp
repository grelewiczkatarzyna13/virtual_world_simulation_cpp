#include "Fox.h"
#include "World.h"
#include <string>

Fox::Fox(int x, int y, World *world) : Animal(3, 7, x, y, world) {
    
}

char Fox::draw() {
    return 'F';
}

//good smell
void Fox::action() {
    int direction = rand() % 4; //choosing direction, the same as other animals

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

    //checking if fox fits in the board
    if (newX >= 0 && newX < world->getWidth() && newY >=0 && newY < world->getHeight()) {
        Organism *other = world->getOrganismfromPosition(newX, newY);

        //is someone standing there? And is someone stronger than fox?
        if (other != nullptr && other->getStrength() > this->getStrength()) {
            return;
        }
        if (other != nullptr) {
            this->collision(other);
        } else {
            this->setPosition(newX, newY);
        }
    }
}

Organism *Fox::createChild(int x, int y) {
    return new Fox(x, y, this->world);
}

std::string Fox::getName() {
    return "Fox";
}