// Problem 5.2 - see when && and || skip the right side

#include <iostream>

bool say(const char* name, bool value) {
    std::cout << name << "\n";
    return value;
}

int main() {
    std::cout << (say("left", false) && say("right", true) ? "true" : "false") << "\n";
    std::cout << (say("left", false) || say("right", true) ? "true" : "false") << "\n";
    return 0;
}
