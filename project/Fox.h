#pragma once
#include "Animal.h"

class Fox : public Animal {
    public:
        Fox(int x, int y, World *world);

        virtual char draw() override; //different letters on the board

        virtual void action() override; //good smell
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};