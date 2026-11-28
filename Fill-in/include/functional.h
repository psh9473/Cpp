#pragma once
#include <vector>
#include <functional>

std::vector<int> myMap(const std::vector<int>& v, std::function<int(int)> f);
std::vector<int> myFilter(const std::vector<int>& v, std::function<bool(int)> pred);
