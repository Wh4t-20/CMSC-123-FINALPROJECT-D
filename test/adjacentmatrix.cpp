#include <iostream>
#include <cassert>
#include <stdexcept>
#include <iomanip>
#include "../src/adjacentmatrix.h" 
#include <chrono> 

using namespace std::chrono;
using namespace std;

double total_add_time = 0;
double total_remove_time = 0;
double total_check_time = 0;

void test_function_silent()
{
    adjacencyMatrix<int> graph(10); 

    auto start_add = high_resolution_clock::now();
    graph.addEdge(0, 1);
    graph.addEdge(0, 4);
    graph.addEdge(3, 2);
    auto stop_add = high_resolution_clock::now();
    total_add_time += duration<double>(stop_add - start_add).count();

    auto start_remove = high_resolution_clock::now();
    graph.removeEdge(0, 1);
    auto stop_remove = high_resolution_clock::now();
    total_remove_time += duration<double>(stop_remove - start_remove).count();


    auto start_check = high_resolution_clock::now();
    bool exists = graph.checkEdge(0, 4); 
    auto stop_check = high_resolution_clock::now();
    total_check_time += duration<double>(stop_check - start_check).count();
    auto out0 = graph.outEdges(0);
    auto in2 = graph.inEdges(2);
    auto in0 = graph.inEdges(0);
}

int main()
{
    const int num_runs = 1000000; 
    double total_duration = 0.0;

    cout << "Benchmark with " << num_runs << " Iterations" << endl;

    auto total_start = high_resolution_clock::now();

    for (int i = 0; i < num_runs; ++i) 
    {
        test_function_silent();
    }

    auto total_stop = high_resolution_clock::now();
    total_duration = duration<double>(total_stop - total_start).count();

    cout << fixed << setprecision(10);
    cout << "========================================" << endl;
    cout << "PERFORMANCE SUMMARY" << endl;
    cout << "========================================" << endl;
    cout << "Total execution time:    " << total_duration << " s" << endl;
    cout << "Average per iteration:   " << (total_duration / num_runs) << " s" << endl;
    cout << "----------------------------------------" << endl;
    
    cout << "Avg time per addEdge:      " << (total_add_time / (num_runs * 3)) << " s" << endl;
    cout << "Total time per addEdge:    " << (total_add_time ) << " s" << endl;
    cout << "Avg time per removeEdge:   " << (total_remove_time / num_runs) << " s" << endl;
    cout << "Total time per removeEdge: " << (total_remove_time) << " s" << endl;
    cout << "Total time per checkEdge:  " << (total_check_time) << " s" << endl;
    cout << "Avg time per checkEdge:    " << (total_check_time / num_runs) << " s" << endl;


    cout << "========================================" << endl;

    return 0;
}