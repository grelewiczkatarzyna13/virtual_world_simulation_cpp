#pragma once
#include "Animal.h"

class Sheep : public Animal {
    public:
        Sheep(int x, int y, World *world);

        virtual char draw() override;
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};