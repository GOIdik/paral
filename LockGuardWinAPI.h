#pragma once
#include <Windows.h>

class LockGuardWinAPI
{
private:
    HANDLE semaphore;

public:
    LockGuardWinAPI(HANDLE sem);
    ~LockGuardWinAPI();

    LockGuardWinAPI(const LockGuardWinAPI&) = delete;
    LockGuardWinAPI& operator=(const LockGuardWinAPI&) = delete;
};
