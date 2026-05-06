#include "Wolf.h"
#include <string>

//constructor
Wolf::Wolf(int x, int y, World *world) : Animal(9, 5, x, y, world) {
    //taken from the base constructor
}

char Wolf::draw() {
    return 'W';
}

Organism *Wolf::createChild(int x, int y) {
    return new Wolf(x, y, this->world);
}

std::string Wolf::getName() {
    return "Wolf";
}