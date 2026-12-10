#pragma once
#include <iostream>
#include <random>
#include <chrono> // For high-precision time seeding
#include <thread>
#include "TestCharacter.h"
using namespace std;

class Player : public Character
{
private:
    // increase at start
    int stren = 8;
    int dext = 8;
    int intel = 8;

    void allocateStats()
    {
        int ptsRemaining = 2;
        while (ptsRemaining > 0)
        {
            typeText("Pick where to invest the points and enter the number of points.  1. Strength 2. Intelligence 3. Dexterity. ");
            // cout << "Pick where to invest the points and enter the number of points.  1. Strength 2. Intelligence 3. Dexterity. " << endl
            //  << endl;
            int statChoice;
            typeText("Choose your stat: 1. 2. or 3.: ");
            cin >> statChoice;
            int ptsinput;
            typeText("Enter the number of points to input 1. or 2.: ");
            cin >> ptsinput;
            if (statChoice < 1 || statChoice > 3 || ptsinput < 1 || ptsinput > 2)
            {
                cout << "invalid input" << endl
                     << endl;
            }
            else
            {
                if (ptsRemaining >= ptsinput)
                {
                    ptsRemaining -= ptsinput;

                    switch (statChoice)
                    {
                    case 1:
                        stren += ptsinput;
                        break;
                    case 2:
                        intel += ptsinput;
                        break;
                    case 3:
                        dext += ptsinput;
                        break;
                    }

                    cout << "Points Remaining: " << ptsRemaining << endl
                         << endl;
                }
                else
                {
                    cout << endl
                         << "You don't have enough points remaining!" << endl
                         << endl;
                }
            }
        }
    }

public:
    Player()
        : Character(30, 10, 15)
    {
    }
    void displayStats()
    {
        cout << endl
             << "Strength is: " << stren << endl
             << endl;
        cout << "Intelligence is: " << intel << endl
             << endl;
        cout << "Dexterity is: " << dext << endl
             << endl;
    }
    void BuildPlayer()
    {
        allocateStats();
        displayStats();
    }
    int GetIntelligence()
    {
        return intel;
    }
    int GetDexterity()
    {
        return dext;
    }
    int GetStrength()
    {
        return stren;
    }
};