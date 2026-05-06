#pragma once
#include <iostream>

class World; 

class Organism {
    //just being seen by animals and plants
    protected:
        int strength;
        int initiative; //who goes first, higher initiative goes first
        int x, y;
        World *world;
        bool isDead;
        int breedingCooldown;

    public:
        Organism(int strength, int initiative, int x, int y, World *world);
        
        virtual void action() = 0;
        virtual void collision(Organism *other) = 0;
        virtual char draw() = 0;

        int getX();
        int getY();
        void setPosition(int newX, int newY);

        int getStrength();
        int getInitiative();

        void kill();
        bool getIsDead();

        virtual bool hasDeflectedAttack(Organism *attacker); //czy odbił, used in turtle

        virtual bool escapes(); //used for antylope

        void setStrength(int newstrength); //animal is stronger after eating guarana

        virtual bool isPlant();

        virtual Organism *createChild(int x, int y); //used for breeding of animals

        int getBreedingCooldown();
        void setBreedingCooldown(int cd);

        virtual std::string getName();

        virtual std::string toSaveString();

        //when organism dies, it should be removed from the world
        virtual ~Organism();
};