# Heap allocation and zeroing benchmark

How does the cost of allocating, clearing and freeing a buffer change with
buffer size and worker count? This C++17 benchmark was written to investigate
Windows heap behavior. It can also run on Linux. It measures the entire
cycle, including the cost of touching memory and an indirect function call.

## Build and check

Use CMake 4.1 or later and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Windows with a Visual Studio generator, run the programs from
`build/Release` with the `.exe` suffix. For a single-config generator:

```sh
./build/alloc_benchmark_multi --threads 3 --iterations 17
./build/alloc_benchmark_multi --threads 8 --iterations 10000
./build/alloc_benchmark
```

The first command should report 51 allocations. The multi-thread program
rotates through 150 to 300 KiB in 10 KiB steps. Each worker owns one live
buffer at a time. The defaults (8 workers, 2,000,000 iterations per worker)
request 16,000,000 cycles and write about 3.7 TB in total. Start with a
small run. The single-thread sweep covers 1 to 1024 KiB, with 100,000
iterations at each size. Its workload differs from the multi-thread loop.
Use the latter with `-t 1` as the baseline for a scaling test.

## Read the results

- A completed cycle is one successful malloc, a full memset and a free.
  The volatile function pointer used for the fill makes the buffer escape
  an otherwise removable loop. Verify the work in optimized builds with
  disassembly or a profiler, especially after changing compiler or flags.
- Mean worker time per cycle divides summed worker time by completed cycles.
  Aggregate throughput uses elapsed wall time, including thread launch and join.
  Workers start as they are created. Very short runs are for correctness checks.
- To compare systems, record build flags, OS, runtime allocator, CPU, thread
  count and sizes. Repeat runs. A step in the timing curve alone cannot
  identify the underlying allocation mechanism or a lock bottleneck.

## Historical measurements

The [Windows](docs/WinResult.md) and [Linux](docs/LinuxResult.md) logs
predate the fix. Earlier builds multiplied by the worker count twice in the
allocation total, and an optimizer could eliminate the memory operations.
The original timings are preserved for reference. Run the corrected code
before drawing performance conclusions. This standalone experiment has no
GPU simulator workload and cannot reproduce an application-level speedup.
