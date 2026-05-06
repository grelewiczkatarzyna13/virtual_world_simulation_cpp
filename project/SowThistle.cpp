#include "SowThistle.h"
#include <string>

SowThistle::SowThistle(int x, int y, World *world) : Plant(0, x, y, world) {

}

char SowThistle::draw() {
    return '&';
}

void SowThistle::action() {
    //performs 3 attempts at spreading in each turn
    for(int i = 0; i < 3; i++) {
        Plant::action();
    }
}

Organism *SowThistle::createChild(int x, int y) {
    return new SowThistle(x, y, this->world);
}

std::string SowThistle::getName() {
    return "Sow Thistle";
}