#include "Organism.h"
#include "World.h"
#include <string>

// Implementation of the constructor
Organism::Organism(int strength, int initiatve, int x, int y, World *world) {
    this->strength = strength;
    this->initiative = initiatve;
    this->x = x;
    this->y = y;
    this->world = world;
    this->isDead = false;
    this->breedingCooldown = 0;
}

int Organism::getX() {
    return x;
}

int Organism::getY() {
    return y;
}

void Organism::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

int Organism::getStrength() {
    return strength;
}

int Organism::getInitiative() {
    return initiative;
}

void Organism::kill() {
    isDead = true;
}
bool Organism::getIsDead() {
    return isDead;
}

bool Organism::hasDeflectedAttack(Organism *attacker) {
    return false;  //by default no one deflects, just turtle
}

bool Organism::escapes() {
    return false;   //just antylope escapes
}

void Organism::setStrength(int newStrength) {
    this->strength = newStrength;
}

bool Organism::isPlant() {
    return false;
}

Organism *Organism::createChild(int x, int y) {
    return nullptr;
}

int Organism::getBreedingCooldown() {
    return breedingCooldown;
}
void Organism::setBreedingCooldown(int cd) {
    this->breedingCooldown = cd;
}

std::string Organism::getName() {
    return "Unknown organism";
}

//saving the world parameters
std::string Organism::toSaveString() {
    std::string str = "";
    str += this->draw();
    str += " " + std::to_string(this->getX());
    str += " " + std::to_string(this->getY());
    str += " " + std::to_string(this->getStrength());
    str += " " + std::to_string(this->getBreedingCooldown());
    return str;
}

Organism::~Organism() {}