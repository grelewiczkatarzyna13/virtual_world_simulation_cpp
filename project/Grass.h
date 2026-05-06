#pragma once
#include "Plant.h"

class Grass : public Plant {
    public:
        Grass(int x, int y, World *world);
        virtual char draw() override;
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};