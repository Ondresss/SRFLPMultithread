//
// Created by MIC0487 on 17/11/2025.
//

#pragma once
#include <memory>
#include <thread>
#include <mutex>
#include <vector>
#include <fstream>
#include <iostream>
#include <sstream>
class SrflpSolver
{
public:
    struct ParsedData {
        std::size_t noDevices;
        std::vector<int> widths;
        std::vector<std::vector<int>> weights;
    };
    explicit SrflpSolver(const std::string& inputFile) {
        try {
            auto data = this->parse(inputFile);
            std::vector<int> basePerm;
            basePerm.reserve(data->noDevices);
            this->bestSolution = { basePerm, std::numeric_limits<double>::infinity() };
            this->parsed = data;
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
    ~SrflpSolver() = default;

    void solve();
    std::shared_ptr<ParsedData> parse(const std::string& inputFile);
    std::tuple<std::vector<int>,double> getBestSolution();
private:
    std::mutex bestSolutionLock;
    std::tuple<std::vector<int>,double> bestSolution;
    std::vector<std::thread> threads;
    std::shared_ptr<ParsedData> parsed;
    [[nodiscard]] double evaluatePermutation(const std::vector<int>& perm) const;
    void solveCallback(int startDevice);
    void backtracking(std::vector<int> &curPermutation,std::vector<std::uint8_t>& used);

};

