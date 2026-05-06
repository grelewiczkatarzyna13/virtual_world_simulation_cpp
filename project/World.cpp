#include "World.h"
#include "Organism.h"
#include <iostream>
#include <vector>
#include <windows.h>
#include <cstdlib>
#include <string>
#include <fstream>
using namespace std;

#include "Wolf.h"
#include "Sheep.h"
#include "Fox.h"
#include "Turtle.h"
#include "Antelope.h"

#include "Grass.h"
#include "SowThistle.h"
#include "Guarana.h"
#include "Belladonna.h"
#include "PineBorsch.h"

#include "Human.h"

World::World(int width, int height) {
    this->width = width;
    this->height = height;

    //cursor settings
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(out, &cursorInfo);
}

int World::getWidth() {
    return width;
}
int World::getHeight() {
    return height;
}

void World::addOrganism(Organism *organism) {
    organisms.push_back(organism);
}

//============ADDING ORGANISMS===============
void World::populateWorld() {
    this->addOrganism(new Wolf(5, 5, this));
    this->addOrganism(new Wolf(15, 1, this));
    
    this->addOrganism(new Sheep(5, 6, this));
    this->addOrganism(new Sheep(10, 9, this));
    this->addOrganism(new Sheep(15, 8, this));

    this->addOrganism(new Fox(2, 2, this));
    this->addOrganism(new Fox(2, 5, this));

    this->addOrganism(new Turtle(3, 5, this));
    this->addOrganism(new Turtle(17, 6, this));
    
    this->addOrganism(new Antelope(12, 2, this));

    this->addOrganism(new Grass(10, 8, this));
    this->addOrganism(new SowThistle(14, 7, this));
    this->addOrganism(new Guarana(5, 8, this));
    this->addOrganism(new Belladonna(18, 7, this));
    this->addOrganism(new PineBorsch(4, 8, this));

    this->addOrganism(new Human(10, 5, this));
}

Organism *World::getOrganismfromPosition(int x, int y) {
    for (int i = 0; i < organisms.size(); i++) {
        if(organisms[i]->getIsDead() == true) {
            continue;
        }

        if(organisms[i]->getX() == x && organisms[i]->getY() == y) {
            return organisms[i];
        }
    }
    return nullptr; //there is no organism in there 
}

void World::drawWorld() {
    system("cls");

    cout << "Author: Katarzyna Grelewicz, s208236" << endl;
    cout << "SPACE - game reset | 'P' - Human superpower"  << endl;
    cout << "'S' - saving game to file | 'L' - loading game from file" << endl <<endl;

    //height loop
    for(int y = 0; y < height; y++) {
        //width loop
        for(int x = 0; x < width; x++) {
            Organism *org = getOrganismfromPosition(x, y);

            if (org != nullptr) {
                cout << org->draw();
            } else {
                cout << "_";
            }
        }
        cout << endl;
    }

    //commentator
    cout << "\n-------TEXT BOX-------"<< endl;

    for (int i = (int)eventMess.size() - 1; i >= 0; i--) {
        cout << eventMess[i] << endl;
    }
    cout << "----------------------" << endl;
}

void World::makeTurn() {
    //new born organism will have to wait to make a move
    int currentOrganismsCount = organisms.size();

    for (int i = 0; i < currentOrganismsCount; i++) {
        if(organisms[i]->getIsDead() == true) {
            continue;
        } 
        
        if(organisms[i]->getBreedingCooldown() > 0) {
            organisms[i]->setBreedingCooldown(organisms[i]->getBreedingCooldown() - 1 );
        } else 
            organisms[i]->action();
    }

    for(int i = 0; i< organisms.size(); i++) {
        if (organisms[i]->getIsDead() == true) {
            delete organisms[i];

            organisms.erase(organisms.begin() + i);
            i--; 
        }
    }
}

void World::addMess(std::string message) {
    eventMess.push_back(message); //new line of comments 

    if(eventMess.size() > 10) {
        eventMess.erase(eventMess.begin());
    }
}

// human movement controll
void World::setHumanDirection(int dir) {
    this->humanDirection = dir;
}
int World::getHumanDirection() {
    return this->humanDirection;
}

void World::resetWorld() {
    //free memory
    for(int i = 0; i < organisms.size(); i++) {
        delete organisms[i];
    }

    organisms.clear();
    eventMess.clear();

    addMess("WORLD RESTART");
    this->populateWorld();
}

void World::setAblityTrigger(bool state) {
    this->abilityTrigger = state;
}
bool World::getAbilityTrigger() {
    return this->abilityTrigger;
}

//-------------saving and loading from file logic -----------------------------------
void World::saveWorld() {
    std::ofstream file("saveGame.txt");

    //saving board parameters
    file << width << " " << height << std::endl;

    //each organism in seperate line
    for(int i = 0; i < organisms.size(); i++) {
        file << organisms[i]->toSaveString() << std::endl;
    }
    file.close();
    this->addMess("Game has been saved to the file.");
}

void World::loadWorld() {
    std::ifstream file("saveGame.txt"); //open file

    if(!file.is_open()) {
        this->addMess("No file with saved state!");
        return;
    }

    //cleaning the board
    for(int i = 0; i < organisms.size(); i++) {
        delete organisms[i];
    }
    organisms.clear();
    eventMess.clear();

    //loading board info and organisms
    file >> this->width >> this->height;

    char type;
    int x, y, str, cooldown;

    while(file >> type >> x >> y >> str >> cooldown) {
        Organism *org = nullptr;

        //recognizing organisms
        if(type == 'H') {
            Human *human = new Human(x, y, this);
            int abilityDuration, abilityCooldown;
            file >> abilityDuration >> abilityCooldown;
            human->setAbilityStates(abilityDuration, abilityCooldown);
            org = human;
        }
        else if (type == 'A') org = new Antelope(x, y, this);
        else if (type == 'b') org = new Belladonna(x, y, this);
        else if (type == 'F') org = new Fox(x, y, this);
        else if (type == '#') org = new Grass(x, y, this);
        else if (type == 'g') org = new Guarana(x, y, this);
        else if (type == 'X') org = new PineBorsch(x, y, this);
        else if (type == 'S') org = new Sheep(x, y, this);
        else if (type == '&') org = new SowThistle(x, y, this);
        else if (type == 'T') org = new Turtle(x, y, this);
        else if (type == 'W') org = new Wolf(x, y, this);

        //after creating organism we give it its previous strength and put on the board
        if(org != nullptr) {
            org->setStrength(str);
            org->setBreedingCooldown(cooldown);
            this->addOrganism(org);
        }
    }
    file.close();
    this->addMess("Game has been loaded!");
}