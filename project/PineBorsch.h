#pragma once
#include "Plant.h"

class PineBorsch : public Plant {
    public:
        PineBorsch(int x, int y, World *world);
        virtual char draw() override;

        virtual void action() override; //Kills every animal in its immediate neighborhood

        virtual void collision(Organism *other) override; //kils when animal its it

        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override; 
};