#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>
#include "../src/Stack.h" 

const int RUNS = 5;

void run_fifo_benchmark_styled(long long N) {
    double total_push = 0.0;
    double total_pop = 0.0;

    for (int run = 0; run < RUNS; run++) {
        ArrayStack<int> myStack; 

        auto start_push = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) myStack.push(i);
        auto end_push = std::chrono::high_resolution_clock::now();

        auto start_pop = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) myStack.pop();
        auto end_pop = std::chrono::high_resolution_clock::now();

        total_push += std::chrono::duration<double>(end_push - start_push).count();
        total_pop += std::chrono::duration<double>(end_pop - start_pop).count();
    }

    double avg_push = total_push / RUNS;
    double avg_pop = total_pop / RUNS;

    std::cout << "| " << std::left << std::setw(13) << N
              << "| " << std::fixed << std::setprecision(6) << std::setw(13) << avg_push
              << "| " << std::setw(13) << avg_pop
              << "| " << std::setw(13) << (avg_push + avg_pop) << "|" << std::endl;
}

int main() {
    std::vector<long long> sizes = {1000, 10000, 100000, 1000000, 10000000};

    std::cout << "\n      CMSC 123 - STACK BENCHMARK (ArrayStack)\n" << std::endl;

    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;
    std::cout << "| " << std::left << std::setw(13) << "N Elements" 
              << "| " << std::setw(13) << "Avg Push" 
              << "| " << std::setw(13) << "Avg Pop" 
              << "| " << std::setw(13) << "Total (sec)" << "|" << std::endl;
    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;

    for (long long n : sizes) {
        run_fifo_benchmark_styled(n);
    }

    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;

    return 0;
}