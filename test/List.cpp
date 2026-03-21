#include <iostream>
#include <chrono>
#include <iomanip>
#include "../src/arraydeque.h"
#include "../src/dllist.h"

using namespace std;
using namespace std::chrono;

int main() {
    int N = 1000000;
    ArrayDeque<int> ad;
    DLList<int> dll;

    // ArrayDeque Benchmark
    auto start1 = high_resolution_clock::now();
    for(int i = 0; i < N; i++) ad.add(ad.size(), i); 
    auto end1 = high_resolution_clock::now();
    double adTime = duration_cast<milliseconds>(end1 - start1).count();

    // DLList Benchmark
    auto start2 = high_resolution_clock::now();
    for(int i = 0; i < N; i++) dll.add(dll.size(), i);
    auto end2 = high_resolution_clock::now();
    double dllTime = duration_cast<milliseconds>(end2 - start2).count();

    cout << "| arrayDeque        | addTail        | 1,000,000    | " << adTime << " |" << endl;
    cout << "| doublyLinkedList  | addTail        | 1,000,000    | " << dllTime << " |" << endl;

    return 0;
}