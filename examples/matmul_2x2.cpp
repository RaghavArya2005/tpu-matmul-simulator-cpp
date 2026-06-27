#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include "systolic_array.hpp"
#include "scheduler.hpp"

static int parseSpeed(int argc, char* argv[]) {
    for (int i = 1; i + 1 < argc; ++i)
        if (std::strcmp(argv[i], "--speed") == 0)
            return std::atoi(argv[i + 1]);
    return 500;   // default 500 ms/cycle
}

static void printMatrix(const std::vector<std::vector<float>>& M) {
    for (const auto& row : M) {
        std::cout << "  |";
        for (float v : row)
            std::cout << std::fixed << std::setprecision(1) << std::setw(8) << v;
        std::cout << " |\n";
    }
}

int main(int argc, char* argv[]) {
    int speed_ms = parseSpeed(argc, argv);

    // ----------------------------------------------------------------
    //  A (2x2) x B (2x2) = C (2x2)
    //
    //  A = | 1  2 |    B = | 5  6 |
    //      | 3  4 |        | 7  8 |
    //
    //  C = | 1*5+2*7  1*6+2*8 |  =  | 19  22 |
    //      | 3*5+4*7  3*6+4*8 |     | 43  50 |
    // ----------------------------------------------------------------
    std::vector<std::vector<float>> A = {{1, 2}, {3, 4}};
    std::vector<std::vector<float>> B = {{5, 6}, {7, 8}};

    std::cout << "Matrix A:\n";  printMatrix(A);
    std::cout << "Matrix B (weights loaded into array):\n"; printMatrix(B);
    std::cout << "\nStarting simulation (speed = " << speed_ms << " ms/cycle)...\n\n";

    SystolicArray array(B);
    auto C_systolic = systolicMatmul(array, A, speed_ms);
    auto C_naive    = naiveMatmul(A, B);

    std::cout << "\nSystolic array result:\n";  printMatrix(C_systolic);
    std::cout << "\nNaive CPU result:\n";        printMatrix(C_naive);

    // Verify
    bool match = true;
    for (size_t i = 0; i < C_systolic.size() && match; ++i)
        for (size_t j = 0; j < C_systolic[0].size() && match; ++j)
            if (std::fabs(C_systolic[i][j] - C_naive[i][j]) > 1e-4f)
                match = false;

    std::cout << "\nVerification: " << (match ? "✓ Results match!" : "✗ MISMATCH!") << "\n";
    return match ? 0 : 1;
}
