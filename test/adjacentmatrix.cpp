#include <iostream>
#include <cassert>
#include <stdexcept>
#include "../src/adjacentmatrix.h" 
#include <chrono> 

using namespace std::chrono;
using namespace std;

void test_function()
{
    std::cout << "Test " << std::endl;
    
    adjacencyMatrix<int> graph(10); 

    std::cout << "Testing addEdge and checkEdge functions" << std::endl;
    std::cout << "Add edge (0,1)" << std::endl;
    graph.addEdge(0, 1);
    std::cout << "Add edge (0,4)" << std::endl;
    graph.addEdge(0, 4);
    std::cout << "Add edge (3,2)" << std::endl;
    graph.addEdge(3, 2);

    graph.display();

    std::cout << "Check if edge (0, 1) exists: " << graph.checkEdge(0, 1) << std::endl;
    std::cout << "Check if edge (0, 4) exists: " << graph.checkEdge(0, 4) << std::endl;
    std::cout << "Check if edge (3, 2) exists: " << graph.checkEdge(3, 2) << std::endl;
    std::cout << "Check if edge (1, 0) exists: " << graph.checkEdge(1, 0) << std::endl;

    std::cout << "Test test" << std::endl;
    std::cout << "Removing edge (0, 1)" << std::endl;
    graph.removeEdge(0, 1);
    std::cout << "Check if edge (0, 1) exists: " << graph.checkEdge(0, 1) << std::endl;


    auto out0 = graph.outEdges(0);
    std::cout << "Connections of index 0: ";
    for (size_t i = 0; i < out0->size(); i++)
    {
        std::cout << out0->get(i) << " ";
    }
    std::cout << std::endl;

    auto in2 = graph.inEdges(2);
    std::cout << "Connections towards index 2: ";
    for (size_t i = 0; i < in2->size(); i++)
    {
        std::cout << in2->get(i) << " ";
    }
    std::cout << std::endl;

    auto in0 = graph.inEdges(0);
    std::cout << "Connections towards index 0: ";
    for (size_t i = 0; i < in0->size(); i++)
    {
        std::cout << in0->get(i) << " ";
    }
    std::cout << std::endl;

}

int main()
{
    const int num_runs = 100;
    double total_duration = 0.0;

    std::cout << "Total iterations: " << num_runs << "\n" << std::endl;

 
    for (int i = 0; i < num_runs; ++i) 
    {
        auto start = high_resolution_clock::now();
            
        test_function();
            
        auto stop = high_resolution_clock::now();
        duration<double> run_duration = stop - start;
        total_duration += run_duration.count();
            
    }

    double average_duration = total_duration / num_runs;

    std::cout << "Total execution time: " << total_duration << " seconds" << std::endl;
    std::cout << "Average execution time: " << average_duration << " seconds" << std::endl;

    return 0;
}