#include "Grass.h"
#include <string>

Grass::Grass(int x, int y, World *world) : Plant(0, x, y, world) {

}

char Grass::draw() {
    return '#';
}

Organism *Grass::createChild(int x, int y) {
    return new Grass(x, y, this->world);
}

std::string Grass::getName() {
    return "Grass";
}