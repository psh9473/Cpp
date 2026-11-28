// Problem 2.1 - recursive-descent evaluator for + - * /

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

class Parser {
public:
    explicit Parser(std::string input) : input_(std::move(input)), pos_(0) {}

    long long parse() {
        skip();
        if (pos_ >= input_.size()) {
            throw std::runtime_error("empty expression");
        }
        long long value = parseExpr();
        skip();
        if (pos_ < input_.size()) {
            throw std::runtime_error(std::string("unexpected trailing input near '") +
                                     input_[pos_] + "'");
        }
        return value;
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

    long long parseExpr() {
        long long value = parseTerm();
        while (true) {
            if (consume('+')) {
                value += parseTerm();
            } else if (consume('-')) {
                value -= parseTerm();
            } else {
                break;
            }
        }
        return value;
    }

    long long parseTerm() {
        long long value = parseFactor();
        while (true) {
            if (consume('*')) {  // * / 가 + - 보다 먼저 묶임
                value *= parseFactor();
            } else if (consume('/')) {
                long long rhs = parseFactor();
                if (rhs == 0) {
                    throw std::runtime_error("division by zero");
                }
                value /= rhs;
            } else {
                break;
            }
        }
        return value;
    }

    long long parseFactor() {
        skip();
        if (pos_ >= input_.size()) {
            throw std::runtime_error("expected a number");
        }
        if (consume('(')) {
            long long value = parseExpr();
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
        return value;
    }
};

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
        bool blank = true;
        for (char c : line) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        std::cout << line << " => ";
        try {
            Parser parser(line);
            std::cout << parser.parse() << "\n";
        } catch (const std::exception& ex) {
            std::cout << "error: " << ex.what() << "\n";
        }
    }
    return 0;
}
