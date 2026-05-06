#include "Turtle.h"
#include "World.h"
#include <cstdlib>
#include <string>

Turtle::Turtle(int x, int y, World *world) : Animal(2, 1, x, y, world) {

}

char Turtle::draw() {
    return 'T';
}

void Turtle::action() {
    int chance = rand() % 100;

    if (chance < 75) {
        return; //does nothing 
    } else 
        Animal::action(); //else, act like a normal animal
}

bool Turtle::hasDeflectedAttack(Organism *attacker) {
    if (attacker->getStrength() < 5) {
        return true;  //then turtle deflects attack

        std::string msg = "Turtle deflected attack from ";
        msg += attacker->getName();
        msg += "!";
        this->world->addMess(msg);

    } else 
        return false;
}

Organism *Turtle::createChild(int x, int y) {
    return new Turtle(x, y, this->world);
}

std::string Turtle::getName() {
    return "Turtle";
}
