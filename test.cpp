#include <iostream>
#include <string>
#include <thread>
#include <chrono>

// Prints text one character at a time
void typeText(const std::string& text, int delayMs = 35) {
    for (char c : text) {
        std::cout << c << std::flush; 
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
    std::cout << '\n';
}

int main() {
    typeText("You push open the heavy oak doors of the tavern...");
    typeText("A cloaked figure sits alone in the corner.", 50); // Slower for drama
    
    return 0;
}
