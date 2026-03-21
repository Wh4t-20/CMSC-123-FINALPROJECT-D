#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>
#include <string>
#include "../src/Deque.h" 

const int RUNS = 5;

void print_border() {
    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') 
              << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;
}

void run_regular_benchmark(long long N) {
    double total_add = 0.0;
    double total_remove = 0.0;

    for (int run = 0; run < RUNS; run++) {
        MyArrayDeque<int> deque;

        auto start_add = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) {
            deque.addFirst(i);
        }
        auto end_add = std::chrono::high_resolution_clock::now();
        total_add += std::chrono::duration<double>(end_add - start_add).count();

        auto start_remove = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) {
            deque.removeLast();
        }
        auto end_remove = std::chrono::high_resolution_clock::now();
        total_remove += std::chrono::duration<double>(end_remove - start_remove).count();
    }

    double avg_add = total_add / RUNS;
    double avg_remove = total_remove / RUNS;

    std::cout << "| " << std::left << std::setw(13) << N
              << "| " << std::fixed << std::setprecision(6) << std::setw(13) << avg_add
              << "| " << std::setw(13) << avg_remove
              << "| " << std::setw(13) << (avg_add + avg_remove) << "|" << std::endl;
}

int main() {
    std::vector<long long> sizes = {1000, 10000, 100000, 1000000, 10000000};

    std::cout << "\n      CMSC 123 - DEQUE BENCHMARK (MyArrayDeque)\n" << std::endl;

    print_border();
    std::cout << "| " << std::left << std::setw(13) << "Elements" 
              << "| " << std::setw(13) << "Avg AddFirst" 
              << "| " << std::setw(13) << "Avg RemLast" 
              << "| " << std::setw(13) << "Total (sec)" << "|" << std::endl;
    print_border();

    for (long long n : sizes) {
        run_regular_benchmark(n);
    }

    print_border();

    return 0;
}