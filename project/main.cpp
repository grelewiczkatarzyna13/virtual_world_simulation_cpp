#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <conio.h>
#include "World.h"
#include "Wolf.h"
#include "Sheep.h"
#include "Fox.h"
#include "Turtle.h"
#include "Antelope.h"

#include "Grass.h"
#include "SowThistle.h"
#include "Guarana.h"
#include "Belladonna.h"
#include "PineBorsch.h"

#include "Human.h"

using namespace std;

int main() {
    srand(time(NULL)); //losowanie

    World wrd(20, 10);
    wrd.populateWorld();

    system("cls");
    while (true) {
        wrd.drawWorld();

        int key = _getch();
        int direction = -1;

        //world reset
        if(key == 32) {
            wrd.resetWorld();
            continue;
        }

        //special ability use
        if(key == 'p' || key == 'P') {
            wrd.setAblityTrigger(true);
            continue;
        }

        //game saving
        if (key == 's' || key =='S') {
            wrd.saveWorld();
            continue;
        }

        //game loading
        if (key == 'l' || key == 'L') {
            wrd.loadWorld();
            continue;
        }

        //sterowanie klawiszami
        if(key == 224) {
            key = _getch();

            if (key == 72) direction = 0; //up
            if (key == 80) direction = 1; //down
            if (key == 75) direction = 2; //left
            if (key == 77) direction = 3; //right
        }
        wrd.setHumanDirection(direction);

        wrd.makeTurn();
    }
    return 0;  
}