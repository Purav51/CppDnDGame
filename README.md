
# CppDnDGame

A text-based RPG developed in C++ that brings tabletop-inspired role-playing mechanics to the terminal.

CppDnDGame is a small, choice-driven dungeon adventure inspired by **Dungeons & Dragons** and RPGs such as **Baldur's Gate 3**. Players create their own character, allocate attributes, roll dice to overcome challenges, and make decisions that influence their journey through an ancient dungeon.

The game features three levels, each presenting different encounters, challenges, and opportunities for players to approach situations in their own way.

## Gameplay Showcase

<!-- Add your gameplay video or GIF here -->

**Gameplay Demo:** [Watch the gameplay demonstration]<img width="2558" height="1438" alt="Demo_Video (1)" src="https://github.com/user-attachments/assets/109e7b9e-bdc3-4503-a10e-37a9c0cf3e1f" />


## Features

- **Character Creation:** Create your character and allocate 2 attribute points across three primary attributes: Strength, Intelligence, and Dexterity.
- **Attribute Checks:** Character attributes influence the outcome of specific encounters and challenges throughout the dungeon.
- **D20 Dice System:** Roll a virtual 20-sided die to determine the success or failure of certain actions.
- **Choice-Driven Gameplay:** Make decisions that influence subsequent encounters, dialogue, and gameplay scenarios.
- **Three-Level Dungeon:** Explore an ancient dungeon spread across three levels, each featuring unique encounters and challenges.
- **Consequences and Replayability:** Previous decisions can influence later events, encouraging players to explore different approaches on subsequent playthroughs.
- **Typewriter Text Effect:** Dialogue and descriptions are displayed with a typewriter-style effect, with an option to skip the animation.

## Game Mechanics

### Character Attributes

At the beginning of the game, players start with three attributes, each having a base value of 8.

Players receive 2 additional points to distribute between these attributes.

| Attribute | Gameplay Application |
|---|---|
| Strength | Physical challenges and breaking obstacles |
| Intelligence | Discovering clues and overcoming magical challenges |
| Dexterity | Lockpicking, avoiding traps, and evading attacks |

### Dice Rolls and Skill Checks

The game uses a virtual D20 system, generating random numbers between 1 and 20.

When a player attempts an action requiring a skill check, their attribute modifier is added to the dice roll.

**Skill Check Formula:**

`Final Roll = D20 Roll + Attribute Modifier`

The attribute modifier is calculated as:

`Attribute Modifier = Attribute Value - 8`

The final result is compared against a difficulty threshold to determine whether the action succeeds or fails.

### Health System

Players begin their adventure with 30 HP.

Certain failed checks and encounters result in health penalties. Players must manage their health while progressing through the dungeon.

## The Three Levels

### Level 1 – The Cave Entrance

The adventure begins at the entrance of an ancient cave believed to contain the sword of the King's Paladin and his hidden treasures.

Players can investigate their surroundings, discover an ancient inscription, and potentially avoid a trap through their earlier discoveries.

### Level 2 – The Ancient Passage

Players encounter a massive locked door and must find a way to proceed.

There are multiple approaches, including searching for a key, picking the lock, or attempting to break it open.

Beyond the door lies a mysterious spectral guardian that presents another challenge.

### Level 3 – The Final Guardian

Players discover an ancient elven hall containing the treasures they have been searching for.

However, an encounter with the spectral King's Paladin stands between them and their objective.

Players must prove themselves through a series of challenges involving strength, dexterity, or solving a riddle.

## How to Play

1. Start the game and create your character.
2. Allocate your 2 additional attribute points.
3. Read the narrative descriptions and available choices.
4. Enter the corresponding number in the terminal to make your decision.
5. Complete skill checks when prompted by rolling the D20.
6. Navigate the dungeon, manage your health, and discover the consequences of your decisions.

**Tip:** Pay attention to your character's attributes. Different challenges favour different attributes, and some discoveries can influence encounters later in the adventure.

## Installation and Running the Game

### Option 1 – Download the Game (Recommended)

A precompiled Windows build will be provided through GitHub Releases.

1. Navigate to the [Releases](https://github.com/Purav51/CppDnDGame/releases/tag/version-1) section of this repository.
2. Download the latest game ZIP file.
3. Extract the contents to your preferred location.
4. Open the extracted game folder in your terminal (PowerShell or Command Prompt) Execute:
`.\TextRPG.exe.` OR Simply double click the executable it should work just fine.
No C++ development environment is required to play the precompiled version.

### Option 2 – Build from Source

The source code is available in this repository for anyone interested in exploring or modifying the project.

**Requirements:**
- Visual Studio Code (or another suitable code editor).
- MinGW GCC / G++ compiler.
- C++17 compatible compiler.

**Compilation:**

Open a terminal in the project directory and execute:

```bash
g++ Project_Text_RPG.cpp -o CppDnDGame.exe -std=c++17
```

Once compilation is complete, run the executable:

```bash
./CppDnDGame.exe
```

## Project Structure

The project is organised into multiple header files, with each file responsible for a specific part of the game.

| File | Description |
|---|---|
| `Project_Text_RPG.cpp` | Entry point of the application. Contains the main function and starts the game. |
| `Game.h` | Contains the main `Game` class, responsible for character creation and coordinating the three levels. |
| `Levels.h` | Contains the three level classes and their respective gameplay logic, encounters, and choices. |
| `TestCharacter.h` | Defines the parent `Character` class, shared character properties, and the typewriter text functionality. |
| `testPlayer.h` | Defines the `Player` class, which inherits from `Character`, and handles character attributes and character creation. |
| `testDice.h` | Implements the D20 dice-roll functionality using C++ random number generation. |
| `test.cpp` | Separate testing file used to experiment with functionality before integrating it into the main project. |

## Technologies and Concepts

**Programming Language:** C++

**Development Environment:** Visual Studio Code

**Compiler:** MinGW GCC (G++)

**Libraries:**
- `<iostream>` – Console input and output.
- `<random>` – Random number generation for dice rolls.
- `<chrono>` – Time-related functionality.
- `<thread>` – Delays used for the typewriter text effect.
- `<conio.h>` – Console keyboard input for skipping text animations.

**C++ Concepts Explored:**
- Object-Oriented Programming (OOP).
- Classes and Objects.
- Inheritance.
- Encapsulation.
- Conditional Statements.
- Loops and Control Flow.
- Random Number Generation.
- Header File Organisation.

## Development Notes

This project was developed as an exploration of C++ programming and game logic, with a focus on implementing RPG-inspired mechanics in a terminal environment.

The original scope included the possibility of introducing additional character types, such as enemies and bosses, using the parent `Character` class. This idea was eventually set aside to keep the project focused on its core choice-driven RPG experience.

The project serves as a practical exercise in applying C++ programming concepts to a small game development project.

## Future Improvements

Potential areas for further development include:

- Additional dungeon levels and encounters.
- More character attributes and skill checks.
- Expanded branching narratives and consequences.
- Additional character types and combat mechanics.
- Improved input validation and gameplay systems.

## AI Declaration:
Following AI tools were used to polish the README file and for bug testing (They were used to identify certain missed logic gaps during the early phase of development when the project only contained one file of more than 200+ lines of code.

- chatGPT (for polishing the README file)
- Google Gemini (for stress testing the logic of the code)

Most of the code in this project is written by me using old code files from tutorials that I followed to learn C++. 
