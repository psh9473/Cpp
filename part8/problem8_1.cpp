// Problem 8.1 - circle and rectangle area through a base pointer

#include <iomanip>
#include <iostream>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    double area() const override {
        return 3.141592653589793 * radius_ * radius_;
    }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height) : width_(width), height_(height) {}

    double area() const override { return width_ * height_; }

private:
    double width_;
    double height_;
};

int main() {
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(2.0));
    shapes.push_back(new Rectangle(3.0, 4.0));
    shapes.push_back(new Circle(1.0));

    std::cout << std::fixed << std::setprecision(4);
    double total = 0.0;
    for (Shape* shape : shapes) {
        const double value = shape->area();
        std::cout << "area: " << value << "\n";
        total += value;
    }
    std::cout << "total: " << total << "\n";

    for (Shape* shape : shapes) {
        delete shape;
    }
    return 0;
}
