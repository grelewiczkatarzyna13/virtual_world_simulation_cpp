#pragma once 
#include "Plant.h"

class Belladonna : public Plant {
    public:
        Belladonna(int x, int y, World *world);
        virtual char draw() override;
        virtual void collision(Organism *other) override; //kills every animal who eats it
        
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};