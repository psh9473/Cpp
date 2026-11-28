// Problem 4.1 - read a few students and print whoever scored highest

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

struct Student {
    char name[50];
    int id;
    double score;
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

    int n = 0;
    if (!(*in >> n) || n < 0) {
        std::cerr << "error: expected a non-negative student count\n";
        return 1;
    }
    if (n == 0) {
        std::cout << "no students\n";
        return 0;
    }

    Student* students = new Student[n]();
    for (int i = 0; i < n; ++i) {
        if (!(*in >> std::setw(50) >> students[i].name >> students[i].id >>
              students[i].score)) {
            std::cerr << "error: failed to read student " << (i + 1) << "\n";
            delete[] students;
            return 1;
        }
    }

    int best = 0;
    for (int i = 1; i < n; ++i) {
        if (students[i].score > students[best].score) {
            best = i;
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "highest: " << students[best].name
              << " id=" << students[best].id
              << " score=" << students[best].score << "\n";

    delete[] students;
    return 0;
}
