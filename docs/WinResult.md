# Windows results (historical)

> These measurements predate the loop and counter fixes. The old summary
> counted the threads twice. At eight threads and 2,000,000 iterations each,
> the planned total was 16,000,000. The printed count below is retained as
> recorded. The mean used the sum of per-thread counts only once. Optimizing
> compilers could remove the old work loop, so timing comparisons need a
> fresh run and a check of the generated code. See the [current method](../Readme.md).


## Env
**Compiler**: Microsoft (R) C/C++ Optimizing Compiler Version 19.50.35717 for x64   
**Compile Mode**: RelWithDebInfo  
**CPU**: 12th Gen Intel(R) Core(TM) i9-12900K (3.20 GHz)  
**Storage**: Samsung SSD 980 PRO 2TB  
**OS Version**: Windows 25H2
**ucrtbase.dll version**: 10.0.26100.7019  

## Perf Data  (Single Thread)
| Size (KB) | Total Time (s) | Avg per alloc (us) |
|-----------|----------------|--------------------|
|        1 |   0.004781 |      0.048 |
|        2 |   0.004085 |      0.041 |
|        4 |   0.004134 |      0.041 |
|        8 |   0.005770 |      0.058 |
|       12 |   0.009403 |      0.094 |
|       16 |   0.014372 |      0.144 |
|       20 |   0.014773 |      0.148 |
|       24 |   0.015665 |      0.157 |
|       32 |   0.019171 |      0.192 |
|       48 |   0.041476 |      0.415 |
|       64 |   0.089960 |      0.900 |
|       80 |   0.110009 |      1.100 |
|       96 |   0.129854 |      1.299 |
|      112 |   0.151457 |      1.515 |
|      128 |   0.169945 |      1.699 |
|      160 |   0.210155 |      2.102 |
|      192 |   0.250094 |      2.501 |
|      224 |   0.289287 |      2.893 |
|      256 |   0.329215 |      3.292 |
|      320 |   0.409916 |      4.099 |
|      384 |   0.490963 |      4.910 |
|      448 |   0.568626 |      5.686 |
|      512 |   0.649884 |      6.499 |
|      640 |   0.803586 |      8.036 |
|      768 |   0.965950 |      9.660 |
|      896 |   1.125755 |     11.258 |
|     1024 |  22.632368 |    226.324 |

## Perf Data (Multiple Thread)

Allocation sizes: 150-300 KB (step 10 KB)

=== Summary ===
Threads: 8
Total allocations: 128000000
Average per alloc (us): 10.018
Wall-clock time (s): 20.127
