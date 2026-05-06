#include "PineBorsch.h"
#include "World.h"
#include <string>

PineBorsch::PineBorsch(int x, int y, World *world) : Plant(10, x, y, world) {

}

char PineBorsch::draw() {
    return 'X';
}

//kills when animal its it, same as belladonna
void PineBorsch::collision(Organism *attacker) {
    this->kill();
    attacker->kill();

    std::string msg = "";
    msg += attacker->getName();
    msg += " ate Pine Borsch and died.";
    this->world->addMess(msg);
}

//kills animals surrounding it
void PineBorsch::action() {
    int currentX = this->getX();
    int currentY = this->getY();

    //shifts for four directions
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    //checking fields surrounding borsch
    for(int i = 0; i < 4; i++) {
        int checkX = currentX + dx[i];
        int checkY = currentY + dy[i];

        //checking board limitations
        if(checkX >= 0 && checkX < world->getWidth() && checkY >= 0 && checkY < world->getHeight()) {
            Organism *neighbor = world->getOrganismfromPosition(checkX, checkY);

            //if animal is there it dies
            if(neighbor != nullptr && neighbor->isPlant() == false) {
                neighbor->kill();

                std::string msg = "Pine Borsch burned ";
                msg += neighbor->getName();
                msg += " to death!";
                this->world->addMess(msg);
            }
        }
    }
}

Organism *PineBorsch::createChild(int x, int y) {
    return new PineBorsch(x, y, this->world);
}

std::string PineBorsch::getName() {
    return "Pine Borsch";
}