#include "LockGuardWinAPI.h"
#include <stdexcept>

LockGuardWinAPI::LockGuardWinAPI(HANDLE sem)
{
    semaphore = sem;

    if (WaitForSingleObject(semaphore, INFINITE) != WAIT_OBJECT_0)
        throw std::runtime_error("Semaphore wait failed");
}

LockGuardWinAPI::~LockGuardWinAPI()
{
    ReleaseSemaphore(semaphore, 1, nullptr);
}
