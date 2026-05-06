#include "Sheep.h"
#include <string>

Sheep::Sheep(int x, int y, World *world) : Animal(4, 4, x, y, world) {
    //empty, everything from default
}

char Sheep::draw() {
    return 'S';
}

Organism *Sheep::createChild(int x, int y) {
    return new Sheep(x, y, this->world);
}

std::string Sheep::getName() {
    return "Sheep";
}