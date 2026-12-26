# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

Latest results: (Dec 26, 2026)
#### Here are the commits we used:
----
| Jsonifier: [4b90ac0](https://github.com/nihilai-collective/Jsonifier/commit/4b90ac0)  
| Glaze: [ee58258b](https://github.com/stephenberry/glaze/commit/ee58258b)  
| simdjson: [75070390e](https://github.com/simdjson/simdjson/commit/75070390e)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `AVX512` |
| **simdjson (ondemand)** | `icelake` |
| **Glaze** | utf8: `AVX512BW`, escape: `AVX2`, float: `SSE4.1`, struct-skip: `AVX512BW` |

> **How the sampling/convergence works (INTEL(R) XEON(R) PLATINUM 8573C-AVX512):**  
> The iterations grow geometrically (100 → 200 → 400 ...) up to a max of 100000.  
> Scores come from a trailing window of `max(iterations/10, 30)` (capped at 100000) over at most 5s.  
> The epoch that counts is whichever one has the lowest (RSE + epoch-over-epoch mean shift).  
> Converged means RSE ≤ 5% and mean shift ≤ 2.5%. Ties get called using Welch's t-test with Bessel-corrected variance.

---

##### The Test Variants
* **Standard vs. (Reused):** Standard builds, parses/serializes, and tears everything down every iteration. `(Reused)` keeps the buffer/object around across iterations and clears it outside the timed region, so you just see the raw parse/format throughput.
* **Document Sizes:** "Small" tests cap minified payloads at 5 KiB (via `GenerateSmallJson.py`), so dispatch/setup/small-alloc latency dominates instead of bulk SIMD throughput.
* **Sparse:** Same doc, only a few fields per record of the main arrays. Read only.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2187.6 | 0.319758 | 50.3825ms | 905 | 640 | 1018.56 | 394.531 | 0.276461 | 0.931288 | 1(Win) | true |
| Glaze | 1466.72 | 0.339425 | 67.1764ms | 905 | 320 | 1276.55 | 588.438 | 0.264831 | 1.42218 | 2(Loss) | true |
| simdjson (ondemand) | 278.376 | 0.447205 | 314.615ms | 905 | 2560 | 492137 | 3100.39 | 0.493957 | 7.78922 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 599.358 | 0.855391 | 148.025ms | 905 | 30 | 4551.72 | 1440 | 0 | 3.57768 | 1(Win) | true |
| Glaze | 64.1165 | 0.602971 | 1477.94ms | 905 | 2560 | 1.68652e+07 | 13461.1 | 0.113335 | 34.1098 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1525.88 | 0.66593 | 79.4174ms | 905 | 160 | 2270.05 | 565.625 | 0.332594 | 1.35782 | 1(Win) | true |
| Glaze | 361.497 | 0.267753 | 265.239ms | 905 | 40 | 1634.62 | 2387.5 | 0.0349162 | 5.98729 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 647.765 | 0.15558 | 271.714ms | 1811 | 160 | 2753.14 | 2666.25 | 0.0938527 | 3.32287 | 1(Win) | true |
| Glaze | 374.237 | 0.165496 | 464.994ms | 1811 | 40 | 2333.33 | 4615 | 0.180245 | 5.77805 | 2(Loss) | true |
| simdjson (ondemand) | 243.126 | 0.671689 | 764.374ms | 1811 | 640 | 1.45711e+06 | 7103.75 | 0.0748404 | 8.97724 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 346.48 | 0.282427 | 544.475ms | 1997 | 30 | 7229.89 | 5496.67 | 0.671551 | 6.2909 | 1(Win) | true |
| Glaze | 93.934 | 1.72103 | 1806.57ms | 1798 | 320 | 3.15834e+07 | 18254.4 | 0.629423 | 23.301 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 698.254 | 0.184186 | 316ms | 1997 | 80 | 2018.99 | 2727.5 | 0.0917431 | 3.08911 | 1(Win) | true |
| Glaze | 262.754 | 0.272934 | 689.711ms | 1798 | 4890 | 1.55134e+06 | 6525.91 | 0.322013 | 8.3045 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1113.66 | 1.97105 | 124.369ms | 1313 | 160 | 78584.5 | 1124.38 | 1.40924 | 1.91784 | 1(Win) | true |
| Glaze | 255.856 | 0.420966 | 477.751ms | 1313 | 2560 | 1.08661e+06 | 4894.06 | 1.62387 | 8.43091 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 238.396 | 0.798884 | 544.967ms | 1313 | 320 | 563442 | 5252.5 | 2.57361 | 9.10496 | -(Loss) | false |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 387.97 | 0.293256 | 329.359ms | 1313 | 40 | 3583.33 | 3227.5 | 0.0773994 | 5.60499 | 1(Win) | true |
| Glaze | 89.2915 | 0.859328 | 1401.36ms | 1313 | 640 | 9.2941e+06 | 14023.4 | 1.75275 | 24.4947 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 938.041 | 0.596473 | 144.169ms | 1313 | 2560 | 162296 | 1334.88 | 0.0907973 | 2.27807 | 1(Win) | true |
| Glaze | 416.697 | 0.236814 | 325.541ms | 1313 | 40 | 2025.64 | 3005 | 0.38674 | 5.19779 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 668.147 | 0.126986 | 683.265ms | 4215 | 80 | 4669.3 | 6016.25 | 0.434423 | 3.25939 | 1(Win) | true |
| Glaze | 443.617 | 0.302407 | 929.334ms | 4215 | 4890 | 3.67174e+06 | 9061.29 | 1.0557 | 4.92435 | 2(Loss) | true |
| simdjson (ondemand) | 410.038 | 0.21588 | 979.093ms | 4215 | 30 | 13436.8 | 9803.33 | 0.238582 | 5.32427 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1607.89 | 0.575356 | 275.53ms | 4215 | 30 | 6206.9 | 2500 | 0.942127 | 1.34725 | 1(Win) | true |
| Glaze | 701.984 | 0.730425 | 568.332ms | 4215 | 640 | 1.11962e+06 | 5726.25 | 0.591331 | 3.10773 | 2(Loss) | true |
| simdjson (ondemand) | 451.436 | 0.293526 | 915.417ms | 4215 | 4890 | 3.34046e+06 | 8904.34 | 0.660235 | 4.83627 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 788.449 | 0.642264 | 512.949ms | 4215 | 1280 | 1.37241e+06 | 5098.28 | 2.63597 | 2.76217 | -(Win) | false |
| Glaze | 275.828 | 0.167543 | 1516.85ms | 4215 | 30 | 17885.1 | 14573.3 | 0.591178 | 7.93292 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3250.84 | 0.702994 | 155.276ms | 4215 | 2560 | 193441 | 1236.52 | 0.626232 | 0.656266 | 1(Win) | true |
| Glaze | 990.769 | 1.42733 | 429.164ms | 4215 | 320 | 1.07311e+06 | 4057.19 | 0.100031 | 2.19542 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1105.5 | 0.192057 | 111.491ms | 1213 | 640 | 2584.87 | 1046.41 | 0.519905 | 1.92234 | 1(Win) | true |
| Glaze | 210.042 | 0.16431 | 473.305ms | 1213 | 40 | 3275.64 | 5507.5 | 0.318761 | 10.3172 | 2(Loss) | true |
| simdjson (ondemand) | 152.186 | 0.05713 | 589.01ms | 1213 | 160 | 3017.3 | 7601.25 | 1.16453 | 14.3252 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 365.692 | 0.385931 | 312.879ms | 1213 | 30 | 4471.26 | 3163.33 | 1.04275 | 5.94867 | 1(Win) | true |
| Glaze | 87.6718 | 0.317774 | 1367.15ms | 1213 | 4890 | 8.59702e+06 | 13194.7 | 0.749128 | 24.9483 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1152.49 | 0.150104 | 126.621ms | 1213 | 160 | 363.208 | 1003.75 | 0.124378 | 1.8433 | 1(Win) | true |
| Glaze | 430.44 | 0.237864 | 324.586ms | 1213 | 40 | 1634.62 | 2687.5 | 0.78125 | 5.01913 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 555.422 | 0.668212 | 8499.44ms | 94653 | 1280 | 1.5096e+09 | 162522 | 0.168395 | 3.94765 | 1(Win) | true |
| Glaze STATISTICAL TIE | 498.077 | 0.940711 | 9500.11ms | 94653 | 320 | 9.30119e+08 | 181233 | 0.489498 | 4.40244 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 492.407 | 0.583345 | 9528.51ms | 94653 | 1280 | 1.4638e+09 | 183320 | 0.348408 | 4.45309 | 2(Tie) | true |
| simdjson (ondemand) | 430.878 | 1.35176 | 5456.67ms | 94653 | 160 | 1.28316e+09 | 209498 | 1.02256 | 5.089 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1056.39 | 0.662538 | 5862.79ms | 94653 | 320 | 1.02564e+08 | 85450 | 0.488773 | 2.07485 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 812.705 | 0.86545 | 7008.48ms | 94653 | 80 | 7.39226e+07 | 111071 | 0.609606 | 2.69744 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 798.715 | 0.19847 | 7282.34ms | 94653 | 2560 | 1.288e+08 | 113017 | 0.31385 | 2.74487 | 2(Tie) | true |
| simdjson (ondemand) | 656.872 | 0.242712 | 8368.71ms | 94653 | 2560 | 2.84794e+08 | 137421 | 0.347313 | 3.33786 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7756.66 | 0.889392 | 1224.45ms | 94653 | 640 | 6.85624e+06 | 11637.5 | 0.469433 | 0.281845 | 1(Win) | true |
| Glaze | 2585.96 | 0.271826 | 3552.78ms | 94653 | 4890 | 4.40264e+07 | 34907 | 0.873221 | 0.847169 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7550.91 | 0.246793 | 1206.58ms | 94653 | 4890 | 4.25641e+06 | 11954.6 | 0.190205 | 0.288914 | 1(Win) | true |
| Glaze | 2946.1 | 0.445388 | 3203.81ms | 94653 | 640 | 1.19187e+07 | 30639.8 | 0.0515322 | 0.743051 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 735.087 | 1.07102 | 8464.91ms | 124597 | 160 | 4.79572e+08 | 161648 | 0.422446 | 2.98296 | 1(Win) | true |
| Glaze STATISTICAL TIE DID NOT CONVERGE | 641.959 | 1.34372 | 5017.58ms | 124597 | 80 | 4.94888e+08 | 185098 | 2.74279 | 3.41606 | -(Tie) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 632.818 | 0.321155 | 9728.33ms | 124597 | 2560 | 9.30949e+08 | 187771 | 0.0223893 | 3.46485 | 2(Tie) | true |
| simdjson (ondemand) | 526.627 | 0.435771 | 5768.65ms | 124597 | 1280 | 1.23747e+09 | 225634 | 0.394131 | 4.16386 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1235.07 | 0.281224 | 6432.9ms | 124597 | 1280 | 9.37015e+07 | 96209.2 | 1.07848 | 1.77497 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1002.47 | 0.490376 | 7541.35ms | 124597 | 320 | 1.08113e+08 | 118532 | 0.31366 | 2.18699 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 992.823 | 0.320819 | 7806.04ms | 124597 | 640 | 9.43563e+07 | 119684 | 0.950567 | 2.20824 | 2(Tie) | true |
| simdjson (ondemand) | 810.891 | 0.768584 | 8943.11ms | 124597 | 80 | 1.01476e+08 | 146536 | 1.00898 | 2.70375 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7076.56 | 0.262373 | 1839.84ms | 136037 | 4890 | 1.1314e+07 | 18333 | 0.971242 | 0.3092 | 1(Win) | true |
| Glaze | 2849.9 | 0.256761 | 4620.6ms | 136076 | 4890 | 6.68453e+07 | 45535.6 | 0.457164 | 0.768891 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7180.24 | 0.185266 | 1819.1ms | 136037 | 4890 | 5.47947e+06 | 18068.3 | 0.81836 | 0.304315 | 1(Win) | true |
| Glaze | 3164.6 | 0.17568 | 4167.99ms | 136076 | 4890 | 2.53792e+07 | 41007.5 | 0.267469 | 0.692019 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 895.197 | 0.321176 | 5168.77ms | 94653 | 640 | 6.7127e+07 | 100836 | 0.485024 | 2.44894 | 1(Win) | true |
| Jsonifier (two-stage) | 871.289 | 0.375777 | 5347.48ms | 94653 | 640 | 9.70029e+07 | 103603 | 0.636396 | 2.51629 | 2(Loss) | true |
| Glaze | 840.518 | 0.238867 | 5557.42ms | 94653 | 1280 | 8.42362e+07 | 107396 | 0.371867 | 2.60842 | 3(Loss) | true |
| simdjson (ondemand) | 693.51 | 0.27002 | 6668.88ms | 94653 | 2560 | 3.16225e+08 | 130161 | 0.209253 | 3.16132 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1427.84 | 0.420869 | 7640.7ms | 94653 | 640 | 4.53088e+07 | 63220 | 0.621411 | 1.53493 | 1(Win) | true |
| Jsonifier (two-stage) | 1266.22 | 0.275498 | 8301.57ms | 94653 | 4890 | 1.88625e+08 | 71289.7 | 0.60293 | 1.73101 | 2(Loss) | true |
| Glaze | 1245.23 | 0.627899 | 8460.18ms | 94653 | 160 | 3.3149e+07 | 72491.2 | 0.545352 | 1.76041 | 3(Loss) | true |
| simdjson (ondemand) | 930.617 | 0.785837 | 5327.94ms | 94653 | 160 | 9.29632e+07 | 96998.1 | 0.585246 | 2.35563 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1060.26 | 0.261184 | 5748.54ms | 124597 | 1280 | 1.09671e+08 | 112071 | 0.259365 | 2.06783 | 1(Win) | true |
| Jsonifier (two-stage) | 1010.14 | 0.238711 | 6133.51ms | 124597 | 1280 | 1.00926e+08 | 117632 | 0.20414 | 2.17039 | 2(Loss) | true |
| Glaze | 977.642 | 0.275687 | 6281.35ms | 124597 | 2560 | 2.87427e+08 | 121542 | 0.518209 | 2.24266 | 3(Loss) | true |
| simdjson (ondemand) | 900.904 | 0.167741 | 6796.93ms | 124597 | 2560 | 1.25308e+08 | 131895 | 0.10237 | 2.4336 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1589.2 | 0.360321 | 8876.02ms | 124597 | 640 | 4.64532e+07 | 74770.2 | 0.528198 | 1.37916 | 1(Win) | true |
| Jsonifier (two-stage) | 1479.03 | 0.6486 | 9551.84ms | 124597 | 320 | 8.6889e+07 | 80339.7 | 0.346151 | 1.4817 | 2(Loss) | true |
| Glaze | 1431.06 | 0.337628 | 5071.63ms | 124597 | 640 | 5.02986e+07 | 83032.8 | 0.0519103 | 1.5318 | 3(Loss) | true |
| simdjson (ondemand) | 1318.43 | 0.202074 | 5377.09ms | 124597 | 2560 | 8.49105e+07 | 90125.8 | 0.1305 | 1.66255 | 4(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 400.562 | 0.916902 | 8107.07ms | 2251027 | 80 | 1.93178e+11 | 5.35934e+06 | 1.19719 | 5.47484 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 398.016 | 1.302 | 8183.6ms | 2251027 | 40 | 1.9726e+11 | 5.39361e+06 | 0.197583 | 5.50996 | 1(Tie) | true |
| simdjson (ondemand) | 268.153 | 1.2035 | 5561.58ms | 2251027 | 30 | 2.7849e+11 | 8.00568e+06 | 0.571511 | 8.17878 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 250.149 | 0.800787 | 6285.35ms | 2251027 | 40 | 1.88911e+11 | 8.58188e+06 | 4.74547 | 8.76757 | -(Loss) | false |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 475.35 | 1.19635 | 8170.88ms | 2251027 | 80 | 2.33529e+11 | 4.51614e+06 | 0.997719 | 4.61332 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 469.306 | 0.968394 | 8343.98ms | 2251027 | 80 | 1.5698e+11 | 4.5743e+06 | 0.239054 | 4.67278 | 1(Tie) | true |
| simdjson (ondemand) DID NOT CONVERGE | 309.499 | 0.603809 | 5602.45ms | 2251027 | 40 | 7.01619e+10 | 6.93619e+06 | 2.94548 | 7.08613 | -(Loss) | false |
| Glaze DID NOT CONVERGE | 264.844 | 1.69489 | 6235.67ms | 2251027 | 40 | 7.54962e+11 | 8.1057e+06 | 3.44339 | 8.28107 | -(Loss) | false |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 740.163 | 0.322699 | 8449.59ms | 2090326 | 160 | 1.20861e+10 | 2.69331e+06 | 0.750985 | 2.96245 | 1(Win) | true |
| Glaze | 512.892 | 0.584543 | 5883.35ms | 2090234 | 30 | 1.54843e+10 | 3.88659e+06 | 0.0515182 | 4.27562 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 947.596 | 0.60981 | 6582.85ms | 2090326 | 40 | 6.58311e+09 | 2.10374e+06 | 1.50973 | 2.3139 | 1(Win) | true |
| Glaze | 701.459 | 0.585708 | 8722.05ms | 2090234 | 160 | 4.43269e+10 | 2.8418e+06 | 0.602615 | 3.126 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 912.206 | 1.14473 | 8494.93ms | 5373214 | 80 | 3.30809e+11 | 5.61748e+06 | 0.590113 | 2.40411 | 1(Win) | true |
| Jsonifier | 867.713 | 0.962673 | 9045.28ms | 5373214 | 40 | 1.29281e+11 | 5.90552e+06 | 0.414887 | 2.52742 | 2(Loss) | true |
| simdjson (ondemand) | 642.017 | 0.638326 | 5680.48ms | 5373214 | 40 | 1.03829e+11 | 7.98156e+06 | 1.52729 | 3.41604 | 3(Loss) | true |
| Glaze | 551.712 | 0.690155 | 6763.4ms | 5373214 | 40 | 1.6436e+11 | 9.288e+06 | 2.01138 | 3.9753 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1055.12 | 3.33151 | 8410.96ms | 5373214 | 30 | 7.85365e+11 | 4.85662e+06 | 0.386085 | 2.07839 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1028.72 | 0.938805 | 8958.91ms | 5373214 | 40 | 8.74756e+10 | 4.98125e+06 | 0.62891 | 2.13175 | 1(Tie) | true |
| simdjson (ondemand) | 721.497 | 0.48795 | 5603.77ms | 5373214 | 30 | 3.60306e+10 | 7.10231e+06 | 0.916383 | 3.03971 | 3(Loss) | true |
| Glaze | 573.317 | 2.25619 | 6756.32ms | 5373214 | 40 | 1.62664e+12 | 8.93798e+06 | 0.676448 | 3.82546 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1576.42 | 0.26769 | 6120.1ms | 6661989 | 40 | 4.65575e+09 | 4.03026e+06 | 1.59279 | 1.3911 | 1(Win) | true |
| Glaze | 840.579 | 0.423111 | 5287.64ms | 6661897 | 40 | 4.09079e+10 | 7.55822e+06 | 0.791285 | 2.60913 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2632.1 | 1.26447 | 7647.04ms | 6661989 | 40 | 3.72633e+10 | 2.4138e+06 | 1.70534 | 0.832959 | 1(Win) | true |
| Glaze | 2050.8 | 0.331917 | 9816.87ms | 6661897 | 30 | 3.17196e+09 | 3.09795e+06 | 0.870667 | 1.0692 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17722 | 0.21423 | 6513.09ms | 2251027 | 1280 | 8.61994e+07 | 121134 | 0.212958 | 0.12366 | 1(Win) | true |
| Glaze | 13192.2 | 0.122799 | 8511.76ms | 2251027 | 2560 | 1.02224e+08 | 162728 | 0.2297 | 0.166153 | 2(Loss) | true |
| Jsonifier (two-stage) | 7905.53 | 0.714494 | 7291.08ms | 2251027 | 40 | 1.50576e+08 | 271550 | 0.0539818 | 0.277241 | 3(Loss) | true |
| simdjson (ondemand) | 5704.73 | 0.641532 | 10003.8ms | 2251027 | 160 | 9.32499e+08 | 376310 | 0.0992212 | 0.384316 | 4(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17873.5 | 0.50192 | 6424.14ms | 2251027 | 320 | 1.16294e+08 | 120108 | 0.310056 | 0.122535 | 1(Win) | true |
| Glaze | 13363.5 | 0.173078 | 8356.44ms | 2251027 | 1280 | 9.89505e+07 | 160643 | 0.106278 | 0.16396 | 2(Loss) | true |
| Jsonifier (two-stage) | 8060.74 | 0.736844 | 7264.04ms | 2251027 | 80 | 3.08072e+08 | 266321 | 0.946176 | 0.271799 | 3(Loss) | true |
| simdjson (ondemand) | 5710.34 | 0.651053 | 9887.45ms | 2251027 | 40 | 2.39624e+08 | 375940 | 0.0770805 | 0.383799 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18159.4 | 0.160061 | 7297.49ms | 5373214 | 1280 | 2.61124e+08 | 282184 | 0.157281 | 0.120689 | 1(Win) | true |
| Glaze | 13958 | 0.601342 | 9574.08ms | 5373214 | 80 | 3.89902e+08 | 367122 | 0.128538 | 0.157064 | 2(Loss) | true |
| Jsonifier (two-stage) | 8627.78 | 0.699393 | 7703.64ms | 5373214 | 30 | 5.17648e+08 | 593930 | 0.330035 | 0.254053 | 3(Loss) | true |
| simdjson (ondemand) | 7357.21 | 0.556372 | 9121.42ms | 5373214 | 40 | 6.00665e+08 | 696500 | 2.13023 | 0.297896 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18166.1 | 1.01226 | 7309.75ms | 5373214 | 30 | 2.44596e+08 | 282080 | 0.513113 | 0.120575 | 1(Win) | true |
| Glaze | 13942.8 | 0.418571 | 9494.87ms | 5373214 | 160 | 3.7864e+08 | 367522 | 0.0299212 | 0.157156 | 2(Loss) | true |
| Jsonifier (two-stage) | 8616.77 | 0.298095 | 7650.61ms | 5373214 | 160 | 5.02815e+08 | 594689 | 0.0193416 | 0.254281 | 3(Loss) | true |
| simdjson (ondemand) | 7215.76 | 0.152287 | 9173.32ms | 5373214 | 640 | 7.48529e+08 | 710153 | 0.325058 | 0.303664 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1027.31 | 0.690467 | 5797.56ms | 500299 | 640 | 6.58149e+09 | 464439 | 1.85369 | 2.13467 | 1(Win) | true |
| Jsonifier (two-stage) | 822.029 | 0.938194 | 7666.34ms | 500299 | 30 | 8.89593e+08 | 580420 | 0.51433 | 2.66741 | 2(Loss) | true |
| Glaze | 579.306 | 0.29009 | 5297.97ms | 500299 | 160 | 9.13332e+08 | 823611 | 0.681126 | 3.78574 | 3(Loss) | true |
| simdjson (ondemand) | 395.685 | 0.680195 | 7420.66ms | 500299 | 320 | 2.15267e+10 | 1.20581e+06 | 0.434785 | 5.54208 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1279.98 | 0.410505 | 5619.55ms | 500299 | 160 | 3.74638e+08 | 372759 | 0.708873 | 1.71325 | 1(Win) | true |
| Jsonifier (two-stage) | 929.591 | 0.410633 | 7401.48ms | 500299 | 320 | 1.42145e+09 | 513260 | 0.653806 | 2.35851 | 2(Loss) | true |
| Glaze | 641.459 | 0.386016 | 5121.51ms | 500299 | 80 | 6.59512e+08 | 743808 | 0.791363 | 3.41898 | 3(Loss) | true |
| simdjson (ondemand) | 435.652 | 0.548621 | 7427.84ms | 500299 | 160 | 5.77623e+09 | 1.09519e+06 | 1.56464 | 5.03378 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6284.31 | 0.144888 | 7731.21ms | 500299 | 4890 | 5.9172e+07 | 75922.8 | 0.0169876 | 0.348801 | 1(Win) | true |
| Glaze | 2749.25 | 0.928648 | 9530ms | 500299 | 30 | 7.79212e+07 | 173547 | 0.817164 | 0.797506 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6287.99 | 0.188441 | 7749.93ms | 500299 | 2560 | 5.23389e+07 | 75878.4 | 0.37956 | 0.348475 | 1(Win) | true |
| Glaze | 2913.32 | 0.274001 | 8589.26ms | 500299 | 1280 | 2.57748e+08 | 163773 | 0.620874 | 0.752523 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1688.93 | 0.655943 | 8296.91ms | 1151920 | 80 | 1.45627e+09 | 650445 | 0.4366 | 1.29831 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1679.17 | 0.526917 | 8561.64ms | 1151920 | 80 | 9.50676e+08 | 654228 | 1.09794 | 1.3058 | 1(Tie) | true |
| Glaze | 972.02 | 0.798531 | 6930.16ms | 1151920 | 320 | 2.60632e+10 | 1.13018e+06 | 1.02199 | 2.25601 | 3(Loss) | true |
| simdjson (ondemand) | 827.435 | 0.540109 | 8419.3ms | 1151920 | 80 | 4.11368e+09 | 1.32766e+06 | 1.34344 | 2.65032 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1924.76 | 1.06044 | 8031.96ms | 1151920 | 40 | 1.46528e+09 | 570750 | 0.879028 | 1.13925 | 1(Win) | true |
| Jsonifier (two-stage) | 1824.2 | 0.842232 | 8556.06ms | 1151920 | 40 | 1.02902e+09 | 602212 | 0.317399 | 1.20192 | 2(Loss) | true |
| Glaze | 1075.5 | 0.440267 | 6859.25ms | 1151920 | 320 | 6.47147e+09 | 1.02144e+06 | 0.284107 | 2.03901 | 3(Loss) | true |
| simdjson (ondemand) | 881.698 | 1.02179 | 8264.75ms | 1151920 | 40 | 6.48314e+09 | 1.24596e+06 | 0.396848 | 2.48695 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2133.83 | 0.238164 | 8252.35ms | 1439562 | 640 | 1.50269e+09 | 643384 | 0.283651 | 1.02652 | 1(Win) | true |
| Glaze | 1045.51 | 0.567224 | 8238.44ms | 1439584 | 30 | 1.66435e+09 | 1.31313e+06 | 0.150305 | 2.09662 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7221.97 | 0.971422 | 9507.17ms | 1439562 | 30 | 1.02302e+08 | 190097 | 0.342508 | 0.303396 | 1(Win) | true |
| Glaze | 4359.53 | 0.742947 | 7995.47ms | 1439584 | 160 | 8.75852e+08 | 314918 | 0.277277 | 0.502882 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5345.08 | 0.31437 | 9099.65ms | 500299 | 640 | 5.03979e+07 | 89263.9 | 0.283143 | 0.410154 | 1(Win) | true |
| Jsonifier (two-stage) | 4745.05 | 0.155935 | 5212.05ms | 500299 | 2560 | 6.29369e+07 | 100552 | 0.149536 | 0.462033 | 2(Loss) | true |
| Glaze | 4187.58 | 0.658525 | 5845.74ms | 500299 | 160 | 9.00736e+07 | 113938 | 1.30582 | 0.523588 | 3(Loss) | true |
| simdjson (ondemand) | 3573.1 | 0.479533 | 6883.55ms | 500299 | 160 | 6.56034e+07 | 133532 | 0.12388 | 0.613659 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5506.97 | 0.148895 | 8774.94ms | 500299 | 2560 | 4.26024e+07 | 86639.8 | 0.119712 | 0.397844 | 1(Win) | true |
| Jsonifier (two-stage) | 4872.54 | 0.228475 | 5066.39ms | 500299 | 1280 | 6.40672e+07 | 97920.6 | 0.136777 | 0.4499 | 2(Loss) | true |
| Glaze | 4497.79 | 0.219771 | 5647.83ms | 500299 | 1280 | 6.95682e+07 | 106079 | 0.608103 | 0.487389 | 3(Loss) | true |
| simdjson (ondemand) | 3724.32 | 0.398281 | 6697.4ms | 500299 | 320 | 8.33095e+07 | 128110 | 0.065818 | 0.588691 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11834.7 | 0.110985 | 9511.21ms | 1151920 | 4890 | 5.18998e+07 | 92824.9 | 0.0781 | 0.185245 | 1(Win) | true |
| Jsonifier (two-stage) | 7404.22 | 0.214826 | 7693.64ms | 1151920 | 1280 | 1.30037e+08 | 148369 | 0.592765 | 0.296073 | 2(Loss) | true |
| Glaze | 7129.66 | 0.226907 | 7970.46ms | 1151920 | 640 | 7.82318e+07 | 154082 | 0.315964 | 0.307539 | 3(Loss) | true |
| simdjson (ondemand) | 5862.07 | 0.185296 | 9708.92ms | 1151920 | 1280 | 1.54343e+08 | 187401 | 0.0367413 | 0.374 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12143.2 | 0.366746 | 9240.81ms | 1151920 | 320 | 3.52258e+07 | 90466.9 | 1.05137 | 0.180465 | 1(Win) | true |
| Jsonifier (two-stage) | 7609.38 | 0.22685 | 7532.65ms | 1151920 | 640 | 6.8644e+07 | 144369 | 0.289217 | 0.288076 | 2(Loss) | true |
| Glaze | 7400.1 | 0.220741 | 7755.54ms | 1151920 | 640 | 6.87249e+07 | 148452 | 0.017469 | 0.296274 | 3(Loss) | true |
| simdjson (ondemand) | 6082.02 | 0.173229 | 9355.5ms | 1151920 | 1280 | 1.25314e+08 | 180624 | 0.153697 | 0.360476 | 4(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 836.476 | 0.673963 | 6489.68ms | 56369 | 640 | 1.20068e+08 | 64266.9 | 0.484382 | 2.62025 | 1(Win) | true |
| Glaze | 700.989 | 0.204221 | 7452.94ms | 56369 | 4890 | 1.19941e+08 | 76688.3 | 0.345346 | 3.12692 | 2(Loss) | true |
| Jsonifier (two-stage) | 685.734 | 0.225497 | 7777.77ms | 56369 | 4890 | 1.52813e+08 | 78394.3 | 0.388369 | 3.19626 | 3(Loss) | true |
| simdjson (ondemand) | 466.877 | 0.598595 | 5736.57ms | 56369 | 160 | 7.60084e+07 | 115143 | 0.337026 | 4.69575 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1302.71 | 0.249605 | 4922.98ms | 56369 | 2560 | 2.71601e+07 | 41266 | 1.55907 | 1.68165 | 1(Win) | true |
| Glaze | 1188.79 | 0.171296 | 5329.25ms | 56369 | 4890 | 2.9341e+07 | 45220.7 | 1.2958 | 1.84319 | 2(Loss) | true |
| Jsonifier (two-stage) | 1003.06 | 0.233713 | 6205.26ms | 56369 | 2560 | 4.01635e+07 | 53593.7 | 1.1899 | 2.18468 | 3(Loss) | true |
| simdjson (ondemand) | 630.409 | 0.178245 | 9343.19ms | 56369 | 2560 | 5.91442e+07 | 85274.3 | 0.690655 | 3.47722 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6302.53 | 0.798549 | 843.261ms | 56369 | 640 | 2.96916e+06 | 8529.53 | 1.19944 | 0.346444 | 1(Win) | true |
| Glaze | 2636.13 | 0.208548 | 2074.96ms | 56369 | 4890 | 8.8444e+06 | 20392.6 | 0.477125 | 0.830365 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6631.91 | 0.310513 | 837.894ms | 56369 | 4890 | 3.09794e+06 | 8105.91 | 0.0932589 | 0.327723 | 1(Win) | true |
| Glaze | 2857.04 | 0.293234 | 1913.51ms | 56369 | 2560 | 7.79324e+06 | 18815.9 | 0.190944 | 0.764931 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1017.36 | 0.287024 | 8038.09ms | 83958 | 1280 | 6.53158e+07 | 78702 | 1.00539 | 2.15449 | 1(Win) | true |
| Jsonifier (two-stage) | 954.749 | 0.267607 | 8452.71ms | 83958 | 4890 | 2.46291e+08 | 83863.5 | 0.106968 | 2.29597 | 2(Loss) | true |
| Glaze | 897.413 | 0.343898 | 8833.94ms | 83958 | 640 | 6.02529e+07 | 89221.6 | 0.575979 | 2.4427 | 3(Loss) | true |
| simdjson (ondemand) | 697.375 | 0.24493 | 6008.12ms | 83958 | 1280 | 1.01225e+08 | 114814 | 0.268954 | 3.14388 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1490.06 | 1.37598 | 6327.01ms | 83958 | 40 | 2.18675e+07 | 53735 | 0.114893 | 1.4703 | 1(Win) | true |
| Glaze | 1378.6 | 0.205818 | 6611.99ms | 83958 | 2560 | 3.65805e+07 | 58079.5 | 0.469088 | 1.58955 | 2(Loss) | true |
| Jsonifier (two-stage) | 1320.43 | 0.174731 | 6875.23ms | 83958 | 4890 | 5.48969e+07 | 60638.5 | 0.443271 | 1.65975 | 3(Loss) | true |
| simdjson (ondemand) | 910.291 | 0.287798 | 9361.9ms | 83958 | 2560 | 1.64051e+08 | 87959.3 | 1.00966 | 2.40826 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6730.28 | 0.324065 | 1329.75ms | 94370 | 2560 | 4.80736e+06 | 13372.1 | 0.614037 | 0.324889 | 1(Win) | true |
| Glaze | 2667.16 | 0.60817 | 3524.64ms | 94370 | 640 | 2.69526e+07 | 33743.1 | 0.125182 | 0.821345 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7113.87 | 0.481788 | 1264.72ms | 94370 | 1280 | 4.75531e+06 | 12651.1 | 0.0964284 | 0.306748 | 1(Win) | true |
| Glaze | 3025.25 | 0.50168 | 3062.16ms | 94370 | 640 | 1.42554e+07 | 29749.1 | 1.19053 | 0.723437 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1152.42 | 0.301893 | 4747.39ms | 56369 | 1280 | 2.53849e+07 | 46647.7 | 1.14502 | 1.90138 | 1(Win) | true |
| simdjson (ondemand) | 940.521 | 0.382217 | 5777.2ms | 56369 | 640 | 3.05452e+07 | 57157.3 | 0.0871285 | 2.33044 | 2(Loss) | true |
| Jsonifier | 873.108 | 0.208508 | 6246.4ms | 56369 | 2560 | 4.2192e+07 | 61570.5 | 0.0364299 | 2.51025 | 3(Loss) | true |
| Glaze | 752.334 | 0.138966 | 7218.92ms | 56369 | 4890 | 4.82154e+07 | 71454.5 | 0.592043 | 2.9135 | 4(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1460.79 | 0.349644 | 4333.14ms | 56369 | 1280 | 2.11918e+07 | 36800.5 | 1.27554 | 1.49944 | 1(Win) | true |
| simdjson (ondemand) | 1304.06 | 0.151299 | 4727.63ms | 56369 | 4890 | 1.90226e+07 | 41223.4 | 0.200811 | 1.68016 | 2(Loss) | true |
| Jsonifier | 1044.66 | 0.155077 | 5786.66ms | 56369 | 4890 | 3.11415e+07 | 51459.7 | 0.80851 | 2.09754 | 3(Loss) | true |
| Glaze | 964.186 | 0.301554 | 6359.42ms | 56369 | 1280 | 3.61826e+07 | 55754.5 | 0.3387 | 2.27309 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1597.63 | 0.497952 | 5092.29ms | 83958 | 320 | 1.99296e+07 | 50117.2 | 0.260693 | 1.37179 | 1(Win) | true |
| simdjson (ondemand) | 1393.3 | 0.261394 | 5823.84ms | 83958 | 1280 | 2.88827e+07 | 57466.9 | 0.397728 | 1.57253 | 2(Loss) | true |
| Jsonifier | 1194.15 | 0.129591 | 6780.34ms | 83958 | 4890 | 3.692e+07 | 67050.6 | 0.0729337 | 1.83523 | 3(Loss) | true |
| Glaze | 994.708 | 0.216545 | 8162.33ms | 83958 | 1280 | 3.889e+07 | 80494.5 | 0.311743 | 2.20386 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2016.44 | 0.227376 | 4636.85ms | 83958 | 2560 | 2.08681e+07 | 39707.9 | 0.302826 | 1.08642 | 1(Win) | true |
| simdjson (ondemand) | 1854.03 | 0.148821 | 4935.01ms | 83958 | 4890 | 2.01988e+07 | 43186.1 | 0.19526 | 1.18177 | 2(Loss) | true |
| Jsonifier | 1413.2 | 0.199587 | 6408.04ms | 83958 | 2560 | 3.27357e+07 | 56657.6 | 0.254778 | 1.55071 | 3(Loss) | true |
| Glaze | 1240.65 | 0.441838 | 7164.2ms | 83958 | 320 | 2.60195e+07 | 64537.5 | 0.489554 | 1.7668 | 4(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 757.731 | 0.37814 | 6831.06ms | 53331 | 1280 | 8.24603e+07 | 67122 | 0.134848 | 2.89273 | 1(Win) | true |
| Jsonifier (two-stage) | 682.078 | 0.675308 | 7677.3ms | 53331 | 160 | 4.0571e+07 | 74566.9 | 0.16986 | 3.2138 | 2(Loss) | true |
| Glaze | 668.146 | 0.296718 | 7741.41ms | 53331 | 640 | 3.26502e+07 | 76121.7 | 0.200141 | 3.2809 | 3(Loss) | true |
| simdjson (ondemand) | 476.497 | 0.33117 | 5566.09ms | 53331 | 1280 | 1.59938e+08 | 106738 | 0.232783 | 4.60109 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1228.26 | 0.16555 | 5234.12ms | 53331 | 4890 | 2.29797e+07 | 41408.4 | 0.0525461 | 1.78371 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1016.55 | 0.187175 | 6151.1ms | 53331 | 2560 | 2.24509e+07 | 50032.1 | 0.0138211 | 2.15579 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1007.68 | 0.579259 | 6120.19ms | 53331 | 320 | 2.73533e+07 | 50472.8 | 0.0229031 | 2.17455 | 2(Tie) | true |
| simdjson (ondemand) | 624.436 | 0.241045 | 9257.95ms | 53331 | 1280 | 4.93388e+07 | 81450.2 | 0.0324306 | 3.51063 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7486.39 | 0.0934716 | 805.726ms | 58581 | 80 | 3892.41 | 7462.5 | 0.731626 | 0.292074 | 1(Win) | true |
| Glaze | 3277.37 | 0.327567 | 1717.49ms | 58581 | 2560 | 7.98183e+06 | 17046.3 | 1.12389 | 0.667358 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7566.12 | 0.322673 | 749.893ms | 58581 | 4890 | 2.77588e+06 | 7383.87 | 0.450605 | 0.287588 | 1(Win) | true |
| Glaze | 3937.49 | 0.35747 | 1484.03ms | 58581 | 2560 | 6.58558e+06 | 14188.5 | 0.00110123 | 0.554544 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 840.466 | 0.312944 | 7526.62ms | 65103 | 2560 | 1.36816e+08 | 73872.2 | 0.0157074 | 2.60809 | 1(Win) | true |
| Jsonifier (two-stage) | 766.804 | 0.178624 | 8222.06ms | 65103 | 4890 | 1.02288e+08 | 80968.7 | 0.111541 | 2.85882 | 2(Loss) | true |
| Glaze | 757.711 | 0.223484 | 8266.74ms | 65103 | 4890 | 1.63982e+08 | 81940.3 | 1.00507 | 2.89318 | 3(Loss) | true |
| simdjson (ondemand) | 575.84 | 0.182937 | 5551.08ms | 65103 | 1280 | 4.97979e+07 | 107820 | 0.273043 | 3.80742 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1301.55 | 0.423733 | 5881.8ms | 65103 | 640 | 2.61485e+07 | 47702.5 | 0.208757 | 1.6834 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1135.2 | 0.284554 | 6623.39ms | 65103 | 1280 | 3.10023e+07 | 54692.4 | 0.401138 | 1.93038 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1127.31 | 0.572468 | 6656.01ms | 65103 | 160 | 1.59053e+07 | 55075.6 | 0.128069 | 1.94435 | 2(Tie) | true |
| simdjson (ondemand) | 748.984 | 0.820701 | 9376.87ms | 65103 | 80 | 3.70268e+07 | 82895 | 0.078351 | 2.92664 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6047.48 | 0.594872 | 1271.09ms | 78778 | 640 | 3.49533e+06 | 12423.1 | 0.108282 | 0.361564 | 1(Win) | true |
| Glaze | 2032.13 | 0.30436 | 3642.32ms | 78778 | 2560 | 3.24132e+07 | 36970.4 | 0.288115 | 1.07809 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6262.31 | 0.24836 | 1224.38ms | 78778 | 4890 | 4.34121e+06 | 11996.9 | 0.157191 | 0.348298 | 1(Win) | true |
| Glaze | 2293.34 | 0.237521 | 3304.51ms | 78778 | 4890 | 2.96066e+07 | 32759.5 | 0.258453 | 0.954183 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5436.41 | 0.247595 | 944.724ms | 53331 | 4890 | 2.6238e+06 | 9355.52 | 0.282144 | 0.401988 | 1(Win) | true |
| Jsonifier | 5055.78 | 0.262372 | 1019.95ms | 53331 | 4890 | 3.40664e+06 | 10059.9 | 0.670532 | 0.432378 | 2(Loss) | true |
| Glaze | 3914.6 | 0.138858 | 1358.92ms | 53331 | 40 | 13019.2 | 12992.5 | 0.64364 | 0.559035 | 3(Loss) | true |
| simdjson (ondemand) | 3581.09 | 0.0854478 | 1463.44ms | 53331 | 40 | 5891.03 | 14202.5 | 0.449766 | 0.611394 | 4(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5784.8 | 0.341221 | 951.489ms | 53331 | 2560 | 2.30406e+06 | 8792.07 | 0.23448 | 0.377124 | 1(Win) | true |
| Jsonifier | 5452.74 | 0.0939313 | 1032.98ms | 53331 | 40 | 3070.51 | 9327.5 | 0.0981792 | 0.400622 | 2(Loss) | true |
| Glaze | 4752.86 | 0.313251 | 1141.9ms | 53331 | 2560 | 2.87657e+06 | 10701 | 0.0612884 | 0.459877 | 3(Loss) | true |
| simdjson (ondemand) | 4292.02 | 0.112639 | 1291.5ms | 53331 | 30 | 5344.83 | 11850 | 0.0562272 | 0.509864 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5766.51 | 0.331811 | 1094.67ms | 65103 | 2560 | 3.26737e+06 | 10766.8 | 0.26956 | 0.379096 | 1(Win) | true |
| Jsonifier | 5047.82 | 0.463438 | 1264.97ms | 65103 | 1280 | 4.15898e+06 | 12299.8 | 0.242589 | 0.433367 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 4005.51 | 0.20962 | 1612.51ms | 65103 | 4890 | 5.16251e+06 | 15500.4 | 0.468012 | 0.546264 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3995.42 | 0.309354 | 1566.3ms | 65103 | 2560 | 5.91601e+06 | 15539.6 | 0.642339 | 0.54761 | 3(Tie) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6113.55 | 0.236907 | 1096.92ms | 65103 | 4890 | 2.8306e+06 | 10155.6 | 0.104324 | 0.357117 | 1(Win) | true |
| Jsonifier | 5320.67 | 0.32467 | 1259.63ms | 65103 | 2560 | 3.67446e+06 | 11669 | 0.124348 | 0.410819 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 4824.17 | 0.511009 | 1395.87ms | 65103 | 30 | 129759 | 12870 | 0.36392 | 0.453494 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 4780.04 | 0.445993 | 1373.24ms | 65103 | 1280 | 4.29543e+06 | 12988.8 | 0.29326 | 0.457488 | 3(Tie) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1057.42 | 0.52166 | 1084.68ms | 11812 | 1280 | 3.95311e+06 | 10653.1 | 0.0644934 | 2.06895 | 1(Win) | true |
| Jsonifier (two-stage) | 877.043 | 0.65952 | 1332.47ms | 11812 | 320 | 2.2962e+06 | 12844.1 | 0.0218925 | 2.49421 | 2(Loss) | true |
| Glaze | 614.761 | 0.267008 | 1824.1ms | 11812 | 4890 | 1.17056e+07 | 18323.9 | 0.143561 | 3.56007 | 3(Loss) | true |
| simdjson (ondemand) | 412.329 | 0.317846 | 2771.13ms | 11812 | 1280 | 9.65167e+06 | 27319.9 | 0.298001 | 5.31211 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1228.79 | 0.292906 | 1074.85ms | 11812 | 4890 | 3.52581e+06 | 9167.4 | 0.0471121 | 1.77827 | 1(Win) | true |
| Jsonifier (two-stage) | 982.753 | 1.44893 | 1327.21ms | 11812 | 160 | 4.41343e+06 | 11462.5 | 1.27046 | 2.22635 | 2(Loss) | true |
| Glaze | 729.635 | 0.303104 | 1702ms | 11812 | 2560 | 5.60608e+06 | 15438.9 | 0.433045 | 2.99896 | 3(Loss) | true |
| simdjson (ondemand) | 454.083 | 0.566903 | 2637.35ms | 11812 | 640 | 1.26583e+07 | 24807.8 | 0.79483 | 4.82265 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6549.3 | 0.478448 | 192.814ms | 11812 | 80 | 5417.72 | 1720 | 0.14556 | 0.330725 | 1(Win) | true |
| Glaze | 2398.04 | 0.127948 | 485.667ms | 11812 | 160 | 5779.87 | 4697.5 | 0.212427 | 0.905217 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6937.52 | 0.294862 | 163.635ms | 11812 | 80 | 1833.86 | 1623.75 | 0.386399 | 0.308678 | 1(Win) | true |
| Glaze | 2889.34 | 0.0937337 | 403.038ms | 11812 | 160 | 2136.79 | 3898.75 | 0.353925 | 0.748994 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1787.07 | 0.297142 | 1389.18ms | 25388 | 2560 | 4.14901e+06 | 13548.4 | 0.798919 | 1.22432 | 1(Win) | true |
| Jsonifier (two-stage) | 1591.32 | 0.130073 | 1570.51ms | 25388 | 40 | 15666.7 | 15215 | 0.07662 | 1.37567 | 2(Loss) | true |
| Glaze | 1043.32 | 0.192635 | 2406.66ms | 25388 | 30 | 59954 | 23206.7 | 1.00953 | 2.09857 | 3(Loss) | true |
| simdjson (ondemand) | 853.051 | 0.240145 | 2885.5ms | 25388 | 2560 | 1.18931e+07 | 28382.7 | 0.186961 | 2.56738 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2001.51 | 0.240155 | 1353.93ms | 25388 | 4890 | 4.12702e+06 | 12096.8 | 0.223262 | 1.09228 | 1(Win) | true |
| Jsonifier (two-stage) | 1727.57 | 0.264951 | 1566.2ms | 25388 | 40 | 55153.8 | 14015 | 0.367299 | 1.26604 | 2(Loss) | true |
| Glaze | 1167.4 | 0.202337 | 2231.6ms | 25388 | 4890 | 8.61141e+06 | 20740 | 0.128139 | 1.87528 | 3(Loss) | true |
| simdjson (ondemand) | 948.846 | 0.224684 | 2745.16ms | 25388 | 2560 | 8.41493e+06 | 25517.2 | 0.181579 | 2.30811 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8464.01 | 0.11406 | 367.114ms | 31235 | 160 | 2578.22 | 3519.38 | 0.757843 | 0.256854 | 1(Win) | true |
| Glaze | 3518.56 | 0.392142 | 862.173ms | 31235 | 2560 | 2.8215e+06 | 8465.98 | 0.246536 | 0.620705 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8972.29 | 0.435407 | 329.627ms | 31235 | 160 | 33434 | 3320 | 0.0752445 | 0.239396 | 1(Win) | true |
| Glaze | 4069.51 | 0.350523 | 768.578ms | 31235 | 2560 | 1.68528e+06 | 7319.8 | 0.510226 | 0.534755 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1768.07 | 0.08466 | 681.681ms | 11812 | 80 | 2327.53 | 6371.25 | 0.137147 | 1.23418 | 1(Win) | true |
| Jsonifier | 1650.6 | 0.616197 | 709.529ms | 11812 | 1280 | 2.26367e+06 | 6824.69 | 0.58948 | 1.32347 | 2(Loss) | true |
| Glaze | 1132.46 | 0.520515 | 1047.58ms | 11812 | 320 | 857860 | 9947.19 | 1.00454 | 1.93158 | 3(Loss) | true |
| simdjson (ondemand) | 907.114 | 0.564797 | 1300.34ms | 11812 | 640 | 3.14838e+06 | 12418.3 | 0.134812 | 2.41137 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1859.65 | 0.155128 | 694.353ms | 11812 | 40 | 3532.05 | 6057.5 | 0.0688326 | 1.1753 | 1(Win) | true |
| Jsonifier | 1719.24 | 0.449281 | 704.232ms | 11812 | 1280 | 1.10922e+06 | 6552.19 | 0.342222 | 1.27056 | 2(Loss) | true |
| Glaze | 1188.78 | 0.259488 | 988.746ms | 11812 | 4890 | 2.95657e+06 | 9475.95 | 0.481041 | 1.83682 | 3(Loss) | true |
| simdjson (ondemand) | 898.256 | 0.357131 | 1293.76ms | 11812 | 2560 | 5.13501e+06 | 12540.7 | 2.3486 | 2.435 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3110.73 | 0.185657 | 822.068ms | 25388 | 30 | 6264.37 | 7783.33 | 0.430108 | 0.703096 | 1(Win) | true |
| Jsonifier | 2683.25 | 0.156578 | 970.979ms | 25388 | 30 | 5988.51 | 9023.33 | 0.147547 | 0.81501 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1820.53 | 0.496903 | 1366.06ms | 25388 | 1280 | 5.59005e+06 | 13299.4 | 0.220184 | 1.20177 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1791.32 | 0.746041 | 1423.4ms | 25388 | 320 | 3.25378e+06 | 13516.2 | 0.262879 | 1.22179 | 3(Tie) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3265.67 | 0.555384 | 804.612ms | 25388 | 1280 | 2.17025e+06 | 7414.06 | 0.476443 | 0.668518 | 1(Win) | true |
| Jsonifier | 2619.87 | 0.574383 | 961.273ms | 25388 | 1280 | 3.60672e+06 | 9241.64 | 0.0973108 | 0.834335 | 2(Loss) | true |
| Glaze | 1957.11 | 0.492831 | 1300.99ms | 25388 | 1280 | 4.75809e+06 | 12371.2 | 0.673906 | 1.11766 | 3(Loss) | true |
| simdjson (ondemand) | 1762.33 | 0.212019 | 1421.13ms | 25388 | 4890 | 4.14896e+06 | 13738.5 | 0.330004 | 1.24104 | 4(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1444.66 | 0.154524 | 7246.99ms | 108313 | 2560 | 3.12511e+07 | 71501.6 | 0.312758 | 1.51729 | 1(Win) | true |
| Jsonifier (two-stage) | 1063.97 | 0.269242 | 5021.21ms | 108313 | 640 | 4.37289e+07 | 97085 | 0.0527609 | 2.06058 | 2(Loss) | true |
| Glaze | 921.104 | 0.13752 | 5820.45ms | 108313 | 2560 | 6.08861e+07 | 112143 | 0.14525 | 2.3802 | 3(Loss) | true |
| simdjson (ondemand) | 617.704 | 0.219278 | 8655.83ms | 108313 | 2560 | 3.44216e+08 | 167225 | 0.00030367 | 3.54982 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1951.66 | 0.252365 | 5811.81ms | 108313 | 1280 | 2.28361e+07 | 52926.9 | 0.164167 | 1.12289 | 1(Win) | true |
| Jsonifier (two-stage) | 1311.15 | 0.331532 | 8410.67ms | 108313 | 640 | 4.36605e+07 | 78782.3 | 0.507715 | 1.67188 | 2(Loss) | true |
| Glaze | 1138.06 | 0.215606 | 9660.84ms | 108313 | 1280 | 4.90186e+07 | 90764.2 | 0.0311687 | 1.92641 | 3(Loss) | true |
| simdjson (ondemand) | 712.12 | 0.248743 | 7766.03ms | 108313 | 640 | 8.33179e+07 | 145053 | 0.0578117 | 3.07893 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9024.87 | 0.269838 | 1156.9ms | 108313 | 2560 | 2.44189e+06 | 11445.6 | 0.353684 | 0.242241 | 1(Win) | true |
| Glaze | 2519.62 | 0.17015 | 4140.16ms | 108313 | 4890 | 2.37938e+07 | 40996.4 | 0.663613 | 0.869639 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8998.88 | 0.217827 | 1172.59ms | 108313 | 4890 | 3.05716e+06 | 11478.7 | 0.0668269 | 0.242447 | 1(Win) | true |
| Glaze | 2821.39 | 0.6029 | 3696.26ms | 108313 | 640 | 3.11822e+07 | 36611.6 | 0.658843 | 0.776202 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1842.56 | 0.285629 | 9675.63ms | 183677 | 640 | 4.71899e+07 | 95067.5 | 0.221715 | 1.18979 | 1(Win) | true |
| Jsonifier (two-stage) | 1679.06 | 0.420871 | 5391.72ms | 183677 | 320 | 6.16915e+07 | 104325 | 0.0833428 | 1.30576 | 2(Loss) | true |
| Glaze | 1180.02 | 0.123627 | 7703.09ms | 183677 | 2560 | 8.62178e+07 | 148445 | 0.385249 | 1.85813 | 3(Loss) | true |
| simdjson (ondemand) | 1010.05 | 0.363307 | 8930.54ms | 183677 | 320 | 1.27034e+08 | 173425 | 0.22043 | 2.17093 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2265.98 | 0.227671 | 8240.11ms | 183677 | 1280 | 3.96484e+07 | 77303.5 | 0.173015 | 0.96732 | 1(Win) | true |
| Jsonifier (two-stage) | 2054.45 | 0.150119 | 9179.38ms | 183677 | 2560 | 4.19398e+07 | 85262.6 | 0.634498 | 1.06698 | 2(Loss) | true |
| Glaze | 1383.4 | 0.161403 | 6760.87ms | 183677 | 2560 | 1.06924e+08 | 126621 | 0.0697386 | 1.58491 | 3(Loss) | true |
| simdjson (ondemand) | 1164.72 | 0.238143 | 8121.12ms | 183677 | 640 | 8.20962e+07 | 150395 | 0.744072 | 1.88252 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9148.39 | 0.215399 | 2252.25ms | 213963 | 4890 | 1.12872e+07 | 22304.6 | 0.0364877 | 0.239297 | 1(Win) | true |
| Glaze | 2686.33 | 0.259769 | 7631.66ms | 213963 | 4890 | 1.9039e+08 | 75959.1 | 0.082504 | 0.816033 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9126.96 | 0.487558 | 2245.93ms | 213963 | 1280 | 1.52086e+07 | 22357 | 0.232219 | 0.239578 | 1(Win) | true |
| Glaze | 3061.29 | 0.248361 | 6627.05ms | 213963 | 4890 | 1.34013e+08 | 66655.2 | 0.144697 | 0.715714 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3257.7 | 0.191743 | 3195.09ms | 108313 | 4890 | 1.80755e+07 | 31708.1 | 0.184801 | 0.672455 | 1(Win) | true |
| Jsonifier | 2759.18 | 0.147744 | 3805.2ms | 108313 | 4890 | 1.496e+07 | 37437 | 0.0944947 | 0.794121 | 2(Loss) | true |
| simdjson (ondemand) | 2515.07 | 0.245276 | 4117.46ms | 108313 | 1280 | 1.29891e+07 | 41070.5 | 0.151756 | 0.871227 | 3(Loss) | true |
| Glaze | 2220.52 | 0.129563 | 4707.6ms | 108313 | 4890 | 1.77633e+07 | 46518.6 | 0.448091 | 0.986978 | 4(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3640.06 | 0.42153 | 2915.88ms | 108313 | 1280 | 1.83152e+07 | 28377.3 | 0.467479 | 0.601229 | 1(Win) | true |
| Jsonifier | 3030.04 | 0.157023 | 3493.08ms | 108313 | 4890 | 1.40121e+07 | 34090.4 | 0.54326 | 0.722541 | 2(Loss) | true |
| simdjson (ondemand) | 2936.47 | 0.147783 | 3608.9ms | 108313 | 4890 | 1.3215e+07 | 35176.7 | 0.423816 | 0.745991 | 3(Loss) | true |
| Glaze | 2530.25 | 0.184449 | 4194.42ms | 108313 | 2560 | 1.45154e+07 | 40824.2 | 0.510537 | 0.865767 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4692.4 | 0.317814 | 3836.79ms | 183677 | 1280 | 1.80168e+07 | 37330.2 | 0.146712 | 0.466912 | 1(Win) | true |
| Jsonifier | 3841.22 | 0.288292 | 4691.57ms | 183677 | 1280 | 2.21232e+07 | 45602.2 | 0.340446 | 0.570506 | 2(Loss) | true |
| simdjson (ondemand) | 3772.27 | 0.170418 | 4812.78ms | 183677 | 4890 | 3.06227e+07 | 46435.8 | 0.758479 | 0.580867 | 3(Loss) | true |
| Glaze | 2980.4 | 0.162977 | 5967.34ms | 183677 | 2560 | 2.34882e+07 | 58773.2 | 0.151903 | 0.735437 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5072.12 | 0.223216 | 3552.53ms | 183677 | 2560 | 1.52133e+07 | 34535.5 | 0.0271386 | 0.431566 | 1(Win) | true |
| simdjson (ondemand) | 4198.66 | 0.272517 | 4252.39ms | 183677 | 1280 | 1.65457e+07 | 41720 | 0.0662462 | 0.52179 | 2(Loss) | true |
| Jsonifier | 4111.93 | 0.29005 | 4410.12ms | 183677 | 1280 | 1.95422e+07 | 42600 | 0.161856 | 0.532629 | 3(Loss) | true |
| Glaze | 3303.32 | 0.228194 | 5431.32ms | 183677 | 1280 | 1.87424e+07 | 53027.9 | 0.0384674 | 0.663393 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 449.963 | 0.187612 | 5892.59ms | 1834197 | 40 | 2.12774e+09 | 3.88749e+06 | 0.81017 | 4.87349 | 1(Win) | true |
| Jsonifier (two-stage) | 407.137 | 0.727224 | 6495.15ms | 1834197 | 40 | 3.90488e+10 | 4.29641e+06 | 1.54887 | 5.38624 | 2(Loss) | true |
| simdjson (ondemand) | 250.375 | 0.812846 | 10713.7ms | 1834197 | 30 | 9.67493e+10 | 6.98643e+06 | 0.406702 | 8.75947 | 3(Loss) | true |
| Glaze | 196.932 | 2.00692 | 6068.42ms | 1834197 | 30 | 9.53322e+11 | 8.88237e+06 | 1.04062 | 11.1368 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 517.141 | 0.188707 | 5878.5ms | 1834197 | 40 | 1.62971e+09 | 3.38249e+06 | 0.356999 | 4.24037 | 1(Win) | true |
| Jsonifier (two-stage) | 461.061 | 0.219087 | 6483.75ms | 1834197 | 40 | 2.76354e+09 | 3.79391e+06 | 0.0789386 | 4.75612 | 2(Loss) | true |
| simdjson (ondemand) | 263.606 | 0.685359 | 5061.68ms | 1834197 | 40 | 8.27328e+10 | 6.63576e+06 | 2.39395 | 8.31974 | 3(Loss) | true |
| Glaze | 213.999 | 1.60936 | 6021.16ms | 1834197 | 40 | 6.92206e+11 | 8.17401e+06 | 1.38294 | 10.2487 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 935.878 | 0.0979479 | 6101.08ms | 1922245 | 160 | 5.88965e+08 | 1.9588e+06 | 0.188853 | 2.34258 | 1(Win) | true |
| Glaze | 373.383 | 0.238372 | 7085.74ms | 1833577 | 30 | 3.73872e+09 | 4.68323e+06 | 1.13893 | 5.87349 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1254.88 | 0.178355 | 9307.68ms | 1922245 | 80 | 5.43095e+08 | 1.46086e+06 | 0.0467411 | 1.74723 | 1(Win) | true |
| Glaze | 485.002 | 0.393151 | 5458.33ms | 1833577 | 40 | 8.03691e+09 | 3.60542e+06 | 0.038221 | 4.52155 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1490.3 | 0.737341 | 7071.5ms | 7351818 | 40 | 4.81329e+10 | 4.7046e+06 | 0.00915855 | 1.4715 | 1(Win) | true |
| Jsonifier | 1239.38 | 0.205312 | 8648.01ms | 7351818 | 30 | 4.04696e+09 | 5.65704e+06 | 0.107596 | 1.76947 | 2(Loss) | true |
| simdjson (ondemand) | 887.458 | 3.2878 | 5302.67ms | 7351818 | 30 | 2.02407e+12 | 7.90036e+06 | 2.14305 | 2.47129 | 3(Loss) | true |
| Glaze | 724.396 | 0.810701 | 6783.6ms | 7351818 | 40 | 2.46274e+11 | 9.67874e+06 | 2.09008 | 3.02763 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1660.47 | 0.693787 | 7098.23ms | 7351818 | 30 | 2.57454e+10 | 4.22243e+06 | 0.619893 | 1.32065 | 1(Win) | true |
| Jsonifier | 1361.26 | 0.226285 | 8588.11ms | 7351818 | 30 | 4.07507e+09 | 5.15053e+06 | 0.478812 | 1.61102 | 2(Loss) | true |
| simdjson (ondemand) | 990.875 | 0.873428 | 5337.91ms | 7351818 | 30 | 1.14585e+11 | 7.0758e+06 | 1.3969 | 2.21335 | 3(Loss) | true |
| Glaze | 754.201 | 1.46878 | 6786.73ms | 7351818 | 40 | 7.45738e+11 | 9.29625e+06 | 0.0145331 | 2.90796 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1825.33 | 0.303172 | 7976.51ms | 10018896 | 30 | 7.55536e+09 | 5.23453e+06 | 0.143836 | 1.20146 | 1(Win) | true |
| Glaze | 749.209 | 0.778156 | 8821.65ms | 9930228 | 30 | 2.90247e+11 | 1.26403e+07 | 0.078224 | 2.92748 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4229.33 | 0.336714 | 7103.24ms | 10018896 | 40 | 2.31462e+09 | 2.25917e+06 | 0.0199597 | 0.518361 | 1(Win) | true |
| Glaze | 2228.55 | 0.245942 | 6511.9ms | 9930228 | 30 | 3.27687e+09 | 4.24949e+06 | 0.648706 | 0.984012 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20780.5 | 0.235831 | 8707.03ms | 1834197 | 1280 | 5.04423e+07 | 84176.5 | 0.377396 | 0.105458 | 1(Win) | true |
| Glaze | 12330 | 0.184787 | 7368.27ms | 1834197 | 1280 | 8.79665e+07 | 141868 | 0.0916636 | 0.177787 | 2(Loss) | true |
| Jsonifier (two-stage) | 4733.36 | 0.386225 | 9467.9ms | 1834197 | 160 | 3.25952e+08 | 369552 | 0.208937 | 0.463135 | 3(Loss) | true |
| simdjson (ondemand) | 3632.6 | 0.253708 | 6212.61ms | 1834197 | 320 | 4.7761e+08 | 481536 | 0.0271341 | 0.603533 | 4(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20600 | 0.318123 | 8719.25ms | 1834197 | 640 | 4.67014e+07 | 84914.1 | 0.210951 | 0.106369 | 1(Win) | true |
| Glaze | 12477.2 | 0.251053 | 7376.41ms | 1834197 | 640 | 7.92801e+07 | 140193 | 0.503119 | 0.175664 | 2(Loss) | true |
| Jsonifier (two-stage) | 4852.26 | 0.186957 | 9409.97ms | 1834197 | 640 | 2.90716e+08 | 360497 | 0.207827 | 0.451762 | 3(Loss) | true |
| simdjson (ondemand) | 3646.05 | 0.810207 | 6167.54ms | 1834197 | 30 | 4.53274e+08 | 479760 | 0.0833056 | 0.601238 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18605 | 0.515274 | 9848.58ms | 7351818 | 80 | 3.01644e+08 | 376846 | 0.0944453 | 0.117787 | 1(Win) | true |
| Glaze | 13135.3 | 0.231126 | 6855.76ms | 7351818 | 320 | 4.8703e+08 | 533771 | 0.292587 | 0.166861 | 2(Loss) | true |
| Jsonifier (two-stage) | 8412.31 | 0.311071 | 5315.2ms | 7351818 | 80 | 5.37734e+08 | 833450 | 0.185629 | 0.260563 | 3(Loss) | true |
| simdjson (ondemand) | 6929.6 | 0.243138 | 6477.68ms | 7351818 | 160 | 9.68278e+08 | 1.01178e+06 | 0.016367 | 0.31633 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18594.4 | 0.175319 | 9755.81ms | 7351818 | 640 | 2.79681e+08 | 377062 | 0.0192239 | 0.117837 | 1(Win) | true |
| Glaze | 13280.8 | 0.492462 | 6866.21ms | 7351818 | 80 | 5.40728e+08 | 527924 | 0.315193 | 0.165055 | 2(Loss) | true |
| Jsonifier (two-stage) | 8388.71 | 0.143092 | 5362.07ms | 7351818 | 320 | 4.57701e+08 | 835795 | 0.0165982 | 0.261274 | 3(Loss) | true |
| simdjson (ondemand) | 6961.52 | 0.401473 | 6441.44ms | 7351818 | 40 | 6.53966e+08 | 1.00714e+06 | 0.0870518 | 0.314897 | 4(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 842.045 | 0.151715 | 9506.72ms | 650573 | 320 | 3.99878e+08 | 736819 | 0.00390175 | 2.60426 | 1(Win) | true |
| Jsonifier (two-stage) | 745.713 | 0.285941 | 5312.15ms | 650573 | 160 | 9.05568e+08 | 832002 | 0.148517 | 2.94044 | 2(Loss) | true |
| simdjson (ondemand) | 588.159 | 0.275621 | 6779.7ms | 650573 | 320 | 2.70506e+09 | 1.05488e+06 | 0.476994 | 3.7278 | 3(Loss) | true |
| Glaze | 445.514 | 0.446849 | 8783.37ms | 650573 | 160 | 6.19601e+09 | 1.39263e+06 | 0.434954 | 4.92216 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 895.94 | 0.149319 | 9505.77ms | 650573 | 640 | 6.84299e+08 | 692496 | 0.173791 | 2.44749 | 1(Win) | true |
| Jsonifier (two-stage) | 795.307 | 0.233291 | 5278.2ms | 650573 | 160 | 5.29952e+08 | 780119 | 0.111887 | 2.75685 | 2(Loss) | true |
| simdjson (ondemand) | 686.031 | 0.7995 | 5968.82ms | 650573 | 320 | 1.67298e+10 | 904383 | 1.38117 | 3.19645 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 487.304 | 0.691464 | 8114.86ms | 650573 | 320 | 2.48017e+10 | 1.2732e+06 | 4.34107 | 4.50056 | -(Loss) | false |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 854.018 | 0.360138 | 9478.1ms | 657773 | 160 | 1.11963e+09 | 734529 | 0.308886 | 2.56712 | 1(Win) | true |
| Glaze | 551.83 | 0.176025 | 7088.28ms | 642692 | 160 | 6.11595e+08 | 1.1107e+06 | 0.667333 | 3.97174 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1133.84 | 0.445407 | 7001.29ms | 657773 | 160 | 9.7159e+08 | 553254 | 0.657132 | 1.93388 | 1(Win) | true |
| Glaze | 763.812 | 0.180682 | 5128.34ms | 642692 | 320 | 6.72688e+08 | 802448 | 0.0340481 | 2.87125 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1155.63 | 0.552627 | 5577.95ms | 1066167 | 40 | 9.45668e+08 | 879848 | 0.456978 | 1.89749 | 1(Win) | true |
| Jsonifier | 1002.99 | 0.214154 | 6468.97ms | 1066167 | 160 | 7.54107e+08 | 1.01375e+06 | 0.00900045 | 2.18642 | 2(Loss) | true |
| simdjson (ondemand) | 932.016 | 0.427258 | 7049.11ms | 1066167 | 40 | 8.69048e+08 | 1.09094e+06 | 0.0996308 | 2.3525 | 3(Loss) | true |
| Glaze | 664.282 | 0.143251 | 9813.13ms | 1066167 | 160 | 7.69238e+08 | 1.53064e+06 | 0.0926857 | 3.3011 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1216.63 | 0.289576 | 5638.88ms | 1066167 | 160 | 9.37081e+08 | 835730 | 0.0759238 | 1.80196 | 1(Win) | true |
| simdjson (ondemand) | 1100.35 | 0.23729 | 6196.33ms | 1066167 | 160 | 7.69243e+08 | 924045 | 0.22917 | 1.99266 | 2(Loss) | true |
| Jsonifier | 1054.45 | 0.200167 | 6447.84ms | 1066167 | 160 | 5.96083e+08 | 964276 | 0.18344 | 2.07946 | 3(Loss) | true |
| Glaze | 745.511 | 0.146961 | 9021.82ms | 1066167 | 160 | 6.42782e+08 | 1.36386e+06 | 0.2396 | 2.94173 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1255.1 | 0.590621 | 6043.15ms | 1241040 | 30 | 9.30577e+08 | 942990 | 0.743815 | 1.74609 | 1(Win) | true |
| Glaze | 876.262 | 0.247417 | 8484.95ms | 1225970 | 80 | 8.71851e+08 | 1.33428e+06 | 0.0376467 | 2.50155 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1956.56 | 0.353808 | 7892.72ms | 1241040 | 80 | 3.66445e+08 | 604911 | 0.644877 | 1.1207 | 1(Win) | true |
| Glaze | 1302.45 | 0.128101 | 5719.93ms | 1225970 | 320 | 4.2315e+08 | 897675 | 0.732836 | 1.6837 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2301.36 | 0.21383 | 7088.84ms | 650573 | 320 | 1.06343e+08 | 269595 | 1.36107 | 0.952888 | 1(Win) | true |
| Jsonifier (two-stage) | 1776.33 | 0.181522 | 9019.95ms | 650573 | 1280 | 5.14534e+08 | 349279 | 0.145379 | 1.23424 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1364.72 | 0.555204 | 5712.66ms | 650573 | 640 | 4.07746e+09 | 454624 | 2.30059 | 1.60647 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1353.16 | 0.161519 | 5908.58ms | 650573 | 640 | 3.51012e+08 | 458509 | 0.0352581 | 1.62054 | 3(Tie) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2159.78 | 0.677878 | 7320.23ms | 650573 | 80 | 3.03365e+08 | 287268 | 1.24946 | 1.01509 | 1(Win) | true |
| Jsonifier (two-stage) | 1797.18 | 0.566695 | 8879.23ms | 650573 | 160 | 6.12391e+08 | 345227 | 0.893347 | 1.21946 | 2(Loss) | true |
| simdjson (ondemand) | 1545.95 | 0.940688 | 5221.46ms | 650573 | 30 | 4.27578e+08 | 401330 | 0.392971 | 1.41836 | 3(Loss) | true |
| Glaze | 1423.85 | 0.14843 | 5624.9ms | 650573 | 640 | 2.67726e+08 | 435746 | 0.120767 | 1.54022 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2569.09 | 0.262618 | 5055.04ms | 1066167 | 640 | 6.91388e+08 | 395773 | 0.0822644 | 0.853378 | 1(Win) | true |
| Jsonifier | 2497.1 | 0.948114 | 5373.82ms | 1066167 | 30 | 4.47119e+08 | 407183 | 0.437417 | 0.8782 | 2(Loss) | true |
| simdjson (ondemand) | 2026.88 | 1.02656 | 6341.72ms | 1066167 | 40 | 1.06078e+09 | 501645 | 0.824384 | 1.0817 | 3(Loss) | true |
| Glaze | 1782.45 | 0.935563 | 7370.83ms | 1066167 | 40 | 1.13926e+09 | 570438 | 0.195228 | 1.23017 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2609.36 | 0.530645 | 5014.38ms | 1066167 | 160 | 6.84084e+08 | 389664 | 0.0322289 | 0.839863 | 1(Win) | true |
| Jsonifier | 2456.83 | 0.628277 | 5385.24ms | 1066167 | 80 | 5.40868e+08 | 413856 | 1.44717 | 0.892372 | 2(Loss) | true |
| simdjson (ondemand) | 2191.11 | 1.34703 | 5807.46ms | 1066167 | 30 | 1.1722e+09 | 464047 | 0.136295 | 1.00066 | 3(Loss) | true |
| Glaze | 1852.63 | 0.236247 | 7002.86ms | 1066167 | 640 | 1.07594e+09 | 548830 | 0.103039 | 1.18369 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 541.611 | 1.21848 | 10698.3ms | 8588350 | 30 | 1.0186e+12 | 1.51225e+07 | 1.33705 | 4.04956 | 1(Win) | true |
| Jsonifier (two-stage) | 494.124 | 0.790333 | 5078.78ms | 8588350 | 30 | 5.1486e+11 | 1.65758e+07 | 0.0394798 | 4.43876 | 2(Loss) | true |
| Glaze | 472.893 | 0.669472 | 5338.02ms | 8588350 | 30 | 4.03348e+11 | 1.732e+07 | 0.818195 | 4.63806 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 420.339 | 2.09249 | 5707.86ms | 8588350 | 30 | 4.98735e+12 | 1.94854e+07 | 5.58299 | 5.21796 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 962.542 | 0.589837 | 8117.4ms | 8588350 | 30 | 7.55727e+10 | 8.50922e+06 | 0.673863 | 2.27853 | 1(Win) | true |
| Jsonifier (two-stage) | 786.94 | 2.08994 | 9272.79ms | 8588350 | 40 | 1.89263e+12 | 1.0408e+07 | 0.112463 | 2.78701 | 2(Loss) | true |
| Glaze | 746.884 | 0.472503 | 9826.7ms | 8588350 | 30 | 8.05461e+10 | 1.09662e+07 | 0.546273 | 2.93653 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 690.161 | 0.551194 | 10435.4ms | 8588350 | 30 | 1.28366e+11 | 1.18675e+07 | 3.54065 | 3.17789 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2165.69 | 0.320045 | 5728.05ms | 8588566 | 80 | 1.17209e+10 | 3.78202e+06 | 1.6293 | 1.01258 | 1(Win) | true |
| Glaze | 906.321 | 0.346781 | 6362.85ms | 8588562 | 40 | 3.9287e+10 | 9.0373e+06 | 1.74735 | 2.41993 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5357.54 | 0.395926 | 9819.91ms | 8588566 | 80 | 2.93108e+09 | 1.52882e+06 | 0.063081 | 0.409098 | 1(Win) | true |
| Glaze | 2874.93 | 0.537185 | 8934.94ms | 8588562 | 40 | 9.36904e+09 | 2.84901e+06 | 0.10516 | 0.762638 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 617.187 | 0.713907 | 11375.9ms | 10377903 | 40 | 5.24239e+11 | 1.60359e+07 | 2.22297 | 3.5537 | 1(Win) | true |
| Jsonifier (two-stage) | 577.289 | 0.381641 | 5261.11ms | 10377903 | 30 | 1.28429e+11 | 1.71442e+07 | 1.85257 | 3.79931 | 2(Loss) | true |
| Glaze | 541.681 | 1.00401 | 5565.24ms | 10377903 | 30 | 1.00956e+12 | 1.82712e+07 | 0.135479 | 4.0491 | 3(Loss) | true |
| simdjson (ondemand) | 527.84 | 0.387389 | 5747.69ms | 10377903 | 30 | 1.58282e+11 | 1.87503e+07 | 0.0630611 | 4.15528 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1033.96 | 0.408599 | 8792.85ms | 10377903 | 40 | 6.11884e+10 | 9.5721e+06 | 2.25771 | 2.12117 | 1(Win) | true |
| Jsonifier (two-stage) | 876.707 | 2.35435 | 9723.64ms | 10377903 | 40 | 2.82561e+12 | 1.1289e+07 | 0.105457 | 2.50168 | 2(Loss) | true |
| Glaze | 832.386 | 0.488898 | 10452.2ms | 10377903 | 40 | 1.35165e+11 | 1.18901e+07 | 1.56651 | 2.6349 | 3(Loss) | true |
| simdjson (ondemand) | 794.701 | 1.28841 | 10555.1ms | 10377903 | 30 | 7.72401e+11 | 1.24539e+07 | 0.389232 | 2.75986 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1389.77 | 0.467896 | 5391.21ms | 11078530 | 30 | 3.79575e+10 | 7.60219e+06 | 0.899684 | 1.57809 | 1(Win) | true |
| Glaze | 951.458 | 0.34119 | 7781.55ms | 11078526 | 40 | 5.74166e+10 | 1.11043e+07 | 0.968502 | 2.30517 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4552.32 | 0.286597 | 7312.42ms | 11078530 | 160 | 7.07885e+09 | 2.32086e+06 | 1.10791 | 0.481582 | 1(Win) | true |
| Glaze | 2882.93 | 1.22097 | 5436.1ms | 11078526 | 80 | 1.60176e+11 | 3.66479e+06 | 0.328619 | 0.760608 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3272.24 | 0.516297 | 7887.87ms | 8588350 | 80 | 1.33604e+10 | 2.50302e+06 | 0.559522 | 0.67004 | 1(Win) | true |
| simdjson (ondemand) | 2816.75 | 0.645687 | 9104.08ms | 8588350 | 80 | 2.82005e+10 | 2.90778e+06 | 0.691441 | 0.778452 | 2(Loss) | true |
| Jsonifier | 2650.28 | 0.617875 | 9693.3ms | 8588350 | 30 | 1.09385e+10 | 3.09042e+06 | 0.316214 | 0.827357 | 3(Loss) | true |
| Glaze | 2154.31 | 0.810076 | 5752.76ms | 8588350 | 30 | 2.84561e+10 | 3.8019e+06 | 0.245302 | 1.01791 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3965.72 | 0.592472 | 7266.09ms | 8588350 | 30 | 4.49192e+09 | 2.06532e+06 | 0.600914 | 0.55281 | 1(Win) | true |
| simdjson (ondemand) | 3174.1 | 0.762652 | 8381.79ms | 8588350 | 160 | 6.19657e+10 | 2.58041e+06 | 0.738484 | 0.690779 | 2(Loss) | true |
| Jsonifier | 3016.86 | 0.435765 | 9075.45ms | 8588350 | 80 | 1.11971e+10 | 2.71491e+06 | 1.68699 | 0.726801 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 2392.36 | 0.493186 | 5502.48ms | 8588350 | 80 | 2.28075e+10 | 3.4236e+06 | 2.55838 | 0.916584 | -(Loss) | false |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3762.91 | 0.607019 | 8289.11ms | 10377903 | 40 | 1.01962e+10 | 2.63018e+06 | 0.305286 | 0.582689 | 1(Win) | true |
| simdjson (ondemand) | 3528.13 | 0.292691 | 8846.65ms | 10377903 | 80 | 5.39313e+09 | 2.80521e+06 | 0.303615 | 0.621478 | 2(Loss) | true |
| Jsonifier | 3058.68 | 0.425611 | 10211.2ms | 10377903 | 80 | 1.51728e+10 | 3.23575e+06 | 0.500572 | 0.716897 | 3(Loss) | true |
| Glaze | 2422.7 | 0.425652 | 6208ms | 10377903 | 80 | 2.41891e+10 | 4.08517e+06 | 0.275604 | 0.905146 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4583.34 | 0.406817 | 7446.74ms | 10377903 | 30 | 2.31512e+09 | 2.15937e+06 | 0.0539988 | 0.478349 | 1(Win) | true |
| simdjson (ondemand) | 4040.26 | 0.430756 | 8226.36ms | 10377903 | 30 | 3.34029e+09 | 2.44963e+06 | 0.260719 | 0.542681 | 2(Loss) | true |
| Jsonifier | 3494.02 | 0.776873 | 9608.18ms | 10377903 | 40 | 1.937e+10 | 2.8326e+06 | 0.509093 | 0.627545 | 3(Loss) | true |
| Glaze | 2666.84 | 0.649832 | 5955.3ms | 10377903 | 40 | 2.32641e+10 | 3.71118e+06 | 1.26371 | 0.822268 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 958.965 | 0.783304 | 6126.26ms | 466906 | 30 | 3.96859e+08 | 464330 | 0.297366 | 2.28628 | 1(Win) | true |
| Jsonifier (two-stage) | 795.774 | 0.401908 | 7216.45ms | 466906 | 160 | 8.09194e+08 | 559551 | 0.355047 | 2.75517 | 2(Loss) | true |
| Glaze | 761.288 | 0.408601 | 7410.83ms | 466906 | 640 | 3.65543e+09 | 584898 | 1.32479 | 2.88015 | 3(Loss) | true |
| simdjson (ondemand) | 679.725 | 0.360095 | 8455.4ms | 466906 | 160 | 8.90321e+08 | 655082 | 0.025194 | 3.2256 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1552.96 | 0.461492 | 8897.86ms | 466906 | 160 | 2.80149e+08 | 286728 | 0.307055 | 1.41208 | 1(Win) | true |
| Jsonifier (two-stage) | 1208.04 | 0.249801 | 5460.97ms | 466906 | 640 | 5.42585e+08 | 368595 | 0.0355108 | 1.81512 | 2(Loss) | true |
| Glaze | 1140.17 | 0.264888 | 5800.19ms | 466906 | 320 | 3.42446e+08 | 390534 | 0.849874 | 1.9234 | 3(Loss) | true |
| simdjson (ondemand) | 1029.62 | 0.355571 | 6242.99ms | 466906 | 160 | 3.78336e+08 | 432466 | 0.237315 | 2.12986 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9783.97 | 0.337609 | 4716.26ms | 475954 | 1280 | 3.14005e+07 | 46392.7 | 0.141088 | 0.22396 | 1(Win) | true |
| Glaze | 3184.08 | 0.359882 | 7285.34ms | 475954 | 2560 | 6.73788e+08 | 142555 | 2.13809 | 0.68856 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9938.79 | 0.304549 | 4620.67ms | 475954 | 1280 | 2.47622e+07 | 45670.1 | 0.735092 | 0.220418 | 1(Win) | true |
| Glaze | 3587.12 | 0.402656 | 6380.31ms | 475954 | 2560 | 6.6458e+08 | 126538 | 0.671149 | 0.611166 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1065.95 | 1.03675 | 7249.04ms | 631514 | 30 | 1.02935e+09 | 564997 | 0.173754 | 2.05688 | 1(Win) | true |
| Jsonifier (two-stage) | 992.107 | 0.257876 | 7833.64ms | 631514 | 640 | 1.56837e+09 | 607050 | 0.89154 | 2.21003 | 2(Loss) | true |
| Glaze | 924.427 | 0.418431 | 8429.62ms | 631514 | 80 | 5.94508e+08 | 651494 | 0.311958 | 2.37198 | 3(Loss) | true |
| simdjson (ondemand) | 860.738 | 0.764993 | 9106.83ms | 631514 | 30 | 8.59528e+08 | 699700 | 0.41228 | 2.5473 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1631.36 | 0.947845 | 5537.11ms | 631514 | 30 | 3.67337e+08 | 369177 | 0.728717 | 1.34409 | 1(Win) | true |
| Jsonifier (two-stage) | 1486.31 | 0.31921 | 5940.57ms | 631514 | 320 | 5.35368e+08 | 405205 | 0.0893093 | 1.47531 | 2(Loss) | true |
| Glaze | 1281.54 | 0.32496 | 6781.52ms | 631514 | 320 | 7.46301e+08 | 469950 | 0.529238 | 1.71107 | 3(Loss) | true |
| simdjson (ondemand) | 1224.62 | 0.376521 | 6908.25ms | 631514 | 160 | 5.48604e+08 | 491791 | 0.126611 | 1.79053 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4449.37 | 0.201407 | 7980.15ms | 716365 | 1280 | 1.22414e+08 | 153545 | 0.388941 | 0.492757 | 1(Win) | true |
| Glaze | 1089.64 | 0.225089 | 8009.34ms | 716365 | 640 | 1.27465e+09 | 626977 | 0.265476 | 2.01055 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4499.85 | 0.276159 | 8011.98ms | 716365 | 640 | 1.12505e+08 | 151823 | 0.281504 | 0.487137 | 1(Win) | true |
| Glaze | 2204.89 | 0.965052 | 7728.55ms | 716365 | 320 | 2.86118e+09 | 309847 | 0.428552 | 0.994493 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5809.91 | 0.35233 | 7857.53ms | 466906 | 640 | 4.6666e+07 | 76640.8 | 0.229238 | 0.37728 | 1(Win) | true |
| simdjson (ondemand) | 4166.36 | 0.468598 | 5520.92ms | 466906 | 320 | 8.02594e+07 | 106874 | 0.466531 | 0.525757 | 2(Loss) | true |
| Jsonifier | 3943.28 | 0.300372 | 5854.21ms | 466906 | 2560 | 2.94513e+08 | 112920 | 1.21805 | 0.555989 | 3(Loss) | true |
| Glaze | 1932.09 | 0.442248 | 5951.49ms | 466906 | 320 | 3.32418e+08 | 230463 | 0.183935 | 1.13491 | 4(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6165.82 | 0.307028 | 7576.3ms | 466906 | 1280 | 6.2928e+07 | 72216.9 | 1.19121 | 0.355371 | 1(Win) | true |
| simdjson (ondemand) | 4635.33 | 0.400128 | 5054.91ms | 466906 | 640 | 9.45532e+07 | 96061.4 | 1.85269 | 0.472816 | 2(Loss) | true |
| Jsonifier | 4044.31 | 0.220689 | 5836.19ms | 466906 | 1280 | 7.55684e+07 | 110100 | 0.618878 | 0.541983 | 3(Loss) | true |
| Glaze | 1999.19 | 0.255877 | 5828.17ms | 466906 | 640 | 2.0787e+08 | 222728 | 0.283662 | 1.09677 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6229.36 | 0.692939 | 5512.28ms | 631514 | 160 | 7.18108e+07 | 96680.6 | 0.0213286 | 0.351917 | 1(Win) | true |
| Jsonifier | 4667.9 | 0.430659 | 6726.13ms | 631514 | 320 | 9.87958e+07 | 129021 | 1.56122 | 0.469715 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 3602.24 | 1.58566 | 7296.95ms | 631514 | 40 | 2.81127e+08 | 167190 | 2.59993 | 0.6082 | -(Loss) | false |
| Glaze | 2347.96 | 0.468065 | 6717.35ms | 631514 | 160 | 2.30629e+08 | 256502 | 0.488822 | 0.933995 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6647.81 | 2.77703 | 6124.58ms | 631514 | 80 | 5.06358e+08 | 90595 | 0.698764 | 0.329692 | 1(Win) | true |
| Jsonifier | 4899.65 | 0.916502 | 7001.32ms | 631514 | 80 | 1.0153e+08 | 122919 | 0.155833 | 0.44742 | 2(Loss) | true |
| simdjson (ondemand) | 3923.53 | 2.36603 | 6241.12ms | 631514 | 160 | 2.11044e+09 | 153499 | 0.255948 | 0.55878 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 2363.44 | 0.354001 | 6572.79ms | 631514 | 320 | 2.60397e+08 | 254823 | 3.25936 | 0.927812 | -(Loss) | false |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 503.737 | 0.365812 | 6390.09ms | 532959 | 160 | 2.1798e+09 | 1.009e+06 | 0.849391 | 4.35333 | 1(Win) | true |
| Jsonifier DID NOT CONVERGE | 480.129 | 1.19299 | 6490.41ms | 532959 | 30 | 4.78482e+09 | 1.05861e+06 | 3.78699 | 4.5672 | -(Loss) | false |
| Jsonifier (two-stage) | 442.604 | 0.394467 | 7342.81ms | 532959 | 80 | 1.64161e+09 | 1.14836e+06 | 0.0750545 | 4.95447 | 3(Loss) | true |
| simdjson (ondemand) | 381.296 | 0.314738 | 8593.54ms | 532959 | 160 | 2.81632e+09 | 1.33301e+06 | 0.386533 | 5.75135 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 658.167 | 0.586815 | 6162.24ms | 532959 | 30 | 6.16083e+08 | 772250 | 0.275917 | 3.33172 | 1(Win) | true |
| Jsonifier | 646.054 | 0.366104 | 6207ms | 532959 | 160 | 1.32733e+09 | 786729 | 0.0801426 | 3.39409 | 2(Loss) | true |
| Jsonifier (two-stage) | 555.203 | 0.522513 | 7145.89ms | 532959 | 80 | 1.8305e+09 | 915466 | 0.967509 | 3.94947 | 3(Loss) | true |
| simdjson (ondemand) | 474.907 | 0.572181 | 7979.57ms | 532959 | 80 | 3.00004e+09 | 1.07025e+06 | 1.23337 | 4.61713 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1969.53 | 0.319375 | 7092.63ms | 565748 | 320 | 2.44948e+08 | 273943 | 0.270082 | 1.11255 | 1(Win) | true |
| Glaze | 1048.16 | 0.497437 | 6660.19ms | 565748 | 80 | 5.24519e+08 | 514751 | 0.221714 | 2.08848 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7100.76 | 0.429832 | 7672.21ms | 565748 | 640 | 6.82673e+07 | 75983.3 | 0.608043 | 0.308418 | 1(Win) | true |
| Glaze | 2229.33 | 0.439575 | 6344.15ms | 565748 | 160 | 1.81084e+08 | 242018 | 0.102418 | 0.983387 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 601.83 | 0.51186 | 7015.35ms | 704785 | 80 | 2.61431e+09 | 1.11682e+06 | 0.0450855 | 3.64336 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 599.077 | 0.303556 | 7200.13ms | 704785 | 160 | 1.85586e+09 | 1.12195e+06 | 0.112766 | 3.66042 | 1(Tie) | true |
| Jsonifier (two-stage) | 531.755 | 0.704405 | 7824.93ms | 704785 | 320 | 2.5368e+10 | 1.26399e+06 | 0.472565 | 4.12378 | 3(Loss) | true |
| simdjson (ondemand) | 499.359 | 0.458742 | 8607.92ms | 704785 | 160 | 6.10021e+09 | 1.346e+06 | 0.692791 | 4.3914 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 772.137 | 0.689093 | 6811.54ms | 704785 | 30 | 1.07945e+09 | 870487 | 0.784165 | 2.83981 | 1(Win) | true |
| Glaze | 753.824 | 0.23759 | 6963.18ms | 704785 | 160 | 7.1804e+08 | 891634 | 1.75383 | 2.90886 | 2(Loss) | true |
| Jsonifier (two-stage) | 679.11 | 0.233676 | 7610.26ms | 704785 | 320 | 1.71163e+09 | 989729 | 0.214528 | 3.22881 | 3(Loss) | true |
| simdjson (ondemand) | 633.051 | 0.614125 | 7964.36ms | 704785 | 30 | 1.27547e+09 | 1.06174e+06 | 0.12322 | 3.46374 | 4(Loss) | true |
