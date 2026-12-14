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

        do
        {
            //  level 1.
            lvl1.Entrance(&player);
            lvl1.CaveArea(&player);
    
            // level 2.
            lvl2.MassiveDoor(&player);
            lvl2.Passageway(&player);
    
            //level 3.
            lvl3.OldHall(&player);
            lvl3.FinalGaurdian(&player);
        } while (player.GetHealth() > 0);

        if (player.GetHealth() <= 0)
        {
            cout << endl << "Game Over!" <<endl;
        }
        
    }
};
