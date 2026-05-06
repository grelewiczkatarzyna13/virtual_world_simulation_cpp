#pragma once
#include "Animal.h"

//dziedziczenie po zwierzęciu
class Wolf : public Animal {
    public:
        Wolf(int x, int y, World *world); //nie pytamy o strength i initiative bo każdy wilk ma taką samą
        
        virtual char draw() override;

        //action and collision are default for animal

        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};