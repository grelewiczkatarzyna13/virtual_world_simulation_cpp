#include "Belladonna.h"
#include "World.h"
#include <string>

Belladonna::Belladonna(int x, int y, World *world) : Plant(99, x, y, world) {

}

char Belladonna::draw() {
    return 'b';
}

void Belladonna::collision(Organism *attacker) {
    this->kill();
    attacker->kill();

    std::string msg = "";
    msg += attacker->getName();
    msg += " ate Belladonna and died!";
    this->world->addMess(msg);
}

Organism *Belladonna::createChild(int x, int y) {
    return new Belladonna(x, y, this->world);
}

std::string Belladonna::getName() {
    return "Belladonna";
}