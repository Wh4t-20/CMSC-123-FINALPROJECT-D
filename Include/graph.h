#pragma once
#include <cstddef>
#include <memory>
#include "list.h"

template <typename T>
struct Graph
{
    virtual void addEdge(const size_t i, const size_t j) = 0; 

    virtual void removeEdge(const size_t i, const size_t j) = 0; 

    virtual bool checkEdge(const size_t i, const size_t j) const = 0; 

    virtual std::unique_ptr<List<T>> outEdges(size_t i) = 0;
    
    virtual std::unique_ptr<List<T>> inEdges(size_t i) = 0;
};