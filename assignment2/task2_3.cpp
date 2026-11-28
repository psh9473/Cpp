// Task 2.3 - check a few int/bool/function expressions

#include <iostream>

enum Ty { TY_INT, TY_BOOL, TY_FUN, TY_BAD };

const char* nameOf(Ty t) {
    if (t == TY_INT) {
        return "int";
    }
    if (t == TY_BOOL) {
        return "bool";
    }
    if (t == TY_FUN) {
        return "int -> int";
    }
    return "ill-typed";
}

struct Node {
    int tag;
    Node* left;
    Node* right;
};

Ty check(Node* e) {
    if (e->tag == 1) {
        return TY_INT;
    }
    if (e->tag == 2) {
        return TY_BOOL;
    }
    if (e->tag == 3) {
        if (check(e->left) == TY_INT && check(e->right) == TY_INT) {
            return TY_INT;
        }
        return TY_BAD;
    }
    if (e->tag == 4) {
        if (check(e->left) == TY_INT) {
            return TY_FUN;  // 몸통이 int면 int -> int
        }
        return TY_BAD;
    }
    if (check(e->left) == TY_FUN && check(e->right) == TY_INT) {
        return TY_INT;
    }
    return TY_BAD;
}

int main() {
    Node one{1, nullptr, nullptr};
    Node two{1, nullptr, nullptr};
    Node yes{2, nullptr, nullptr};
    Node sum{3, &one, &two};
    Node badSum{3, &one, &yes};
    Node fun{4, &one, nullptr};
    Node applied{5, &fun, &two};
    Node appliedBad{5, &fun, &yes};

    std::cout << "1 + 2 : " << nameOf(check(&sum)) << "\n";
    std::cout << "(fun x -> 1) 2 : " << nameOf(check(&applied)) << "\n";
    std::cout << "1 + true : " << nameOf(check(&badSum)) << "\n";
    std::cout << "(fun x -> 1) true : " << nameOf(check(&appliedBad)) << "\n";
    return 0;
}
