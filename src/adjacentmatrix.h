#include <iostream> 
#include "../Include/graph.h"
#include <memory>
#include <vector>
#include "arraydeque.h"

template <typename T> 
class adjacencyMatrix : public Graph<T>
{
    size_t nCount;
    
    std::vector<bool> matrix;

    void checkBounds(size_t i, size_t j) const {
        if (i >= nCount || j >= nCount)
            throw std::out_of_range("Node out of bounds");
    }
    public: 

        adjacencyMatrix(size_t n) : nCount(n), matrix(n * n, false)
    {
        matrix = new bool *[nCount];
        for (size_t i = 0; i < nCount; i++)
        {
            matrix[i] = new bool[nCount]();
        }
    }

    ~adjacencyMatrix()
    {
        for (size_t i = 0; i < nCount; i++)
        {
            delete[] matrix[i];
        }
        delete[] matrix;
    }

    void addEdge(const size_t i, const size_t j) override
    {
        checkBounds(i, j);
        matrix[i * nCount + j] = true;    
    }

    void removeEdge(const size_t i, const size_t j) override
    {
        checkBounds(i, j);
        matrix[i * nCount + j] = false;    
    }

    bool hasEdge(const size_t i, const size_t j) const override
    {
        checkBounds(i, j);
        return matrix[i * nCount + j];
    }

    std::unique_ptr<List<T>> outEdges(size_t i) override {
        checkBounds(i, 0);
        auto out = std::make_unique<ArrayDeque<T>>();
        for (size_t j = 0; j < nCount; j++)
            if (matrix[i * nCount + j])
                out->add(out->size(), j);
        return out;
    }
 
    std::unique_ptr<List<T>> inEdges(size_t i) override {
        checkBounds(i, 0);
        auto in = std::make_unique<ArrayDeque<T>>();
        for (size_t j = 0; j < nCount; j++)
            if (matrix[j * nCount + i])
                in->add(in->size(), j);
        return in;
    }

    void display() const
    {
        for (size_t i = 0; i < nCount; i++)
        {
            for (size_t j = 0; j < nCount; j++)
            {
                std::cout << matrix[i * nCount + j] << " ";
            }
            std::cout << '\n';
        }
    }

};
