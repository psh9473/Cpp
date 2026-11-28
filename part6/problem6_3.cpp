// Problem 6.3 - addresses of parameters across recursive calls

#include <iostream>

void descend(int depth, int maxDepth) {
    int local = depth * 10;
    std::cout << "enter depth=" << depth
              << "  &depth=" << static_cast<const void*>(&depth)
              << "  &local=" << static_cast<const void*>(&local)
              << "  local=" << local << "\n";
    if (depth < maxDepth) {
        descend(depth + 1, maxDepth);
    }
    std::cout << "leave depth=" << depth
              << "  &depth=" << static_cast<const void*>(&depth)
              << "  &local=" << static_cast<const void*>(&local) << "\n";
}

int main() {
    descend(1, 5);
    return 0;
}
