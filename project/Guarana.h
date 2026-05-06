#pragma once
#include "Plant.h"

class Guarana : public Plant {
    public:
        Guarana(int x, int y, World *world);

        virtual char draw() override;

        virtual void collision(Organism *other) override;
       
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};
