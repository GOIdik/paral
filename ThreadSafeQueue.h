#pragma once
#include <queue>
#include "LockGuardWinAPI.h"

struct Pair
{
    int** matrix;
    int start;
    int count;
};

class ThreadSafeQueue
{
private:
    std::queue<Pair> queue;
    HANDLE semaphore;

public:
    ThreadSafeQueue();
    ~ThreadSafeQueue();

    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;

    void push(Pair elem);
    bool try_pop(Pair& elem);
    bool empty();
};
