
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <conio.h>
using namespace std;

void typeText(const string &text, int delayMs = 35)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        // Check if a key has been pressed
        if (_kbhit())
        {
            _getch(); // Consume the key press

            // Print the remaining text immediately
            cout << text.substr(i);
            break;
        }

        cout << text[i] << flush;

        this_thread::sleep_for(
            chrono::milliseconds(delayMs)
        );
    }

    cout << '\n';
}

//The function above was written using GPT.

int main(){
    typeText("test 1: Simple Skip.... 1 typeText welcome to the game this is a test implementation for the skip text functionality. \n");
    typeText(" This is the second typeText to check if it skips all typeTexts or one at a time. \n");

    return 0;
}