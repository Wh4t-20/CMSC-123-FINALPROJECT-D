#include <iostream>
#include <unordered_set>
#include <chrono>
#include <vector>
#include <random>
#include <iomanip>
#include "../src/chainedhashtable.h"

using namespace std;
using namespace std::chrono;

vector<double> generateData(size_t n) {
    vector<double> data;
    data.reserve(n);
    mt19937_64 rng(42); 
    uniform_real_distribution<double> dist(0.0, 1e9);

    for (size_t i = 0; i < n; i++) {
        data.push_back(dist(rng));
    }
    return data;
}

template<typename SetType>
void benchmark(const vector<double>& data, const string& name) {
    SetType s;
    size_t num_runs = data.size();
    cout << "Benchmark with " << num_runs << " Iterations" << endl;
    cout << "=======================================\n";
    cout << "PERFROMANCE SUMMARY \n";
    cout << "=======================================\n";

    // INSERT
    auto start = high_resolution_clock::now();
    for (const auto& x : data) {
        s.add(x);
    }
    auto end = high_resolution_clock::now();
    auto total_ins = duration_cast<nanoseconds>(end - start).count();
    
    // SEARCH
    start = high_resolution_clock::now();
    for (const auto& x : data) {
        try { s.find(x); } catch (...) {}
    }
    end = high_resolution_clock::now();
    auto total_search = duration_cast<nanoseconds>(end - start).count();

    // DELETE
    start = high_resolution_clock::now();
    for (const auto& x : data) {
        try { s.remove(x); } catch (...) {}
    }
    end = high_resolution_clock::now();
    auto total_del = duration_cast<nanoseconds>(end - start).count();

    // Format
    auto print_row = [&](string op, long long total_ns) {
        double avg = static_cast<double>(total_ns) / num_runs;
        cout << left << setw(10) << op 
             << "Total: " << setw(8) << total_ns / 1000000 << " ms | "
             << "Avg: " << fixed << setprecision(2) << avg << " ns/operations\n";
    };

    print_row("Insert", total_ins);
    print_row("Search", total_search);
    print_row("Delete", total_del);
    cout << "=======================================\n";
}



int main() {
    size_t Num = 1000000; 

    cout << "Add " << Num << " inputs\n";
    vector<double> data = generateData(Num);

    benchmark<ChainedHashTable<double>>(data, "ChainedHashTable");

    return 0;
}