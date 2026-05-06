#include "Plant.h"
#include "World.h"
#include <string>

Plant::Plant(int strength, int x, int y, World *world) : Organism(strength, 0, x, y, world) {

}

void Plant::action() {
    if (this->getBreedingCooldown() > 0) {
        return;
    }

    //5% chance of sawing
    int chance = rand() % 100;
    if(chance < 5) {
        int currentX = this->getX();
        int currentY = this->getY();

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        for (int i = 0; i < 4; i++) {
            int checkX = currentX + dx[i];
            int checkY = currentY + dy[i];

            if (checkX >= 0 && checkX < world->getWidth() && checkY >= 0 && checkY < world->getHeight()) {
                //if empty field then plants are sawing
                if (world->getOrganismfromPosition(checkX, checkY) == nullptr) {
                    Organism *baby = this->createChild(checkX, checkY);

                    baby->setBreedingCooldown(10);
                    this->setBreedingCooldown(10);

                    world->addOrganism(baby);

                    std::string msg = "";
                    msg += this->getName();
                    msg += " spread to a new field.";
                    world->addMess(msg);

                    break;
                }
            }
        }
    }
}

void Plant::collision(Organism *other) {
    //they don't attack

    std::string msg = other->getName();
    msg += " ate ";
    msg += this->getName();
    this->world->addMess(msg);
}

bool Plant::isPlant() {
    return true;
}
