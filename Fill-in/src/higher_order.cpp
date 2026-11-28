// closure that adds a captured value
#include "higher_order.h"

std::function<int(int)> makeAdder(int x) {
    return [x](int n) { return n + x; };
}
