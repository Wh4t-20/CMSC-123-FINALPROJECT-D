#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>
#include "../src/SLList.h" 

const int RUNS = 5;

void run_fifo_benchmark_styled(long long N) {
    double total_enqueue = 0.0;
    double total_dequeue = 0.0;

    for (int run = 0; run < RUNS; run++) {
        SLList<int> queue;

        auto start_enq = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) queue.add(i);
        auto end_enq = std::chrono::high_resolution_clock::now();

        auto start_deq = std::chrono::high_resolution_clock::now();
        for (long long i = 0; i < N; i++) queue.remove();
        auto end_deq = std::chrono::high_resolution_clock::now();

        total_enqueue += std::chrono::duration<double>(end_enq - start_enq).count();
        total_dequeue += std::chrono::duration<double>(end_deq - start_deq).count();
    }

    double avg_enq = total_enqueue / RUNS;
    double avg_deq = total_dequeue / RUNS;

    std::cout << "| " << std::left << std::setw(13) << N
              << "| " << std::fixed << std::setprecision(6) << std::setw(13) << avg_enq
              << "| " << std::setw(13) << avg_deq
              << "| " << std::setw(13) << (avg_enq + avg_deq) << "|" << std::endl;
}

int main() {
    std::vector<long long> sizes = {1000, 10000, 100000, 1000000, 10000000};

    std::cout << "\n      CMSC 123 - FIFO QUEUE BENCHMARK (SLList)\n" << std::endl;

    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;
    
    std::cout << "| " << std::left << std::setw(13) << "N Elements" 
              << "| " << std::setw(13) << "Avg Enqueue" 
              << "| " << std::setw(13) << "Avg Dequeue" 
              << "| " << std::setw(13) << "Total (sec)" << "|" << std::endl;
    
    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;

    for (long long n : sizes) {
        run_fifo_benchmark_styled(n);
    }

    std::cout << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::string(14, '-') << "+" << std::endl;

    return 0;
}