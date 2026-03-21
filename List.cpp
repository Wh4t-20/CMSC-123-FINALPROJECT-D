#include <iostream>
#include <chrono>
#include <iomanip>
#include "../src/dllist.h"
#include "../src/arraydeque.h"

using namespace std;
using namespace std::chrono;

void test_list(int N) {
    ArrayDeque<int> ad;
    DLList<int> dll;

    cout << "Benchmarking Lists (N = " << N << ")" << endl;
    cout << "----------------------------------------------" << endl;

    // --- Array Deque ---
    auto start = high_resolution_clock::now();
    for(int i = 0; i < N; i++) ad.add(0, i);
    auto end = high_resolution_clock::now();
    double ad_time = duration<double>(end - start).count();

    // --- DLList ---
    start = high_resolution_clock::now();
    for(int i = 0; i < N; i++) dll.add(0, i);
    end = high_resolution_clock::now();
    double dll_time = duration<double>(end - start).count();

    cout << left << setw(20) << "ArrayDeque (Front Add): " << ad_time << "s" << endl;
    cout << left << setw(20) << "DLList (Front Add):     " << dll_time << "s" << endl;
    cout << "----------------------------------------------" << endl;
}

int main() {
    test_list(50000);
    return 0;
}