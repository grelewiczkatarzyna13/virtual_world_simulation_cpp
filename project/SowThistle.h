#pragma once
#include "Plant.h"

class SowThistle : public Plant {
    public:
        SowThistle(int x, int y, World *world);

        virtual char draw() override;

        virtual void action() override;

        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};