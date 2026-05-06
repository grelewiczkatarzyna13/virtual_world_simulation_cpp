#include "Antelope.h"
#include "World.h"
#include <cstdlib>
#include <string>

Antelope::Antelope(int x, int y, World *world) : Animal(4, 4, x, y, world) {

}

char Antelope::draw() {
    return 'A';
}

//moves by 2 fields
void Antelope::action() {
    int direction = rand() % 4;
    int newX = this->getX();
    int newY = this->getY();

    if(direction == 0) {
        newY = newY - 2; //going up
    } else if (direction == 1) {
        newX = newX + 2; //going right
    } else if (direction == 2) {
        newY = newY + 2; //going down
    } else if (direction == 3) {
        newX = newX - 2; //going left
    }

    //checking board limits
    if (newX >= 0 && newX < world->getWidth() && newY >= 0 && newY < world->getHeight()) {
        //checking if sth is already there
        Organism *other = world->getOrganismfromPosition(newX, newY);

        if (other != nullptr) {
            this->collision(other); //sth is standing
        } else {
            this->setPosition(newX, newY);
        }
    }
}

void Antelope::collision(Organism *other) {
    //ROZMNAŻANIE w przyszłości
    if(this->draw() == other->draw()) {
        Animal::collision(other);
        return;
    }

    //during the attack it has 50% chance to escape
    if(this->escapes()) {
        return; //no collision
    } else {
        Animal::collision(other); //fights like a normal animal
    }
}

bool Antelope::escapes() {
    int chance = rand() % 100;

    if(chance < 50) {
        int x = this->getX();
        int y = this->getY();

        //checking upper field
        if(y-1 >= 0 && world->getOrganismfromPosition(x, y-1) == nullptr) {
            this->setPosition(x, y-1);
            return true; //escape succeded
            this->world->addMess("Antelope escaped from a fight!");
        }
        //checking left field
        if(x-1 >= 0 && world->getOrganismfromPosition(x-1, y) == nullptr) {
            this->setPosition(x-1, y);
            return true;
            this->world->addMess("Antelope escaped from a fight!");
        }
        //checking down field
        if(y+1 < world->getHeight() && world->getOrganismfromPosition(x, y+1) == nullptr) {
            this->setPosition(x, y+1);
            return true;
            this->world->addMess("Antelope escaped from a fight!");
        }
        //checking right field
        if(x+1 < world->getWidth() && world->getOrganismfromPosition(x+1, y) == nullptr) {
            this->setPosition(x+1, y);
            return true;
            this->world->addMess("Antelope escaped from a fight!");
        }
       
    }
    return false;
}

Organism *Antelope::createChild(int x, int y) {
    return new Antelope(x, y, this->world);
}

std::string Antelope::getName() {
    return "Antelope";
}