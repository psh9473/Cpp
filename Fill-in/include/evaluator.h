#pragma once
#include <map>
#include <string>
#include <variant>
#include <memory>

struct Expr;
using ExprPtr = std::shared_ptr<Expr>;

struct Expr {
    enum Type { NUM, VAR, ADD, MUL } type;
    int value;                          // for NUM
    std::string name;                   // for VAR
    ExprPtr left, right;                // for ADD / MUL
};

int eval(const Expr& e, const std::map<std::string, int>& env);
