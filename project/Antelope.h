#pragma once
#include "Animal.h"

class Antelope : public Animal {
    public:
        Antelope(int x, int y, World *world);
        
        virtual char draw() override;
        virtual void action() override; //moves by 2 fields
        virtual void collision(Organism *other) override; //escapes from fight that was started by itself
        virtual bool escapes() override; //escapes from fight that was started by sth else
        virtual Organism *createChild(int x, int y) override;
        virtual std::string getName() override;

};