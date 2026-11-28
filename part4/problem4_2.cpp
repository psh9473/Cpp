// Problem 4.2 - make a Color enum and a point with typedef

#include <iostream>

enum class Color { Red, Green, Blue };

typedef struct Point {
    double x;
    double y;
} Point;

const char* colorName(Color color) {
    switch (color) {
        case Color::Red:
            return "Red";
        case Color::Green:
            return "Green";
        case Color::Blue:
            return "Blue";
    }
    return "?";
}

int main() {
    std::cout << colorName(Color::Red) << "\n";
    std::cout << colorName(Color::Green) << "\n";
    std::cout << colorName(Color::Blue) << "\n";

    Point p;
    p.x = 1.5;
    p.y = -2.5;
    std::cout << "point (" << p.x << ", " << p.y << ")\n";
    return 0;
}
