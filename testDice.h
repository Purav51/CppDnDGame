#pragma once

#include <iostream>
#include <random>
#include <chrono> // For high-precision time seeding
#include <thread>
#include "testPlayer.h"
using namespace std;

int DiceRoll()
{
    // static ensures this initialization block only executes ONCE on the 1st call
    static mt19937 gen([]()
                       {
        // 1. Try to get a hardware value
        random_device rd;
        
        // 2. Get the current exact time in nanoseconds
        auto time_seed = chrono::high_resolution_clock::now().time_since_epoch().count();
        
        // 3. Get a unique memory address state 
        // (The OS loads the executable at a different memory slot every run)
        uintptr_t mem_address = reinterpret_cast<uintptr_t>(&time_seed);

        // 4. Blend them together using XOR (^). If rd() fails and returns a fixed 
        // number, the time and memory pointer will overwrite it with massive entropy.
        unsigned int final_seed = static_cast<unsigned int>(rd() ^ time_seed ^ mem_address);
        
        return mt19937(final_seed); }());

    uniform_int_distribution<int> distrib(1, 20);

    return distrib(gen);
}

void checkRoll()
{
    int res = DiceRoll();
    cout << res << endl;
    if (res >= 13)
    {
        cout << "Success!!" << endl;
    }
    else
    {
        cout << "Fail!!" << endl;
    }
}
