#pragma once
#include "Animal.h"

class Turtle : public Animal {
    public:
        Turtle(int x, int y, World *world);

        virtual char draw() override;

        virtual void action() override; //moves differentluy, it is lazy

        virtual bool hasDeflectedAttack(Organism *attacker) override;
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;
};