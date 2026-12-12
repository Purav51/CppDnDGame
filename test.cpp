
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <conio.h>

void typeText(const std::string &text, int delayMs = 35)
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

int main(){
    typeText("test 1: Simple Skip.... 1 typeText welcome to the game this is a test implementation for the skip text functionality. \n");
    typeText(" This is the second typeText to check if it skips all typeTexts or one at a time. \n");

    return 0;
}