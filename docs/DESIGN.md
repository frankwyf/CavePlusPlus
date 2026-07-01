# CavePlusPlus Technical Documentation

## Overview
CavePlusPlus is a terminal-based cave adventure game engine demonstrating:
- Command Pattern for extensible user input
- Polymorphism for diverse game entities
- Deep Copy via copy constructors
- BFS Algorithm for chain explosion
- RAII via smart pointers

## Class Hierarchy
``nThing (abstract)
  Rock [is_blocking=true]
  Coin
  Mushroom
  Bomb [is_explosive=true]
  PlayerMarker (internal)

Location - owns vector<unique_ptr<Thing>>
Cave - owns vector<Location> + Player
Command (abstract)
  MoveCommand / PlaceCommand / ThrowCommand / ExplodeCommand
``n
## Explosion Algorithm (BFS)
1. Seed: check player location + 4 adjacent cells for bombs
2. Propagate: each detonated bomb triggers adjacent bombs via queue
3. Destroy: clear all items at exploded locations
4. Preserve player if at an exploded location
