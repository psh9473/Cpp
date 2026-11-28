// interpret let, arithmetic, and simple lambdas
#include "interpreter.h"
#include <cctype>
#include <stdexcept>
#include <vector>

static std::vector<std::string> tokenize(const std::string& s) {
    std::vector<std::string> toks;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = s[i];
        if (std::isspace(c)) {
            i++;
            continue;
        }
        if (s[i] == '(' || s[i] == ')') {
            toks.push_back(std::string(1, s[i]));
            i++;
            continue;
        }
        size_t j = i;
        while (j < s.size() && !std::isspace(static_cast<unsigned char>(s[j]))
               && s[j] != '(' && s[j] != ')')
            j++;
        toks.push_back(s.substr(i, j - i));
        i = j;
    }
    return toks;
}

static bool isNumber(const std::string& s) {
    if (s.empty())
        return false;
    size_t i = (s[0] == '-') ? 1 : 0;
    if (i == s.size())
        return false;
    for (; i < s.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    }
    return true;
}

static SExp parse(const std::vector<std::string>& toks, size_t& i) {
    if (i >= toks.size())
        throw std::runtime_error("unexpected end of input");
    if (toks[i] == "(") {
        i++;
        SExp e;
        e.isAtom = false;
        while (i < toks.size() && toks[i] != ")")
            e.list.push_back(parse(toks, i));
        if (i >= toks.size())
            throw std::runtime_error("missing ')'");
        i++;
        return e;
    }
    if (toks[i] == ")")
        throw std::runtime_error("unexpected ')'");
    SExp e;
    e.isAtom = true;
    e.atom = toks[i++];
    return e;
}

static Value lookup(std::shared_ptr<Env> env, const std::string& name) {
    for (auto e = env; e; e = e->parent) {
        auto it = e->bindings.find(name);
        if (it != e->bindings.end())
            return it->second;
    }
    throw std::runtime_error("undefined variable: " + name);
}

static Value evalS(const SExp& e, std::shared_ptr<Env> env) {
    if (e.isAtom) {
        if (isNumber(e.atom)) {
            Value v;
            v.num = std::stoi(e.atom);
            return v;
        }
        return lookup(env, e.atom);
    }
    if (e.list.empty())
        throw std::runtime_error("empty expression");

    const SExp& head = e.list[0];
    if (head.isAtom && head.atom == "let") {
        // (let name expr body)
        std::string name = e.list[1].atom;
        Value val = evalS(e.list[2], env);
        auto child = std::make_shared<Env>();
        child->parent = env;
        child->bindings[name] = val;
        return evalS(e.list[3], child);
    }
    if (head.isAtom && head.atom == "lambda") {
        // (lambda param body)
        Value v;
        v.isClosure = true;
        v.param = e.list[1].atom;
        v.body = e.list[2];
        v.env = env;  // 정의 시점의 환경을 캡처
        return v;
    }
    if (head.isAtom && (head.atom == "+" || head.atom == "*" || head.atom == "-")) {
        int a = evalS(e.list[1], env).num;
        int b = evalS(e.list[2], env).num;
        Value v;
        if (head.atom == "+")
            v.num = a + b;
        else if (head.atom == "*")
            v.num = a * b;
        else
            v.num = a - b;
        return v;
    }

    Value fn = evalS(head, env);
    Value arg = evalS(e.list[1], env);
    auto child = std::make_shared<Env>();
    child->parent = fn.env;
    child->bindings[fn.param] = arg;
    return evalS(fn.body, child);
}

int interpret(const std::string& program) {
    auto toks = tokenize(program);
    size_t i = 0;
    SExp e = parse(toks, i);
    auto env = std::make_shared<Env>();
    return evalS(e, env).num;
}
