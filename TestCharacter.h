#pragma once
#include <iostream>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <conio.h>
using namespace std;

void typeText(const std::string &text, int delayMs = 40)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        // Check if a key has been pressed
        if (_kbhit())
        {
            _getch(); // Consume the key press

            // Print the remaining text immediately
            std::cout << text.substr(i);
            break;
        }

        std::cout << text[i] << std::flush;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(delayMs)
        );
    }

    std::cout << '\n';
}
//The function above was written using Gemini.

class Character
{
private:
    // Static stats
    int health;
    int minDamage;
    int maxDamage;

public:
    Character(int health, int minDamage, int maxDamage)
    {
        this->health = health;
        this->minDamage = minDamage;
        this->maxDamage = maxDamage;
    };
    int GetHealth()
    {
        return health;
    }
    int DealDamage()
    {
        random_device rd;                                            // source of the random value to provide the seed.
        static mt19937 gen(rd());                                    // the engine that uses the seed to generate psuedorandom numbers squence (raw)
        uniform_int_distribution<int> distrib(minDamage, maxDamage); // converts the raw psuedorandom number sequence into a uniform distribution / range
        return distrib(gen);
    }
    void ReduceHealth(int damage)
    {
        health -= damage;
    }
};