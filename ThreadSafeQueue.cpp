
#include "ThreadSafeQueue.h"
#include <stdexcept>

ThreadSafeQueue::ThreadSafeQueue()
{
    semaphore = CreateSemaphore(nullptr, 1, 1, nullptr);

    if (semaphore == nullptr)
        throw std::runtime_error("Semaphore creation failed");
}

ThreadSafeQueue::~ThreadSafeQueue()
{
    CloseHandle(semaphore);
}

void ThreadSafeQueue::push(Pair elem)
{
    LockGuardWinAPI locker(semaphore);

    queue.push(elem);
}

bool ThreadSafeQueue::try_pop(Pair& elem)
{
    bool result{ false };

    LockGuardWinAPI locker(semaphore);

    if (!queue.empty())
    {
        result = true;
        elem = queue.front();
        queue.pop();
    }

    return result;
}

bool ThreadSafeQueue::empty()
{
    LockGuardWinAPI locker(semaphore);

    return queue.empty();
}
