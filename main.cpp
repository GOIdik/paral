
#include <iostream>
#include <chrono>
#include <thread>
#include <functional>
#include <string>
#include "ThreadSafeQueue.h"

const int ROW{ 5 };
const int COL{ 7 };
const int COUNT{ ROW * COL };
const int NTHREAD{ 4 };

ThreadSafeQueue TSQ;

HANDLE sem_task;
HANDLE sem_console;

void fillMatrix(int** pMatr, int pRow, int pCol)
{
    const int sampleRow[COL] = {
        121, 345, 77, 404, 123, 565, 1213
    };

    for (int i = 0; i < pRow; ++i)
    {
        for (int j = 0; j < pCol; ++j)
        {
            pMatr[i][j] = sampleRow[j];
        }
    }
}

int sumPart(int** matrix, int start, int count)
{
    int result{};

    for (int index = start; index < start + count; ++index)
    {
        int row = index / COL;
        int col = index % COL;

        bool seen[10]{};
        bool hasRepeat = false;

        long long cur = matrix[row][col];

        if (cur < 0)
            cur = -cur;

        int lastDigit = cur % 10;

        while (cur > 0)
        {
            int digit = cur % 10;

            if (seen[digit])
            {
                hasRepeat = true;
                break;
            }

            seen[digit] = true;
            cur /= 10;
        }

        if (hasRepeat)
            result += lastDigit;
    }

    return result;
}

void sumThread(long& global_sum)
{
    Pair pair{};
    int local_sum{};

    while (TSQ.try_pop(pair))
    {
        local_sum += sumPart(
            pair.matrix,
            pair.start,
            pair.count
        );

        std::this_thread::sleep_for(
            std::chrono::milliseconds(1)
        );

        {
            LockGuardWinAPI locker_console(sem_console);

            std::cout << "ID: "
                << std::this_thread::get_id()
                << " | Start: " << pair.start
                << " | Count: " << pair.count
                << " | Local sum: " << local_sum
                << '\n';
        }
    }

    {
        LockGuardWinAPI locker_task(sem_task);

        global_sum += local_sum;
    }
}

long sum_parallel(int** matrix)
{
    int chunk{ 10 };

    for (int start = 0; start < COUNT; start += chunk)
    {
        int count = start + chunk < COUNT
            ? chunk
            : COUNT - start;

        TSQ.push(Pair{ matrix, start, count });
    }

    std::thread thr[NTHREAD - 1];
    long global_sum{};

    for (int i = 0; i < NTHREAD - 1; ++i)
    {
        thr[i] = std::thread(
            sumThread,
            std::ref(global_sum)
        );
    }

    sumThread(global_sum);

    for (int i = 0; i < NTHREAD - 1; ++i)
    {
        thr[i].join();
    }

    return global_sum;
}

int main()
{
    sem_task = CreateSemaphore(nullptr, 1, 1, nullptr);
    sem_console = CreateSemaphore(nullptr, 1, 1, nullptr);

    if (sem_task == nullptr || sem_console == nullptr)
    {
        if (sem_task != nullptr)
            CloseHandle(sem_task);

        if (sem_console != nullptr)
            CloseHandle(sem_console);

        return 1;
    }

    std::cout << "mainID: "
        << std::this_thread::get_id()
        << '\n';

    int** matrix = new int* [ROW];

    for (int i = 0; i < ROW; ++i)
    {
        matrix[i] = new int[COL];
    }

    fillMatrix(matrix, ROW, COL);

    std::cout << "sum nonparallel: "
        << sumPart(matrix, 0, COUNT)
        << '\n';

    std::cout << "sum parallel: "
        + std::to_string(sum_parallel(matrix))
        + "\n";

    for (int i = 0; i < ROW; ++i)
    {
        delete[] matrix[i];
    }

    delete[] matrix;

    CloseHandle(sem_task);
    CloseHandle(sem_console);

    return 0;
}
