// Problem 8.3 - add two points and print them

#include <iostream>

class Point {
public:
    Point(double x, double y) : x_(x), y_(y) {}

    Point operator+(const Point& other) const {
        return Point(x_ + other.x_, y_ + other.y_);
    }

    friend std::ostream& operator<<(std::ostream& os, const Point& point);

private:
    double x_;
    double y_;
};

std::ostream& operator<<(std::ostream& os, const Point& point) {
    os << "(" << point.x_ << ", " << point.y_ << ")";
    return os;
}

int main() {
    const Point a(1.0, 2.0);
    const Point b(3.0, 4.0);
    const Point sum = a + b;
    std::cout << a << " + " << b << " = " << sum << "\n";
    return 0;
}
