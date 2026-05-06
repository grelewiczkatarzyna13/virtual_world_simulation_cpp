#pragma once
#include "Organism.h"

class Plant : public Organism {
    public:
        Plant(int strength, int x, int y, World *world); //initiative is 0 for every plant

        virtual void action() override;
        virtual void collision(Organism *other) override;
        virtual bool isPlant() override;
        
};