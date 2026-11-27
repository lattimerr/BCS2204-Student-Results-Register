#include "StudentResultsRegister.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using Clock = std::chrono::steady_clock;

struct BenchmarkRecord { std::size_t id{}; double mark{}; };

template <typename SortFunction>
double averageMilliseconds(const BenchmarkRecord* source, std::size_t n, SortFunction sortFunction) {
    double total = 0.0;
    for (int repetition = 0; repetition < 3; ++repetition) {
        BenchmarkRecord* work = new BenchmarkRecord[n];
        for (std::size_t i = 0; i < n; ++i) work[i] = source[i];
        const auto start = Clock::now();
        sortFunction(work, n);
        const auto stop = Clock::now();
        total += std::chrono::duration<double, std::milli>(stop - start).count();
        delete[] work;
    }
    return total / 3.0;
}

int main() {
    const std::size_t sizes[] = {1000, 2000, 4000, 8000, 16000, 32000, 64000};
    std::mt19937 generator(24031644);
    std::uniform_real_distribution<double> marks(0.0, 100.0);
    auto byMark = [](const BenchmarkRecord& a, const BenchmarkRecord& b) { return a.mark < b.mark; };

    std::cout << "n,insertion_average_ms,insertion_ratio,merge_average_ms,merge_ratio\n";
    double previousInsertion = 0.0, previousMerge = 0.0;
    for (std::size_t n : sizes) {
        BenchmarkRecord* source = new BenchmarkRecord[n];
        for (std::size_t i = 0; i < n; ++i) {
            source[i].id = i;
            source[i].mark = marks(generator);
        }
        const double insertion = averageMilliseconds(source, n, [&](BenchmarkRecord* p, std::size_t count) {
            insertionSort(p, count, byMark);
        });
        const double merge = averageMilliseconds(source, n, [&](BenchmarkRecord* p, std::size_t count) {
            mergeSort(p, count, byMark);
        });
        const double insertionRatio = previousInsertion == 0.0 ? 0.0 : insertion / previousInsertion;
        const double mergeRatio = previousMerge == 0.0 ? 0.0 : merge / previousMerge;
        std::cout << n << ',' << std::fixed << std::setprecision(3) << insertion << ',';
        if (previousInsertion == 0.0) std::cout << "-"; else std::cout << insertionRatio;
        std::cout << ',' << merge << ',';
        if (previousMerge == 0.0) std::cout << "-"; else std::cout << mergeRatio;
        std::cout << '\n';
        previousInsertion = insertion;
        previousMerge = merge;
        delete[] source;
    }
}
