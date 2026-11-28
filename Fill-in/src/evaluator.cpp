// evaluate arithmetic expressions with variables
#include "evaluator.h"
#include <stdexcept>

int eval(const Expr& e, const std::map<std::string, int>& env) {
    if (e.type == Expr::NUM)
        return e.value;
    if (e.type == Expr::VAR) {
        auto it = env.find(e.name);
        if (it == env.end())
            throw std::runtime_error("undefined variable");
        return it->second;
    }
    if (e.type == Expr::ADD)
        return eval(*e.left, env) + eval(*e.right, env);
    if (e.type == Expr::MUL)
        return eval(*e.left, env) * eval(*e.right, env);
    throw std::runtime_error("unknown expression");
}
