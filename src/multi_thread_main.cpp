#include "alloc_common.h"
#include <charconv>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string_view>
#include <thread>
#include <vector>

struct ThreadStats {
    double seconds = 0;
    size_t completed = 0;
};

static bool positive_count(std::string_view value, size_t& result) {
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, result);
    return parsed.ec == std::errc{} && parsed.ptr == end && result > 0;
}

int main(int argc, char** argv) try {
    constexpr size_t minKiB = 150, maxKiB = 300, stepKiB = 10;
    constexpr size_t sizeCount = (maxKiB - minKiB) / stepKiB + 1;
    size_t threadCount = 8, iterations = 2'000'000;
    for (int i = 1; i < argc; i += 2) {
        const std::string_view key(argv[i]);
        const bool threads = key == "--threads" || key == "-t";
        if (i + 1 == argc || (!threads && key != "--iterations") ||
            !positive_count(argv[i + 1], threads ? threadCount : iterations)) {
            std::cerr << "Usage: alloc_benchmark_multi [--threads N] [--iterations N]\n"
                         "Both counts must be positive integers. Iterations are per thread.\n";
            return 2;
        }
    }
    if (iterations > std::numeric_limits<size_t>::max() / threadCount) {
        std::cerr << "Total iteration count exceeds size_t.\n";
        return 2;
    }
    std::cout << "Threads: " << threadCount << "\nIterations per thread: " << iterations
              << "\nAllocation sizes: " << minKiB << "-" << maxKiB
              << " KiB (step " << stepKiB << " KiB)\n";

    std::vector<ThreadStats> stats(threadCount);
    std::vector<std::thread> workers;
    workers.reserve(threadCount);
    Timer wall;
    try {
        for (size_t t = 0; t < threadCount; ++t) {
            workers.emplace_back([&, t] {
                Timer timer;
                size_t i = 0;
                for (; i < iterations; ++i) {
                    const auto sizeKiB = minKiB + (i % sizeCount) * stepKiB;
                    if (!allocate_zero_free(sizeKiB * 1024)) break;
                }
                stats[t] = {timer.elapsed(), i};
            });
        }
    } catch (...) {
        for (auto& worker : workers) worker.join();
        throw;
    }
    for (auto& worker : workers) worker.join();
    const double wallSeconds = wall.elapsed();
    double workerSeconds = 0;
    size_t completed = 0;
    for (const auto& s : stats) {
        workerSeconds += s.seconds;
        completed += s.completed;
    }
    const size_t expected = threadCount * iterations;
    if (completed != expected || wallSeconds <= 0 || workerSeconds <= 0) {
        std::cerr << "Incomplete run or insufficient timer resolution: "
                  << completed << " of " << expected << " cycles completed.\n";
        return 1;
    }
    std::cout << "\n=== Summary ===\nTotal allocations: " << completed
              << std::fixed << std::setprecision(3)
              << "\nMean worker time per cycle (us): " << workerSeconds * 1e6 / completed
              << std::setprecision(6) << "\nWall-clock time (s): " << wallSeconds
              << std::setprecision(1) << "\nThroughput (cycles/s): " << completed / wallSeconds << '\n';
    return 0;
} catch (const std::exception& e) {
    std::cerr << "Cannot run benchmark: " << e.what() << '\n';
    return 1;
}
