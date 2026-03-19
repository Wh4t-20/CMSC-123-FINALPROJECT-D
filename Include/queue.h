#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class PriorityQueue{
public:
    virtual ~PriorityQueue() {}

    virtual void add(T x) = 0;
    
    virtual T remove() = 0;

    virtual int size() = 0;
};

#endif