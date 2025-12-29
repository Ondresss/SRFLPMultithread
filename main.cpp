
#include <cstdlib>
#include  <iostream>
#include "SrflpSolver.h"
int main(int argc,char** argv) {

    SrflpSolver solver("../input1.txt");
    solver.solve();
    const auto& [perm,val] = solver.getBestSolution();
    for (const auto& p : perm) {
        std::cout << p << " ";
    }
    std::cout << std::endl;
    std::cout << val << std::endl;
    std::exit(EXIT_SUCCESS);
}
