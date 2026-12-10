#pragma once
#include <random>
#include <chrono> // For high-precision time seeding
#include <thread>   
using namespace std;

void typeText(const std::string &text, int delayMs = 35)
{
    for (char c : text)
    {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
    std::cout << '\n';
}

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