#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <fstream>

class Organism;

class World {
    private:
        int width;
        int height;

        std::vector<Organism*> organisms;
        std::vector<std::string> eventMess;

        int humanDirection;
        bool abilityTrigger;

    public:
        void resetWorld();
        void populateWorld();
        //constructor
        World(int width, int height);
        void makeTurn();
        void drawWorld();
        void addOrganism(Organism *organism);

        //checking if there is any organism on given position
        Organism* getOrganismfromPosition(int x, int y);

        int getWidth();
        int getHeight();

        void addMess(std::string message);

        void setHumanDirection(int dir);
        int getHumanDirection();

        void setAblityTrigger(bool state);
        bool getAbilityTrigger();

        void saveWorld();
        void loadWorld();
};