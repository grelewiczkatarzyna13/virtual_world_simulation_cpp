# Virtual World Simulation

This repository contains a C++ implementation of a turn-based ecosystem simulation. It was created as a university project for the **Object-Oriented Programming (OOP)** course. 

The project simulates a 2D grid world inhabited by various species of animals and plants. Each organism has its own specific traits (strength, initiative) and unique behaviors. They interact with each other in a fight for survival and dominance.

## Features
- **Turn-based System:** Organisms act based on their initiative (highest initiative moves first).
- **Complex Interactions:** Animals can move, mate, and fight. Plants can spread.
- **Unique Behaviors:** Different species have distinct mechanics (e.g., escaping from stronger predators, reflecting attacks, spreading seeds).
- **2D Grid Map:** The ecosystem is visualized on a two-dimensional board.

## OOP Concepts Demonstrated
This project is heavily focused on Object-Oriented Programming principles:
- **Inheritance:** A base `Organism` class extended by `Animal` and `Plant` classes, which are further extended by specific species (e.g., `Wolf`, `Sheep`, `Grass`).
- **Polymorphism:** Virtual methods like `action()` and `collision()` are overridden by specific species to define their unique behaviors.
- **Encapsulation:** Proper separation of logic and hiding internal states of objects.

## Technologies
- **Language:** C++
- **Environment:** Console application

## How to run

To compile and run the simulation, use the following commands in your terminal:

1. Compile the source code:
   ```bash
   g++ main.cpp -o virtual_world.exe