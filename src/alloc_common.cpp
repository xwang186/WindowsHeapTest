#include "alloc_common.h"
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <chrono>
#include <new>


// ---- Timer implementation ----
Timer::Timer() { reset(); }

void Timer::reset() {
    start_ = std::chrono::steady_clock::now();
}

double Timer::elapsed() const {
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(end - start_).count();
}


// An indirect call through a volatile function pointer makes the buffer
// escape. Otherwise an optimizer can remove the entire malloc/zero/free
// sequence, or replace it with calloc and skip touching most pages.
// The pointer is initialized once and never written by worker threads.
namespace {
using Fill = void* (*)(void*, int, size_t);
Fill volatile fill_buffer = &std::memset;
}

bool allocate_zero_free(size_t bytes) {
    void* p = std::malloc(bytes);
    if (!p) return false;
    fill_buffer(p, 0, bytes);
    std::free(p);
    return true;
}

Result run_allocation_test(size_t allocSize, size_t iterations) {
    Timer t;
    t.reset();

    for (size_t i = 0; i < iterations; ++i) {
        if (!allocate_zero_free(allocSize)) throw std::bad_alloc();
    }

    double total = t.elapsed();
    double avg = total / iterations * 1e6;
    return {allocSize / 1024, total, avg};
}

void print_table_header() {
    std::cout << "| Size (KiB) | Total Time (s) | Avg per cycle (us) |\n";
    std::cout << "|-----------|----------------|--------------------|\n";
}

void print_result(const Result& r) {
    std::cout << "| " << std::setw(9) << r.sizeKB
              << " | " << std::setw(14) << std::fixed << std::setprecision(6) << r.totalSec
              << " | " << std::setw(18) << std::fixed << std::setprecision(3) << r.avgUs
              << " |\n";
}

