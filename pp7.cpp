#include <iostream>
#include <omp.h>
#include <string>

const int ROW{ 5 };
const int COL{ 7 };
const int COUNT{ ROW * COL };
const int NTHREAD{ 4 };

void fillMatrix(int** pMatr, int pRow, int pCol)
{
    const int sampleRow[COL] =
    {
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

int digitContribution(int value)
{
    bool seen[10]{};
    bool hasRepeat = false;

    long long cur = value;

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
        return lastDigit;

    return 0;
}

int sum_nonparallel(int** matrix)
{
    int sum{};

    for (int index = 0; index < COUNT; ++index)
    {
        int row = index / COL;
        int col = index % COL;

        sum += digitContribution(matrix[row][col]);
    }

    return sum;
}

int sum_parallel(int** matrix)
{
    omp_set_num_threads(NTHREAD);

    int global_sum{};
    int CHUNK{ 10 };

#pragma omp parallel shared(matrix)
    {
        int local_sum{};

#pragma omp for schedule(dynamic, CHUNK)
        for (int index = 0; index < COUNT; ++index)
        {
            int row = index / COL;
            int col = index % COL;

            local_sum += digitContribution(
                matrix[row][col]
            );
        }

#pragma omp critical
        {
            std::cout << "thread: "
                << omp_get_thread_num()
                << ": " << local_sum << "\n";
        }

#pragma omp atomic
        global_sum += local_sum;
    }

    return global_sum;
}

int main()
{
    int** matrix = new int* [ROW];

    for (int i = 0; i < ROW; ++i)
    {
        matrix[i] = new int[COL];
    }

    fillMatrix(matrix, ROW, COL);

    std::cout << "sum nonparallel: "
        << sum_nonparallel(matrix) << "\n";

    std::cout << "sum parallel: "
        + std::to_string(sum_parallel(matrix))
        + "\n";

    for (int i = 0; i < ROW; ++i)
    {
        delete[] matrix[i];
    }

    delete[] matrix;

    return 0;
}