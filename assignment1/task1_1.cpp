// Task 1.1 - closure that adds the value it captured

#include <functional>
#include <iostream>

std::function<int(int)> makeAdder(int x) {
    return [x](int y) { return x + y; };
}

int main() {
    const auto add5 = makeAdder(5);
    const auto add10 = makeAdder(10);
    std::cout << "add5(3) = " << add5(3) << "\n";
    std::cout << "add10(3) = " << add10(10) << "\n";
    return 0;
}
