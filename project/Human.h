#pragma once
#include "Animal.h"

class Human : public Animal {
    private:
        int abilityDuration;
        int abilityCooldown; //if 0 then it is ready to use
    public:
        Human (int x, int y, World *world);

        virtual char draw() override;
        virtual std::string getName() override;

        virtual void action() override; //to control by arrows

        virtual Organism *createChild(int x, int y) override;

        void usePurification();
        
        virtual std::string toSaveString() override;
        void setAbilityStates(int duration, int cooldown);
};