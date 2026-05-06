#include "Guarana.h"
#include "World.h"
#include <string>

Guarana::Guarana(int x, int y, World *world) : Plant(0, x, y, world) {

}

char Guarana::draw() {
    return 'g';
}

void Guarana::collision(Organism *other) {
    // Strength of the animal which ate guarana is permanently increased by 3 
    int currentStrength = other->getStrength();
    other->setStrength(currentStrength + 3);

    std::string msg = "";
    msg += other->getName();
    msg += " ate Guarana and gained +3 strength!";
    this->world->addMess(msg);
}

Organism *Guarana::createChild(int x, int y) {
    return new Guarana(x, y, this->world);
}

std::string Guarana::getName() {
    return "Guarana";
}