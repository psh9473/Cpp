// map and filter over a list of integers
#include "functional.h"

std::vector<int> myMap(const std::vector<int>& v, std::function<int(int)> f) {
    std::vector<int> out;
    for (int x : v)
        out.push_back(f(x));
    return out;
}

std::vector<int> myFilter(const std::vector<int>& v, std::function<bool(int)> pred) {
    std::vector<int> out;
    for (int x : v) {
        if (pred(x))
            out.push_back(x);
    }
    return out;
}
