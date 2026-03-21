#include <iostream>
#include <chrono>
#include <iomanip>
#include "../src/meldableheap.h"

using namespace std;
using namespace std::chrono;

int main() {
    int N = 1000000;
    MeldableHeap<int> mh;

    auto start = high_resolution_clock::now();
    for(int i = 0; i < N; i++) mh.add(i);
    auto end = high_resolution_clock::now();
    double addTime = duration_cast<milliseconds>(end - start).count();

    auto start2 = high_resolution_clock::now();
    for(int i = 0; i < N; i++) mh.remove();
    auto end2 = high_resolution_clock::now();
    double removeTime = duration_cast<milliseconds>(end2 - start2).count();

    cout << "| meldableHeap      | add            | 1,000,000    | " << addTime << " |" << endl;
    cout << "| meldableHeap      | remove         | 1,000,000    | " << removeTime << " |" << endl;

    return 0;
}