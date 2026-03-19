#include "meldableheap.h"
#include <chrono>
#include <vector>

int main() {
    MeldableHeap<int> mh;

    auto atart = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000000; i++) {
        mh.add(rand() % 1000000);
    }
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end - atart;
    std::cout << "MeldableHeap: 100k inserts in " << elapsed.count() << "s" << std::endl;

    return 0;
}