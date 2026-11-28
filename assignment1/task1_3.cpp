// Task 1.3 - square a list, then keep the numbers above 8

#include <functional>
#include <iostream>
#include <vector>

std::vector<int> myMap(const std::vector<int>& values, std::function<int(int)> function) {
    std::vector<int> out;
    out.reserve(values.size());
    for (int value : values) {
        out.push_back(function(value));
    }
    return out;
}

std::vector<int> myFilter(const std::vector<int>& values, std::function<bool(int)> predicate) {
    std::vector<int> out;
    for (int value : values) {
        if (predicate(value)) {
            out.push_back(value);
        }
    }
    return out;
}

void printValues(const char* label, const std::vector<int>& values) {
    std::cout << label;
    for (int value : values) {
        std::cout << " " << value;
    }
    std::cout << "\n";
}

int main() {
    const std::vector<int> values{3, 6, 7, 10};
    const auto squares = myMap(values, [](int value) { return value * value; });
    const auto big = myFilter(squares, [](int value) { return value > 40; });
    printValues("values", values);
    printValues("squares", squares);
    printValues("over 40", big);
    return 0;
}
