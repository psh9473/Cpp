// Problem 2.2 - build an expression tree, then evaluate it

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

struct Node {
    virtual ~Node() = default;
    virtual long long eval() const = 0;
    virtual std::string paren() const = 0;
};

struct NumberNode : Node {
    explicit NumberNode(long long value) : value_(value) {}

    long long eval() const override { return value_; }

    std::string paren() const override { return std::to_string(value_); }

private:
    long long value_;
};

struct BinaryNode : Node {
    BinaryNode(char op, std::unique_ptr<Node> lhs, std::unique_ptr<Node> rhs)
        : op_(op), lhs_(std::move(lhs)), rhs_(std::move(rhs)) {}

    long long eval() const override {
        long long left = lhs_->eval();
        long long right = rhs_->eval();
        switch (op_) {
            case '+':
                return left + right;
            case '-':
                return left - right;
            case '*':
                return left * right;
            case '/':
                if (right == 0) {
                    throw std::runtime_error("division by zero");
                }
                return left / right;
            default:
                throw std::runtime_error("unknown operator");
        }
    }

    std::string paren() const override {
        return "(" + lhs_->paren() + op_ + rhs_->paren() + ")";
    }

private:
    char op_;
    std::unique_ptr<Node> lhs_;
    std::unique_ptr<Node> rhs_;
};

class Parser {
public:
    explicit Parser(std::string input) : input_(std::move(input)), pos_(0) {}

    std::unique_ptr<Node> parse() {
        skip();
        if (pos_ >= input_.size()) {
            throw std::runtime_error("empty expression");
        }
        std::unique_ptr<Node> tree = parseExpr();
        skip();
        if (pos_ < input_.size()) {
            throw std::runtime_error(std::string("unexpected trailing input near '") +
                                     input_[pos_] + "'");
        }
        return tree;
    }

private:
    std::string input_;
    std::size_t pos_;

    void skip() {
        while (pos_ < input_.size() &&
               std::isspace(static_cast<unsigned char>(input_[pos_]))) {
            ++pos_;
        }
    }

    char peek() {
        skip();
        return pos_ < input_.size() ? input_[pos_] : '\0';
    }

    bool consume(char expected) {
        if (peek() == expected) {
            ++pos_;
            return true;
        }
        return false;
    }

    std::unique_ptr<Node> parseExpr() {
        std::unique_ptr<Node> lhs = parseTerm();
        while (true) {
            char op = '\0';
            if (consume('+')) {
                op = '+';
            } else if (consume('-')) {
                op = '-';
            } else {
                break;
            }
            std::unique_ptr<Node> rhs = parseTerm();
            lhs = std::make_unique<BinaryNode>(op, std::move(lhs), std::move(rhs));
        }
        return lhs;
    }

    std::unique_ptr<Node> parseTerm() {
        std::unique_ptr<Node> lhs = parseFactor();
        while (true) {
            char op = '\0';
            if (consume('*')) {
                op = '*';
            } else if (consume('/')) {
                op = '/';
            } else {
                break;
            }
            std::unique_ptr<Node> rhs = parseFactor();
            lhs = std::make_unique<BinaryNode>(op, std::move(lhs), std::move(rhs));
        }
        return lhs;
    }

    std::unique_ptr<Node> parseFactor() {
        skip();
        if (pos_ >= input_.size()) {
            throw std::runtime_error("expected a number");
        }
        if (consume('(')) {
            std::unique_ptr<Node> value = parseExpr();
            if (!consume(')')) {
                throw std::runtime_error("missing ')'");
            }
            return value;
        }
        if (!std::isdigit(static_cast<unsigned char>(input_[pos_]))) {
            throw std::runtime_error(std::string("unexpected character '") +
                                     input_[pos_] + "'");
        }
        long long value = 0;
        while (pos_ < input_.size() &&
               std::isdigit(static_cast<unsigned char>(input_[pos_]))) {
            int digit = input_[pos_] - '0';
            if (value > (std::numeric_limits<long long>::max() - digit) / 10) {
                throw std::runtime_error("integer literal is too large");
            }
            value = value * 10 + digit;
            ++pos_;
        }
        return std::make_unique<NumberNode>(value);
    }
};

bool nothingButSpace(const std::string& line) {
    return line.find_first_not_of(" \t") == std::string::npos;
}

int main(int argc, char** argv) {
    std::ifstream file;
    std::istream* in = &std::cin;
    if (argc == 2) {
        file.open(argv[1]);
        if (!file) {
            std::cerr << "error: cannot open " << argv[1] << "\n";
            return 1;
        }
        in = &file;
    } else if (argc > 2) {
        std::cerr << "usage: " << argv[0] << " [input-file]\n";
        return 1;
    }

    std::string line;
    while (std::getline(*in, line)) {
        if (nothingButSpace(line)) {
            continue;
        }
        std::cout << line << "\n";
        try {
            Parser parser(line);
            std::unique_ptr<Node> tree = parser.parse();
            std::cout << "  tree:  " << tree->paren() << "\n";
            const long long value = tree->eval();
            std::cout << "  value: " << value << "\n";
        } catch (const std::exception& ex) {
            std::cout << "  error: " << ex.what() << "\n";
        }
    }
    return 0;
}
