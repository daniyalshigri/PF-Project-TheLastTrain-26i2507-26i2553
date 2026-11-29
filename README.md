# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

Project Members : Muhammad Daniyal (26i_2507), Saad Arshad (26i_2553)

# Overview.
The Last Train is text based rescue game written in c++17. The player explores a five floor building , rescue a traded passenger , secure a cat, findes three clue digits to open a cabinet for the train key, and boards the train at floor 5 , room 2 , before energy or time runs out.

# Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

# Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

# RUN
for linux / macOS
```bash
./last_train
```
Windows(Powershell):
```powershell
.\last_train.exe
```

The game first asks for floor and room , then reads commands:

Command:
- "move" between floors and  rooms
- "inspect" search the room for clue digits
- "collect" collect items by its symbols
- "use" Use an item(medical kit, cat carrier, fuse)
- "unlock" opens the cabinet Floor 5 , room 1 using code.
- "save/load" write or reads the 'out/savegame.txt'
- 'quit' Leaves the game

The game ends when the mission is won, or when energy or time reaches 0. A summary report is written to `out/game_summary.txt`.

# Determinism Verification
The same input file always produces the same output. To check it,we can run the winning input twice and can compare.

# The result we got:

```
PS D:\FAST NUCES ISB\GitHub\PF-Project-TheLastTrain-26i2507-26i2553> Get-Content data\test-full-win.txt | .\last_train.exe > out\det1.txt
>> Get-Content data\test-full-win.txt | .\last_train.exe > out\det2.txt
>> fc.exe out\det1.txt out\det2.txt
Comparing files OUT\det1.txt and OUT\DET2.TXT
FC: no differences encountered
```

## To verify determinism

```powershell
Get-Content data\test-full-win.txt | .\last_train.exe > out\det1.txt
Get-Content data\test-full-win.txt | .\last_train.exe > out\det2.txt
fc.exe out\det1.txt out\det2.txt
```

## Test Inputs (data/)
- building.txt: contains the building map (rooms, items and connectors).
- initial-state.txt: contains starting energy, time and score.
- test-full-win.txt: a complete winning run (victory).
- test_lose.txt: moves back and forth until time runs out (defeat).
- test_save.txt: collects an item, saves, collects another, then loads.

## Sample Outputs (out/)
- final_win.txt, final_lose.txt,final_save.txt : console output of the three test runs.
- game_summary.txt: summary report of the last finished game (victory when the win test is run last).
- savegame.txt: saved game state written by the 'save' command.
- det1.txt, det2.txt: two runs of the winning input, used to verify determinism.

## RESULTS
- Victory: the passenger is rescued (Medical Kit used at Floor 4, Room 1), the cat is secured (Cat Carrier used at Floor 3, Room 3), the train key is taken from the cabinet, and the player is at Floor 5, Room 2.
- Cabinet code: 427, built from clue digits 4, 2 and 7 (found with 'inspect').
- Emergency Access Card : collecting it grants 3 emergency trips on Lift 2.
- Pickups: Energy Packs, the Emergency Toolkit and the -Observation Token apply their bonus immediately when collected (they are not kept in the inventory).
- Doors:locked doors need the Master Key.
- Input:the game reads commands from standard input; when the input ends, the game stops.

## Save File Format
- out/savegame.txt: stores one value per line, in this order: floor, room, energy, time, score, emergency trips, inventory count, the inventory items, the 16 objective flags, and then for each room its item count followed by its items.
- 'load' checks every value (ranges and counts) before accepting the file.