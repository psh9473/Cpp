// Task 2.1 - let and functions, where a function remembers the scope it was made in

#include <iostream>
#include <map>
#include <memory>
#include <string>

struct Scope {
    std::map<std::string, std::shared_ptr<struct Value>> vars;
    std::shared_ptr<Scope> outer;
    ~Scope();
};

struct Value {
    int n = 0;
    bool fun = false;
    std::string param;
    struct Exp* body = nullptr;
    std::shared_ptr<Scope> home;
    ~Value();
};

Scope::~Scope() = default;
Value::~Value() = default;

struct Exp {
    virtual ~Exp() = default;
    virtual std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) = 0;
};

std::shared_ptr<Value> lookup(const std::shared_ptr<Scope>& scope, const std::string& name) {
    auto here = scope;
    while (here) {
        auto found = here->vars.find(name);
        if (found != here->vars.end()) {
            return found->second;
        }
        here = here->outer;
    }
    return nullptr;
}

struct Num : Exp {
    int n;
    explicit Num(int v) : n(v) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>&) override {
        auto v = std::make_shared<Value>();
        v->n = n;
        return v;
    }
};

struct Name : Exp {
    std::string id;
    explicit Name(std::string s) : id(std::move(s)) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) override {
        return lookup(scope, id);
    }
};

struct Plus : Exp {
    std::shared_ptr<Exp> a, b;
    Plus(std::shared_ptr<Exp> lhs, std::shared_ptr<Exp> rhs) : a(std::move(lhs)), b(std::move(rhs)) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) override {
        auto v = std::make_shared<Value>();
        v->n = a->run(scope)->n + b->run(scope)->n;
        return v;
    }
};

struct Let : Exp {
    std::string id;
    std::shared_ptr<Exp> value;
    std::shared_ptr<Exp> body;
    Let(std::string n, std::shared_ptr<Exp> v, std::shared_ptr<Exp> rest)
        : id(std::move(n)), value(std::move(v)), body(std::move(rest)) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) override {
        auto inner = std::make_shared<Scope>();
        inner->outer = scope;
        inner->vars[id] = value->run(scope);
        return body->run(inner);
    }
};

struct Fun : Exp {
    std::string param;
    std::shared_ptr<Exp> body;
    Fun(std::string p, std::shared_ptr<Exp> b) : param(std::move(p)), body(std::move(b)) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) override {
        auto v = std::make_shared<Value>();
        v->fun = true;
        v->param = param;
        v->body = body.get();
        v->home = scope;  // 나중에 불러도 만들 때의 스코프를 씀
        return v;
    }
};

struct Call : Exp {
    std::shared_ptr<Exp> fn;
    std::shared_ptr<Exp> arg;
    Call(std::shared_ptr<Exp> f, std::shared_ptr<Exp> a) : fn(std::move(f)), arg(std::move(a)) {}
    std::shared_ptr<Value> run(const std::shared_ptr<Scope>& scope) override {
        auto f = fn->run(scope);
        auto inner = std::make_shared<Scope>();
        inner->outer = f->home;
        inner->vars[f->param] = arg->run(scope);
        return f->body->run(inner);
    }
};

int main() {
    auto empty = std::make_shared<Scope>();

    auto shadowed = std::make_shared<Let>(
        "x", std::make_shared<Num>(1),
        std::make_shared<Let>(
            "f", std::make_shared<Fun>("y", std::make_shared<Plus>(std::make_shared<Name>("x"), std::make_shared<Name>("y"))),
            std::make_shared<Let>(
                "x", std::make_shared<Num>(100),
                std::make_shared<Call>(std::make_shared<Name>("f"), std::make_shared<Num>(2)))));
    std::cout << "f(2) with x rebound = " << shadowed->run(empty)->n << "\n";

    auto curried = std::make_shared<Let>(
        "add", std::make_shared<Fun>("x", std::make_shared<Fun>("y", std::make_shared<Plus>(std::make_shared<Name>("x"), std::make_shared<Name>("y")))),
        std::make_shared<Let>(
            "add5", std::make_shared<Call>(std::make_shared<Name>("add"), std::make_shared<Num>(5)),
            std::make_shared<Call>(std::make_shared<Name>("add5"), std::make_shared<Num>(10))));
    std::cout << "add5(10) = " << curried->run(empty)->n << "\n";
    return 0;
}
