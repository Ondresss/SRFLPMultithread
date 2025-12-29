//
// Created by andrew on 17/11/2025.
//

#include "SrflpSolver.h"


double SrflpSolver::evaluatePermutation(const std::vector<int> &perm) const {
    int total = 0;
    const auto &widths = this->parsed->widths;
    const auto &weights = this->parsed->weights;
    std::size_t N = perm.size();
    for (int i = 0; i < N - 1; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int a = perm.at(i);
            int b = perm.at(j);
            int middle = (widths.at(a) + widths.at(b)) / 2;
            int between = 0;
            for (int k = i + 1; k < j; ++k) between += widths.at( perm.at(k) );
            int dist = middle + between;
            int cost = (a < b) ? weights.at(a).at(b) : weights.at(b).at(a);
            total += cost * dist;
        }
    }
    return total;
}


void SrflpSolver::backtracking(std::vector<int> &curPermutation,std::vector<std::uint8_t>& used) {
    std::size_t N = this->parsed->noDevices;
    if (curPermutation.size() >= N ) {
        double val = this->evaluatePermutation(curPermutation);
        this->bestSolutionLock.lock();
        if (val < std::get<1>(this->bestSolution)) {
            this->bestSolution = {curPermutation,val};
        }
        this->bestSolutionLock.unlock();
        return;
    }
    for (int i = 0; i<N; i++) {
        if (!used[i]) {
            curPermutation.push_back(i);
            used[i] = true;
            backtracking(curPermutation,used);
            used[i] = false;
            curPermutation.pop_back();
        }
    }
}
void SrflpSolver::solveCallback(int device) {
    std::size_t N = this->parsed->noDevices;
    std::vector<int> curPermutation;
    std::vector<std::uint8_t> used;
    used.resize(N,0);
    curPermutation.reserve(N);
    curPermutation.push_back(device);
    used.at(device)=true;
    this->backtracking(curPermutation,used);

}
void SrflpSolver::solve() {
    this->threads.clear();
    for (int i = 0; i < this->parsed->noDevices; i++) {
        this->threads.emplace_back(&SrflpSolver::solveCallback,this,i);
    }
    for (auto &thread : this->threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }

}
std::shared_ptr<SrflpSolver::ParsedData> SrflpSolver::parse(const std::string &inputFile) {
    std::ifstream inputFileStream(inputFile);
    if (!inputFileStream.is_open()) {
        throw std::runtime_error("Could not open file " + inputFile);
    }

    auto data = std::make_shared<ParsedData>();
    std::string line;

    std::getline(inputFileStream, line);
    data->noDevices = std::stoi(line);

    std::getline(inputFileStream, line);
    std::stringstream ssWidths(line);
    std::string token;
    while (std::getline(ssWidths, token, ' ')) {
        if (!token.empty()) {
            data->widths.push_back(std::stoi(token));
        }
    }
    while (std::getline(inputFileStream, line)) {
        if (line.empty()) continue;
        std::stringstream ssLine(line);
        std::vector<int> row;
        while (std::getline(ssLine, token, ' ')) {
            if (!token.empty()) {
                row.push_back(std::stoi(token));
            }
        }
        if (!row.empty()) {
            data->weights.push_back(row);
        }
    }
    inputFileStream.close();
    return data;
}


std::tuple<std::vector<int>,double> SrflpSolver::getBestSolution() {

    return this->bestSolution;
}
