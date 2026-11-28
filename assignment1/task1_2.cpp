// Task 1.2 - work out a couple of + and * expressions that use variables

#include <iostream>
#include <map>
#include <string>

struct Expr {
    int tag;
    int num;
    std::string name;
    Expr* left;
    Expr* right;
};

int eval(Expr* e, const std::map<std::string, int>& env) {
    if (e->tag == 0) {
        return e->num;
    }
    if (e->tag == 1) {
        return env.at(e->name);
    }
    int left = eval(e->left, env);
    int right = eval(e->right, env);
    if (e->tag == 2) {
        return left + right;
    }
    return left * right;
}

int main() {
    std::map<std::string, int> env;
    env["x"] = 3;
    env["y"] = 4;

    Expr two{0, 2, "", nullptr, nullptr};
    Expr x{1, 0, "x", nullptr, nullptr};
    Expr y{1, 0, "y", nullptr, nullptr};
    Expr sum{2, 0, "", &x, &two};
    Expr prod{3, 0, "", &sum, &y};
    std::cout << "(x + 2) * y = " << eval(&prod, env) << "\n";

    Expr xx{3, 0, "", &x, &x};
    Expr total{2, 0, "", &xx, &y};
    std::cout << "x * x + y = " << eval(&total, env) << "\n";
    return 0;
}
