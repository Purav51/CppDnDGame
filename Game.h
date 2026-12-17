#pragma once
#include "Levels.h"
#include <iostream>
class Game
{
private:
    Player player;
    Level1 lvl1;
    Level2 lvl2;
    Level3 lvl3;

public:
    void StartGame()
    {
        // Building the character
        cout << endl;
        typeText("Welcome to the Text RPG Game!");
        cout << endl;
        typeText("To start off please build your character: ");
        player.BuildPlayer();

        // Level 1
        lvl1.Entrance(&player);

        if (player.GetHealth() > 0)
            lvl1.CaveArea(&player);

        // Level 2
        if (player.GetHealth() > 0)
            lvl2.MassiveDoor(&player);

        if (player.GetHealth() > 0)
            lvl2.Passageway(&player);

        // Level 3
        if (player.GetHealth() > 0)
            lvl3.OldHall(&player);

        if (player.GetHealth() > 0)
            lvl3.FinalGaurdian(&player);

        // End game
        if (player.GetHealth() <= 0)
        {
            cout << endl
                 << "Game Over!" << endl;
        }
        else
        {
            cout << endl;
            typeText("Congratulations! You have completed your adventure!");
        }
    }
};
