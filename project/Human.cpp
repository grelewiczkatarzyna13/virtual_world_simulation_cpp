#include "Human.h"
#include "World.h"

Human::Human(int x, int y, World *world) : Animal(5, 4, x, y, world) {
    this->abilityCooldown = 0;
    this->abilityDuration = 0;
}

char Human::draw() {
    return 'H';
}

std::string Human::getName() {
    return "Human";
}

//no breeding
Organism *Human::createChild(int x, int y) {
    return nullptr;
}

//movement
void Human::action() {
    //when human press P 
    if (world->getAbilityTrigger() == true) {
        this->usePurification();
        world->setAblityTrigger(false);
    }

    int dir = world->getHumanDirection();

    int newX = this->getX();
    int newY = this->getY();

    if (dir == 0) newY--;
    else if (dir == 1) newY++;
    else if (dir == 2) newX--;
    else if (dir == 3) newX++;
    else return;  //stands in one place if different key

    //board limitations
    if (newX >= 0 && newX < world->getWidth() && newY >= 0 && newY < world->getHeight()) {
        Organism *other = world->getOrganismfromPosition(newX, newY);

        if (other != nullptr) {
            this->collision(other);
        } else {
            this->setPosition(newX, newY);
        }
    }

    //purification logic ----------------
    if(abilityDuration > 0) {
        world->addMess("Purification is active! Rounds left: " + std::to_string(abilityDuration));

        int currentX = this->getX();
        int currentY = this->getY();

        //checking 8 adjacent fields
        for(int dx = -1; dx <= 1; dx++) {
            for(int dy = -1; dy <= 1; dy++) {
                if(dx == 0 && dy == 0) continue; //do not kill yourself

                int checkX = currentX + dx;
                int checkY = currentY + dy;

                if (checkX >= 0 && checkX < world->getWidth() && checkY >= 0 && checkY < world->getHeight()) {
                    Organism *target = world->getOrganismfromPosition(checkX, checkY);

                    if (target != nullptr) {
                        world->addMess("purification destroyed: " + target->getName());
                        target->kill();
                    }
                }
            }
        }
        abilityDuration--;

        if (abilityDuration == 0) {
            abilityCooldown = 5;
            world->addMess("Purification ended. Cooldown for 5 rounds.");
        }
    }
    else if (abilityCooldown > 0) {
        abilityCooldown--;
        if(abilityCooldown == 0) {
            world->addMess("Purification is ready to use again.");
        }
    }
}

void Human::usePurification() {
    if(abilityDuration > 0) {
        world->addMess("Purification is already active!");
    }
    else if (abilityCooldown > 0) {
        world->addMess("Ability on cooldown! Wait " + std::to_string(abilityCooldown) + " more turns.");
        return;
    } else {
        this->abilityDuration = 5;
    }
}

//saving properties
std::string Human::toSaveString() {
    return Organism::toSaveString() + " " + std::to_string(abilityDuration) + " " + std::to_string(abilityCooldown);
}

void Human::setAbilityStates(int duration, int cooldown) {
    this->abilityDuration = duration;
    this->abilityCooldown = cooldown;
}