#pragma once
#include <map>
#include <string>
#include <memory>
#include <vector>

struct SExp {
    bool isAtom = true;
    std::string atom;
    std::vector<SExp> list;
};

struct Env;

struct Value {
    bool isClosure = false;
    int num = 0;
    std::string param;
    SExp body;
    std::shared_ptr<Env> env;
};

struct Env {
    std::map<std::string, Value> bindings;
    std::shared_ptr<Env> parent;
};

int interpret(const std::string& program);
