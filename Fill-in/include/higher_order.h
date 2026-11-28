#pragma once
#include <functional>

// Returns a function that adds x to its argument
std::function<int(int)> makeAdder(int x);
