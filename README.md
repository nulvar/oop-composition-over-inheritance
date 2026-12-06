# Assignment: Composition over Inheritance (C++)

- **Student Name:** Ho Quoc Huy
- **Student ID:** 25120335
- **Language:** C++17 (`g++`)

## Project Structure
- `part2_examples/game_inheritance.cpp` – Game character system using Inheritance
- `part2_examples/game_composition.cpp` – Game character system using Composition (Strategy)
- `part3_refactoring/fragile_base_class.cpp` – Fragile Base Class Problem (FAIL) & Composition Wrapper Refactoring (PASS)
- `diagrams/` – UML Class Diagrams

## How to Build and Run
Run from the repository root directory:

### Part 2 – Inheritance
g++ -std=c++17 -Wall -Wextra part2_examples/game_inheritance.cpp -o game_inheritance.exe
.\game_inheritance.exe

### Part 2 – Composition
g++ -std=c++17 -Wall -Wextra part2_examples/game_composition.cpp -o game_composition.exe
.\game_composition.exe

### Part 3 – Fragile Base Class & Refactoring
g++ -std=c++17 -Wall -Wextra part3_refactoring/fragile_base_class.cpp -o fragile_base_class.exe
.\fragile_base_class.exe