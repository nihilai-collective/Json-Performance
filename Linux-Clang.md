# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the Clang 24.0.0 compiler).  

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

> **How the sampling/convergence works (AMD EPYC 9V45 96-Core Processor-AVX512):**  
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

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3785.83 | 0.213694 | 25.222ms | 905 | 80 | 18.9867 | 227.975 | 0.0768218 | 0.574503 | 1(Win) | true |
| Glaze | 2251.74 | 0.0469617 | 47.4881ms | 905 | 640 | 20.7361 | 383.292 | 0.0558172 | 1.02182 | 2(Loss) | true |
| simdjson (ondemand) | 489.996 | 0.267801 | 181.884ms | 905 | 2560 | 56961 | 1761.39 | 0.754101 | 4.97525 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2682.86 | 0.655755 | 35.2621ms | 905 | 40 | 178.01 | 321.7 | 0.384855 | 0.845967 | 1(Win) | true |
| Glaze | 189.05 | 0.0392728 | 452.798ms | 905 | 40 | 128.584 | 4565.32 | 0.368273 | 13.0151 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4203.73 | 0.0550544 | 28.0279ms | 905 | 2560 | 32.7078 | 205.312 | 0.034235 | 0.511683 | 1(Win) | true |
| Glaze | 1026.88 | 0.0314689 | 91.3836ms | 905 | 1280 | 89.5431 | 840.483 | 0.0723694 | 2.33441 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1360.78 | 0.0839971 | 131.519ms | 1811 | 30 | 34.0966 | 1269.2 | 0.288064 | 1.78159 | 1(Win) | true |
| Glaze | 962.693 | 0.0648324 | 182.972ms | 1811 | 30 | 40.5851 | 1794.03 | 0.00371616 | 2.5339 | 2(Loss) | true |
| simdjson (ondemand) | 455.378 | 0.091535 | 396.02ms | 1811 | 160 | 1928.36 | 3792.68 | 0.0229007 | 5.39914 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 413.37 | 0.16913 | 461.24ms | 1997 | 2560 | 155440 | 4607.23 | 0.660384 | 5.95425 | 1(Win) | true |
| Glaze | 272.243 | 0.0847741 | 653.341ms | 1798 | 30 | 855.289 | 6298.43 | 0.189634 | 9.05558 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1118.86 | 0.059559 | 171.995ms | 1997 | 30 | 30.8333 | 1702.17 | 0.062626 | 2.17424 | 1(Win) | true |
| Glaze | 584.546 | 0.250247 | 305.362ms | 1798 | 30 | 1616.59 | 2933.4 | 0.158835 | 4.19494 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2046.02 | 0.0561253 | 64.603ms | 1313 | 320 | 37.7554 | 612.006 | 0.0357559 | 1.15667 | 1(Win) | true |
| Glaze | 1023.46 | 0.0885646 | 124.862ms | 1313 | 30 | 35.223 | 1223.47 | 0.0299605 | 2.36692 | 2(Loss) | true |
| simdjson (ondemand) | 370.217 | 0.0367023 | 343.469ms | 1313 | 40 | 61.6404 | 3382.28 | 0.0529442 | 6.63262 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1291.11 | 0.0943401 | 98.8931ms | 1313 | 320 | 267.886 | 969.847 | 0.0267511 | 1.86627 | 1(Win) | true |
| Glaze | 287.046 | 0.262523 | 452.838ms | 1313 | 80 | 10491.8 | 4362.27 | 0.219403 | 8.57341 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2384.3 | 0.106081 | 64.9513ms | 1313 | 80 | 24.8297 | 525.175 | 0.0237959 | 0.984834 | 1(Win) | true |
| Glaze | 1016.4 | 0.243293 | 131.883ms | 1313 | 4890 | 43931 | 1231.97 | 0.0170883 | 2.38267 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1833.01 | 0.115158 | 225.57ms | 4215 | 40 | 255.102 | 2192.97 | 0.0451997 | 1.33391 | 1(Win) | true |
| Glaze | 1127.98 | 0.160404 | 358.621ms | 4215 | 4890 | 159786 | 3563.67 | 0.0978165 | 2.17784 | 2(Loss) | true |
| simdjson (ondemand) | 798.278 | 0.14571 | 511.273ms | 4215 | 4890 | 263254 | 5035.51 | 0.170471 | 3.08487 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3185.11 | 0.212967 | 129.496ms | 4215 | 4890 | 35324.7 | 1262.04 | 0.223268 | 0.760079 | 1(Win) | true |
| Glaze | 1550.16 | 0.0450583 | 264.87ms | 4215 | 80 | 109.215 | 2593.11 | 0.0688851 | 1.58072 | 2(Loss) | true |
| simdjson (ondemand) | 923.399 | 0.31338 | 441.243ms | 4215 | 640 | 119107 | 4353.2 | 0.465475 | 2.66462 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3504.88 | 0.208365 | 116.207ms | 4215 | 4890 | 27926 | 1146.9 | 0.396421 | 0.689332 | 1(Win) | true |
| Glaze | 840.001 | 0.109511 | 512.774ms | 4215 | 4890 | 134296 | 4785.4 | 0.148814 | 2.93096 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8331.06 | 0.0586332 | 56.0813ms | 4215 | 320 | 25.6113 | 482.5 | 0.018138 | 0.280528 | 1(Win) | true |
| Glaze | 2442.57 | 0.0901072 | 172.274ms | 4215 | 40 | 87.959 | 1645.7 | 0.185998 | 0.997106 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2018.28 | 0.0619405 | 61.2425ms | 1213 | 320 | 40.333 | 573.166 | 0.0550973 | 1.17014 | 1(Win) | true |
| Glaze | 1109.54 | 0.0713322 | 107.674ms | 1213 | 30 | 16.5931 | 1042.6 | 0.146852 | 2.17615 | 2(Loss) | true |
| simdjson (ondemand) | 358.772 | 0.0268486 | 337.115ms | 1213 | 40 | 29.9769 | 3224.35 | 0.00465188 | 6.84444 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1240.28 | 0.0698644 | 96.9537ms | 1213 | 40 | 16.9846 | 932.7 | 0.247206 | 1.93924 | 1(Win) | true |
| Glaze | 252.532 | 0.130168 | 456.826ms | 1213 | 4890 | 173862 | 4580.83 | 0.296234 | 9.74367 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2431.8 | 0.197291 | 55.4005ms | 1213 | 30 | 26.4241 | 475.7 | 0.084016 | 0.960813 | 1(Win) | true |
| Glaze | 957.639 | 0.28831 | 128.385ms | 1213 | 4890 | 59312.4 | 1207.98 | 0.0628884 | 2.52452 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1715.86 | 0.10771 | 5268.72ms | 94653 | 2560 | 8.2197e+06 | 52608 | 0.225884 | 1.44215 | 1(Win) | true |
| Jsonifier (two-stage) | 1590.19 | 0.21359 | 5629.03ms | 94653 | 4890 | 7.18855e+07 | 56765.7 | 0.522061 | 1.55616 | 2(Loss) | true |
| Glaze | 1437.58 | 0.260124 | 6351.09ms | 94653 | 80 | 2.13428e+06 | 62791.5 | 0.21538 | 1.72147 | 3(Loss) | true |
| simdjson (ondemand) | 1381.45 | 0.268562 | 6601ms | 94653 | 320 | 9.85452e+06 | 65342.8 | 0.00500749 | 1.79145 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2579.74 | 0.129318 | 4734.8ms | 94653 | 160 | 327606 | 34991.2 | 0.526028 | 0.958961 | 1(Win) | true |
| Jsonifier (two-stage) | 2518.29 | 0.119391 | 4989.95ms | 94653 | 1280 | 2.34427e+06 | 35845 | 0.37316 | 0.982392 | 2(Loss) | true |
| Glaze | 1931.02 | 0.0911098 | 5990.43ms | 94653 | 1280 | 2.32185e+06 | 46746.3 | 0.145708 | 1.2814 | 3(Loss) | true |
| simdjson (ondemand) | 1861.54 | 0.0720216 | 6226.46ms | 94653 | 2560 | 3.12242e+06 | 48491.2 | 0.513599 | 1.32925 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20899.4 | 0.0486044 | 443.132ms | 94653 | 30 | 132.213 | 4319.17 | 0.318977 | 0.117748 | 1(Win) | true |
| Glaze | 5356.87 | 0.402283 | 1688.15ms | 94653 | 80 | 367621 | 16850.9 | 0.37116 | 0.461416 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20444.4 | 0.04269 | 442.064ms | 94653 | 40 | 142.113 | 4415.3 | 0.360318 | 0.12034 | 1(Win) | true |
| Glaze | 6007.27 | 0.0411336 | 1555.33ms | 94653 | 40 | 1528.15 | 15026.5 | 0.0468837 | 0.411385 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2032.73 | 0.177825 | 5734.65ms | 124597 | 160 | 1.72886e+06 | 58455.7 | 0.121984 | 1.21743 | 1(Win) | true |
| Jsonifier (two-stage) | 1803.8 | 0.0603816 | 6537.33ms | 124597 | 2560 | 4.05031e+06 | 65874.9 | 0.493213 | 1.37196 | 2(Loss) | true |
| simdjson (ondemand) | 1771.24 | 0.149499 | 6690.36ms | 124597 | 320 | 3.21875e+06 | 67085.8 | 0.0438797 | 1.39724 | 3(Loss) | true |
| Glaze | 1699.89 | 0.0558335 | 7140.91ms | 124597 | 4890 | 7.44857e+06 | 69901.6 | 0.0105855 | 1.45592 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2869.71 | 0.0806165 | 5390.85ms | 124597 | 2560 | 2.85252e+06 | 41406.7 | 0.226718 | 0.862194 | 1(Win) | true |
| simdjson (ondemand) | 2513.12 | 0.267532 | 6145.6ms | 124597 | 80 | 1.28007e+06 | 47281.9 | 0.049753 | 0.984611 | 2(Loss) | true |
| Jsonifier (two-stage) | 2488.2 | 0.144381 | 6018.64ms | 124597 | 640 | 3.04262e+06 | 47755.4 | 0.000932478 | 0.994268 | 3(Loss) | true |
| Glaze | 2141.3 | 0.22275 | 6715.14ms | 124597 | 320 | 4.8893e+06 | 55492.1 | 0.136539 | 1.15568 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19590.3 | 0.249505 | 655.55ms | 136037 | 640 | 174730 | 6622.4 | 0.171706 | 0.125887 | 1(Win) | true |
| Glaze | 6323.77 | 0.0685845 | 2067.62ms | 136076 | 4890 | 968661 | 20521.3 | 0.0697035 | 0.391019 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20029.2 | 0.175648 | 652.807ms | 136037 | 1280 | 165684 | 6477.29 | 0.101902 | 0.12313 | 1(Win) | true |
| Glaze | 6811.42 | 0.10799 | 1925.12ms | 136076 | 2560 | 1.08366e+06 | 19052.1 | 0.159868 | 0.362988 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2760.54 | 0.100373 | 3313.89ms | 94653 | 1280 | 1.37888e+06 | 32699.5 | 0.15098 | 0.896145 | 1(Win) | true |
| Jsonifier | 2401.98 | 0.0711222 | 3748.68ms | 94653 | 4890 | 3.49341e+06 | 37580.7 | 0.470554 | 1.03001 | 2(Loss) | true |
| Glaze | 2305.45 | 0.105384 | 3935.68ms | 94653 | 640 | 1.08964e+06 | 39154.2 | 0.0762432 | 1.07322 | 3(Loss) | true |
| simdjson (ondemand) | 2167.4 | 0.0866908 | 4232.56ms | 94653 | 1280 | 1.66858e+06 | 41648.2 | 0.177162 | 1.14161 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3652.66 | 0.255576 | 2982.79ms | 94653 | 160 | 638277 | 24713 | 0.102649 | 0.677087 | 1(Win) | true |
| Jsonifier | 3069.12 | 0.134104 | 3365.14ms | 94653 | 1280 | 1.99129e+06 | 29411.7 | 0.132904 | 0.805938 | 2(Loss) | true |
| Glaze | 2831.35 | 0.0530808 | 3655.17ms | 94653 | 4890 | 1.40044e+06 | 31881.6 | 0.0248488 | 0.873684 | 3(Loss) | true |
| simdjson (ondemand) | 2823.03 | 0.063728 | 3781.28ms | 94653 | 2560 | 1.06301e+06 | 31975.6 | 0.498262 | 0.876315 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2904.9 | 0.433648 | 4176.28ms | 124597 | 30 | 943953 | 40905.1 | 0.65831 | 0.851725 | 1(Win) | true |
| Jsonifier | 2860.83 | 0.102084 | 4277.02ms | 124597 | 1280 | 2.30123e+06 | 41535.1 | 0.46055 | 0.864896 | 2(Loss) | true |
| simdjson (ondemand) | 2689.31 | 0.256337 | 4278.29ms | 124597 | 160 | 2.05246e+06 | 44184.1 | 0.531515 | 0.920065 | 3(Loss) | true |
| Glaze | 2312.39 | 0.128251 | 5052.7ms | 124597 | 320 | 1.38985e+06 | 51386.3 | 0.0130915 | 1.07013 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3741.48 | 0.530798 | 3775.95ms | 124597 | 30 | 852527 | 31758.8 | 0.649536 | 0.661117 | 1(Win) | true |
| Jsonifier | 3514.61 | 0.0949303 | 3917.03ms | 124597 | 1280 | 1.3185e+06 | 33808.8 | 0.675616 | 0.703906 | 2(Loss) | true |
| simdjson (ondemand) | 3384 | 0.165195 | 3948.95ms | 124597 | 320 | 1.07671e+06 | 35113.8 | 0.034596 | 0.731072 | 3(Loss) | true |
| Glaze | 2877.88 | 0.0591235 | 4671.66ms | 124597 | 4890 | 2.91407e+06 | 41289.1 | 0.816577 | 0.859757 | 4(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 911.615 | 0.167806 | 7467.86ms | 2251027 | 160 | 2.49847e+09 | 2.35488e+06 | 0.0895171 | 2.71585 | 1(Win) | true |
| Jsonifier (two-stage) | 851.929 | 0.101864 | 7613.98ms | 2251027 | 40 | 2.63544e+08 | 2.51987e+06 | 0.39834 | 2.90608 | 2(Loss) | true |
| Glaze | 755.838 | 0.129536 | 8894.47ms | 2251027 | 30 | 4.06076e+08 | 2.84022e+06 | 0.290481 | 3.27559 | 3(Loss) | true |
| simdjson (ondemand) | 731.894 | 0.530406 | 9099.07ms | 2251027 | 160 | 3.87259e+10 | 2.93314e+06 | 0.630148 | 3.38274 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1052.86 | 0.131002 | 7664.92ms | 2251027 | 80 | 5.70776e+08 | 2.03896e+06 | 1.90756 | 2.3515 | 1(Win) | true |
| Jsonifier (two-stage) | 1029.41 | 0.145852 | 7789.95ms | 2251027 | 160 | 1.48025e+09 | 2.08542e+06 | 1.44844 | 2.40508 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 891.633 | 0.682552 | 8772.34ms | 2251027 | 30 | 8.10181e+09 | 2.40766e+06 | 0.78977 | 2.77671 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 891.175 | 0.123411 | 8986.47ms | 2251027 | 80 | 7.07022e+08 | 2.4089e+06 | 0.0757632 | 2.77813 | 3(Tie) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1667.54 | 0.261509 | 7712.86ms | 2090326 | 40 | 3.90939e+08 | 1.19547e+06 | 0.811223 | 1.48469 | 1(Win) | true |
| Glaze | 970.73 | 0.183646 | 6449.11ms | 2090234 | 80 | 1.13775e+09 | 2.05351e+06 | 0.115018 | 2.55045 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1613.88 | 0.118334 | 7725.62ms | 2090326 | 80 | 1.70919e+08 | 1.23521e+06 | 0.46802 | 1.53404 | 1(Win) | true |
| Glaze | 1011.7 | 0.0793222 | 6077.2ms | 2090234 | 30 | 7.32814e+07 | 1.97034e+06 | 0.477021 | 2.44716 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1859.03 | 0.142515 | 8404.98ms | 5373214 | 160 | 2.4691e+09 | 2.75644e+06 | 0.793049 | 1.33175 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1855.99 | 0.169264 | 8708.78ms | 5373214 | 40 | 8.73588e+08 | 2.76094e+06 | 1.91021 | 1.33395 | 1(Tie) | true |
| simdjson (ondemand) | 1703.06 | 0.176613 | 9623.02ms | 5373214 | 80 | 2.25914e+09 | 3.00887e+06 | 2.17832 | 1.45368 | 3(Loss) | true |
| Glaze | 1531.13 | 0.15961 | 5043.3ms | 5373214 | 40 | 1.14137e+09 | 3.34675e+06 | 0.808464 | 1.61696 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2334.7 | 0.200417 | 8344ms | 5373214 | 40 | 7.73991e+08 | 2.19484e+06 | 0.172053 | 1.06043 | 1(Win) | true |
| Jsonifier | 2119.32 | 0.608119 | 8593.81ms | 5373214 | 40 | 8.64796e+09 | 2.4179e+06 | 0.693752 | 1.1682 | 2(Loss) | true |
| simdjson (ondemand) | 2032.25 | 0.20606 | 9340.73ms | 5373214 | 80 | 2.15969e+09 | 2.52149e+06 | 0.964587 | 1.2182 | 3(Loss) | true |
| Glaze | 1744.05 | 1.26525 | 5108.75ms | 5373214 | 80 | 1.10559e+11 | 2.93816e+06 | 0.257787 | 1.41956 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4692.03 | 0.132747 | 8705.62ms | 6661989 | 320 | 1.03393e+09 | 1.35408e+06 | 0.263683 | 0.52764 | 1(Win) | true |
| Glaze | 3057.59 | 0.351291 | 6451.35ms | 6661897 | 30 | 1.59843e+09 | 2.07787e+06 | 0.963165 | 0.809658 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4721.42 | 0.173699 | 8527.95ms | 6661989 | 160 | 8.74133e+08 | 1.34565e+06 | 0.0104627 | 0.524369 | 1(Win) | true |
| Glaze | 3413.18 | 0.165103 | 5738.56ms | 6661897 | 40 | 3.77788e+08 | 1.8614e+06 | 0.435627 | 0.725364 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 51573.7 | 0.341427 | 4304.29ms | 2251027 | 2560 | 5.17061e+07 | 41624.9 | 0.669452 | 0.0479677 | 1(Win) | true |
| Glaze | 19628.9 | 0.31717 | 5818.03ms | 2251027 | 160 | 1.92518e+07 | 109366 | 0.236399 | 0.126101 | 2(Loss) | true |
| Jsonifier (two-stage) | 14089.7 | 0.305411 | 7824.06ms | 2251027 | 320 | 6.92907e+07 | 152363 | 0.576005 | 0.175679 | 3(Loss) | true |
| simdjson (ondemand) | 9396.21 | 0.267048 | 5822.32ms | 2251027 | 160 | 5.95598e+07 | 228469 | 0.0375109 | 0.263459 | 4(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 53392.9 | 0.113673 | 4152.09ms | 2251027 | 2560 | 5.34752e+06 | 40206.6 | 0.27206 | 0.0463355 | 1(Win) | true |
| Glaze | 19193.6 | 0.195636 | 5735.85ms | 2251027 | 160 | 7.6607e+06 | 111847 | 0.303361 | 0.128959 | 2(Loss) | true |
| Jsonifier (two-stage) | 14020 | 0.158347 | 7887.82ms | 2251027 | 1280 | 7.52476e+07 | 153120 | 0.0812523 | 0.176552 | 3(Loss) | true |
| simdjson (ondemand) | 9281.87 | 0.330275 | 5772.88ms | 2251027 | 160 | 9.33604e+07 | 231284 | 0.466907 | 0.266701 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 51705.1 | 0.497922 | 5020.78ms | 5373214 | 160 | 3.89623e+07 | 99106.2 | 0.000403609 | 0.0478688 | 1(Win) | true |
| Glaze | 19802.3 | 0.141226 | 6741.28ms | 5373214 | 320 | 4.27385e+07 | 258773 | 0.592917 | 0.125015 | 2(Loss) | true |
| Jsonifier (two-stage) | 18966.1 | 0.214045 | 7168.79ms | 5373214 | 40 | 1.33777e+07 | 270182 | 0.354545 | 0.130516 | 3(Loss) | true |
| simdjson (ondemand) | 11876.2 | 0.836858 | 5385.59ms | 5373214 | 40 | 5.21527e+08 | 431476 | 0.00577635 | 0.208449 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 51826.7 | 0.15358 | 5090.55ms | 5373214 | 2560 | 5.90294e+07 | 98873.6 | 0.267484 | 0.0477575 | 1(Win) | true |
| Glaze | 19098 | 0.177588 | 6650.38ms | 5373214 | 160 | 3.63278e+07 | 268315 | 0.122758 | 0.12962 | 2(Loss) | true |
| Jsonifier (two-stage) | 18571.9 | 0.190909 | 7176.71ms | 5373214 | 320 | 8.87889e+07 | 275917 | 1.16316 | 0.133295 | 3(Loss) | true |
| simdjson (ondemand) | 11947.5 | 0.160511 | 5272.7ms | 5373214 | 40 | 1.89576e+07 | 428901 | 0.442206 | 0.207212 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1985.57 | 0.170426 | 6102.35ms | 500299 | 1280 | 2.14671e+08 | 240295 | 0.267 | 1.24672 | 1(Win) | true |
| Jsonifier (two-stage) | 1732.16 | 0.226189 | 6968.61ms | 500299 | 1280 | 4.96864e+08 | 275449 | 0.469978 | 1.42909 | 2(Loss) | true |
| Glaze | 1457.43 | 0.135726 | 8326.89ms | 500299 | 80 | 1.57943e+07 | 327372 | 0.0513899 | 1.69858 | 3(Loss) | true |
| simdjson (ondemand) | 1335.69 | 0.269145 | 9050.21ms | 500299 | 320 | 2.9578e+08 | 357209 | 0.460429 | 1.85339 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2456.37 | 0.19174 | 5915.87ms | 500299 | 640 | 8.87726e+07 | 194239 | 0.224709 | 1.00777 | 1(Win) | true |
| Jsonifier (two-stage) | 2112.83 | 0.201998 | 6854.17ms | 500299 | 80 | 1.66462e+07 | 225821 | 0.185001 | 1.17164 | 2(Loss) | true |
| Glaze | 1674.19 | 0.452736 | 8124.02ms | 500299 | 160 | 2.66353e+08 | 284986 | 0.0974863 | 1.47867 | 3(Loss) | true |
| simdjson (ondemand) | 1640.76 | 0.0867891 | 8345.82ms | 500299 | 1280 | 8.15289e+07 | 290794 | 0.571405 | 1.5088 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10136.8 | 0.171294 | 4811.7ms | 500299 | 640 | 4.16027e+06 | 47068.3 | 0.416025 | 0.244099 | 1(Win) | true |
| Glaze | 3701.69 | 0.14624 | 6513.08ms | 500299 | 2560 | 9.09566e+07 | 128893 | 0.317206 | 0.668641 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9608.58 | 0.480914 | 4950.87ms | 500299 | 320 | 1.82485e+07 | 49655.9 | 0.133672 | 0.257519 | 1(Win) | true |
| Glaze | 4029.13 | 0.240417 | 6043.22ms | 500299 | 160 | 1.29684e+07 | 118418 | 0.040924 | 0.614334 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3568.99 | 0.216079 | 7886.93ms | 1151920 | 640 | 2.83113e+08 | 307806 | 0.00590485 | 0.693593 | 1(Win) | true |
| Jsonifier | 3523.35 | 0.286003 | 8074.67ms | 1151920 | 640 | 5.08924e+08 | 311793 | 0.0743262 | 0.702605 | 2(Loss) | true |
| simdjson (ondemand) | 2957.78 | 0.169869 | 9614.79ms | 1151920 | 1280 | 5.09508e+08 | 371413 | 0.386288 | 0.83696 | 3(Loss) | true |
| Glaze | 2343.18 | 0.181947 | 6069.25ms | 1151920 | 30 | 2.18297e+07 | 468832 | 0.0472461 | 1.05653 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4376.45 | 0.2636 | 7499.36ms | 1151920 | 320 | 1.40102e+08 | 251016 | 0.106869 | 0.565654 | 1(Win) | true |
| Jsonifier | 4091.2 | 0.115329 | 7811.49ms | 1151920 | 640 | 6.13765e+07 | 268517 | 0.240381 | 0.605099 | 2(Loss) | true |
| simdjson (ondemand) | 3452.07 | 0.43363 | 8922.36ms | 1151920 | 80 | 1.5234e+08 | 318232 | 0.312251 | 0.717135 | 3(Loss) | true |
| Glaze | 2694.16 | 0.307717 | 5912.01ms | 1151920 | 40 | 6.29738e+07 | 407754 | 1.57465 | 0.918905 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14497.7 | 0.269375 | 5001.3ms | 1439562 | 160 | 1.04111e+07 | 94695.8 | 0.302534 | 0.170715 | 1(Win) | true |
| Glaze | 4974.77 | 0.184458 | 7032.58ms | 1439584 | 1280 | 3.31692e+08 | 275971 | 0.23336 | 0.497603 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16024.7 | 0.119791 | 8645.91ms | 1439562 | 4890 | 5.1503e+07 | 85672.1 | 0.471523 | 0.154451 | 1(Win) | true |
| Glaze | 6059.5 | 0.176965 | 5977.47ms | 1439584 | 320 | 5.14427e+07 | 226569 | 0.0287468 | 0.408537 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7926.13 | 0.127685 | 6018.55ms | 500299 | 640 | 3.78091e+06 | 60196.1 | 0.0860482 | 0.31222 | 1(Win) | true |
| Jsonifier (two-stage) | 7410.87 | 0.148917 | 6416.64ms | 500299 | 1280 | 1.17658e+07 | 64381.4 | 0.197786 | 0.333848 | 2(Loss) | true |
| Glaze | 7265.93 | 0.132666 | 6668.02ms | 500299 | 2560 | 1.94284e+07 | 65665.7 | 0.188218 | 0.340609 | 3(Loss) | true |
| simdjson (ondemand) | 5899.63 | 0.43374 | 8375.01ms | 500299 | 40 | 4.92185e+06 | 80873.3 | 0.274596 | 0.41947 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7988.74 | 0.123552 | 5954.95ms | 500299 | 2560 | 1.39394e+07 | 59724.4 | 0.226888 | 0.309771 | 1(Win) | true |
| Jsonifier (two-stage) | 7786.8 | 0.173972 | 6282.59ms | 500299 | 1280 | 1.45448e+07 | 61273.2 | 0.144224 | 0.317782 | 2(Loss) | true |
| Glaze | 7548.98 | 0.283689 | 6565.14ms | 500299 | 160 | 5.14384e+06 | 63203.5 | 0.367614 | 0.327836 | 3(Loss) | true |
| simdjson (ondemand) | 5956.23 | 1.2364 | 8270.25ms | 500299 | 40 | 3.92371e+07 | 80104.8 | 0.164669 | 0.415515 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19607.7 | 0.305237 | 5612.83ms | 1151920 | 320 | 9.35871e+06 | 56026.8 | 0.985824 | 0.1262 | 1(Win) | true |
| Jsonifier (two-stage) | 12316 | 0.130138 | 9003.68ms | 1151920 | 2560 | 3.44949e+07 | 89197.8 | 0.145821 | 0.200927 | 2(Loss) | true |
| Glaze | 11469.7 | 0.120158 | 9489.04ms | 1151920 | 2560 | 3.39066e+07 | 95778.7 | 1.31399 | 0.215788 | 3(Loss) | true |
| simdjson (ondemand) | 9224.64 | 0.360469 | 5998.93ms | 1151920 | 1280 | 2.3588e+08 | 119089 | 0.0152226 | 0.268301 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20797.5 | 0.661649 | 5494.64ms | 1151920 | 40 | 4.88582e+06 | 52821.5 | 0.483236 | 0.118984 | 1(Win) | true |
| Jsonifier (two-stage) | 12346.5 | 0.11873 | 9004.86ms | 1151920 | 4890 | 5.45742e+07 | 88976.9 | 0.0300123 | 0.200453 | 2(Loss) | true |
| Glaze | 12027.8 | 0.230518 | 9544.98ms | 1151920 | 160 | 7.09255e+06 | 91334.6 | 0.477921 | 0.205783 | 3(Loss) | true |
| simdjson (ondemand) | 9575.56 | 0.354292 | 5909.41ms | 1151920 | 40 | 6.60844e+06 | 114725 | 0.115636 | 0.258482 | 4(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2217.49 | 0.170938 | 2454.32ms | 56369 | 640 | 1.09904e+06 | 24242.6 | 0.507215 | 1.11522 | 1(Win) | true |
| Jsonifier (two-stage) | 2060.35 | 0.109001 | 2647.9ms | 56369 | 4890 | 3.9552e+06 | 26091.5 | 0.422014 | 1.2004 | 2(Loss) | true |
| Glaze | 1590.82 | 0.708558 | 3383.24ms | 56369 | 30 | 1.71993e+06 | 33792.4 | 0.130431 | 1.55503 | 3(Loss) | true |
| simdjson (ondemand) | 1447.22 | 0.0604309 | 3696.31ms | 56369 | 4890 | 2.46397e+06 | 37145.4 | 0.0171235 | 1.70947 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3075.25 | 0.39216 | 2133.04ms | 56369 | 80 | 375956 | 17480.8 | 0.0525139 | 0.803831 | 1(Win) | true |
| Jsonifier (two-stage) | 2705.49 | 0.319655 | 2409.74ms | 56369 | 320 | 1.29093e+06 | 19869.9 | 0.188059 | 0.913834 | 2(Loss) | true |
| Glaze | 2010.89 | 0.0739619 | 3056.68ms | 56369 | 2560 | 1.00083e+06 | 26733.3 | 0.235497 | 1.22996 | 3(Loss) | true |
| simdjson (ondemand) | 1886.61 | 0.454912 | 3243.48ms | 56369 | 40 | 672094 | 28494.3 | 0.245149 | 1.31115 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15438 | 0.490786 | 362.264ms | 56369 | 640 | 186924 | 3482.17 | 0.754653 | 0.15919 | 1(Win) | true |
| Glaze | 3923.5 | 0.172299 | 1432.66ms | 56369 | 1280 | 713361 | 13701.5 | 0.0763789 | 0.629851 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15272.9 | 0.0503028 | 347.774ms | 56369 | 40 | 125.395 | 3519.8 | 0.0615187 | 0.160847 | 1(Win) | true |
| Glaze | 4023.6 | 0.1765 | 1336.47ms | 56369 | 640 | 355894 | 13360.6 | 0.493797 | 0.614084 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2798.89 | 0.243816 | 2839.17ms | 83958 | 4890 | 2.37896e+07 | 28607.3 | 0.48216 | 0.883722 | 1(Win) | true |
| Jsonifier (two-stage) | 2288.59 | 0.207713 | 3481.29ms | 83958 | 320 | 1.68993e+06 | 34986 | 0.752288 | 1.08096 | 2(Loss) | true |
| simdjson (ondemand) | 2150.28 | 0.084791 | 3764.12ms | 83958 | 4890 | 4.87465e+06 | 37236.4 | 1.31543 | 1.15057 | 3(Loss) | true |
| Glaze | 1940.58 | 0.537825 | 4265.06ms | 83958 | 40 | 1.96971e+06 | 41260.1 | 0.01246 | 1.27497 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3580.15 | 0.160364 | 2569.28ms | 83958 | 1280 | 1.64643e+06 | 22364.6 | 0.633807 | 0.69071 | 1(Win) | true |
| Jsonifier (two-stage) | 2954.73 | 0.0559905 | 3169.51ms | 83958 | 30 | 6906.19 | 27098.4 | 2.1696 | 0.83706 | 2(Loss) | true |
| simdjson (ondemand) | 2569.99 | 0.112687 | 3526.98ms | 83958 | 4890 | 6.02729e+06 | 31155.3 | 0.388025 | 0.962509 | 3(Loss) | true |
| Glaze | 2260.09 | 0.111276 | 3844.96ms | 83958 | 2560 | 3.9785e+06 | 35427.2 | 0.548871 | 1.09463 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17333.1 | 0.328715 | 525.763ms | 94370 | 160 | 46609.4 | 5192.26 | 0.61403 | 0.142087 | 1(Win) | true |
| Glaze | 3414.72 | 0.132963 | 2762.17ms | 94370 | 1280 | 1.57193e+06 | 26356 | 0.17137 | 0.724334 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18267.6 | 0.0521669 | 511.069ms | 94370 | 30 | 198.161 | 4926.67 | 0.141608 | 0.134869 | 1(Win) | true |
| Glaze | 3676.23 | 0.378319 | 2538.87ms | 94370 | 160 | 1.37246e+06 | 24481.1 | 0.100869 | 0.672757 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2824.42 | 0.150652 | 1895.46ms | 56369 | 2560 | 2.10481e+06 | 19033.1 | 0.27162 | 0.875308 | 1(Win) | true |
| simdjson (ondemand) | 2433.12 | 0.372906 | 2303.17ms | 56369 | 160 | 1.0861e+06 | 22094.1 | 0.355333 | 1.01637 | 2(Loss) | true |
| Jsonifier | 1597.22 | 0.0796917 | 3335.59ms | 56369 | 4890 | 3.51791e+06 | 33657 | 0.373851 | 1.54883 | 3(Loss) | true |
| Glaze | 1575.72 | 0.126078 | 3423.57ms | 56369 | 2560 | 4.73628e+06 | 34116.2 | 0.553897 | 1.57002 | 4(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3542.53 | 0.407748 | 1845.83ms | 56369 | 640 | 2.45029e+06 | 15175 | 0.182675 | 0.697613 | 1(Win) | true |
| simdjson (ondemand) | 3127.03 | 0.253415 | 2051.53ms | 56369 | 30 | 56938.4 | 17191.3 | 0.340474 | 0.790572 | 2(Loss) | true |
| Jsonifier | 1905 | 0.100309 | 3155.07ms | 56369 | 2560 | 2.0512e+06 | 28219.3 | 0.336923 | 1.29843 | 3(Loss) | true |
| Glaze | 1868.84 | 0.0837646 | 3227.41ms | 56369 | 4890 | 2.839e+06 | 28765.2 | 0.644649 | 1.3236 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3701.79 | 0.168804 | 2242.93ms | 83958 | 1280 | 1.70638e+06 | 21629.7 | 0.916787 | 0.667972 | 1(Win) | true |
| simdjson (ondemand) | 3453.1 | 0.528938 | 2409.96ms | 83958 | 160 | 2.40677e+06 | 23187.4 | 0.762976 | 0.716181 | 2(Loss) | true |
| Jsonifier | 2180.02 | 0.31152 | 3845.2ms | 83958 | 320 | 4.18915e+06 | 36728.4 | 0.928349 | 1.13489 | 3(Loss) | true |
| Glaze | 1890.95 | 0.444063 | 4264.36ms | 83958 | 40 | 1.41421e+06 | 42343 | 0.265979 | 1.30853 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4527.03 | 0.269027 | 2099.66ms | 83958 | 640 | 1.44901e+06 | 17686.8 | 0.162507 | 0.546039 | 1(Win) | true |
| simdjson (ondemand) | 4103.95 | 0.234645 | 2261.49ms | 83958 | 320 | 670641 | 19510.1 | 0.000512557 | 0.602423 | 2(Loss) | true |
| Jsonifier | 2519.39 | 0.395392 | 3585.68ms | 83958 | 160 | 2.52644e+06 | 31780.9 | 0.386294 | 0.981904 | 3(Loss) | true |
| Glaze | 2116.33 | 0.304555 | 4103.09ms | 83958 | 320 | 4.24856e+06 | 37833.8 | 0.201677 | 1.16904 | 4(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1922.3 | 0.178084 | 2507.23ms | 53331 | 1280 | 2.84168e+06 | 26458.1 | 0.116209 | 1.28662 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1882.75 | 1.05675 | 2753.42ms | 53331 | 40 | 3.2597e+06 | 27013.8 | 0.0189065 | 1.31377 | 1(Tie) | true |
| simdjson (ondemand) | 1547.13 | 0.0917226 | 3355.27ms | 53331 | 4890 | 4.44596e+06 | 32873.9 | 1.52714 | 1.59893 | 3(Loss) | true |
| Glaze | 1479.36 | 0.147637 | 3474.71ms | 53331 | 2560 | 6.59546e+06 | 34380.1 | 0.216997 | 1.67227 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2851.51 | 0.114006 | 2212.8ms | 53331 | 4890 | 2.02197e+06 | 17836.3 | 0.344946 | 0.86692 | 1(Win) | true |
| Jsonifier (two-stage) | 2493.83 | 0.528232 | 2550.47ms | 53331 | 30 | 348175 | 20394.5 | 0.0772044 | 0.991423 | 2(Loss) | true |
| simdjson (ondemand) | 1997.85 | 0.0936959 | 3197.66ms | 53331 | 2560 | 1.45651e+06 | 25457.6 | 0.108769 | 1.23793 | 3(Loss) | true |
| Glaze | 1825.82 | 0.329298 | 3209.97ms | 53331 | 320 | 2.69261e+06 | 27856.2 | 0.636489 | 1.35468 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17388.9 | 0.123878 | 342.177ms | 58581 | 30 | 475.2 | 3212.8 | 0.198807 | 0.141167 | 1(Win) | true |
| Glaze | 5834.51 | 0.116645 | 973.673ms | 58581 | 4890 | 610021 | 9575.3 | 0.330138 | 0.42317 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16755.5 | 0.18308 | 337.415ms | 58581 | 4890 | 182217 | 3334.26 | 0.0528913 | 0.146555 | 1(Win) | true |
| Glaze | 6543.95 | 0.199514 | 868.901ms | 58581 | 2560 | 742714 | 8537.22 | 0.00122169 | 0.377181 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2409.23 | 0.511572 | 2690.2ms | 65103 | 80 | 1.39043e+06 | 25770.5 | 0.410311 | 1.02662 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2128.08 | 0.794572 | 2870.99ms | 65103 | 80 | 4.29916e+06 | 29175.2 | 1.03292 | 1.16226 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2099.6 | 0.280481 | 3077.36ms | 65103 | 160 | 1.10066e+06 | 29570.9 | 0.62876 | 1.17678 | 2(Tie) | true |
| Glaze | 1673.19 | 0.116498 | 3786.41ms | 65103 | 2560 | 4.78399e+06 | 37107.1 | 0.036247 | 1.47866 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3176.53 | 0.131945 | 2490.05ms | 65103 | 30 | 19952.9 | 19545.6 | 0.138672 | 0.778483 | 1(Win) | true |
| Jsonifier (two-stage) | 2824.97 | 0.174487 | 2676.03ms | 65103 | 320 | 470597 | 21977.9 | 0.177165 | 0.875266 | 2(Loss) | true |
| simdjson (ondemand) | 2263.71 | 0.158864 | 3281.35ms | 65103 | 640 | 1.21504e+06 | 27427.2 | 0.203622 | 1.09257 | 3(Loss) | true |
| Glaze | 2055.3 | 0.206174 | 3616.42ms | 65103 | 640 | 2.48256e+06 | 30208.3 | 0.0768747 | 1.20358 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15971.4 | 0.210407 | 479.582ms | 78778 | 2560 | 250775 | 4703.94 | 0.434512 | 0.154127 | 1(Win) | true |
| Glaze | 4945.4 | 0.159975 | 1524.32ms | 78778 | 1280 | 756002 | 15191.6 | 0.331314 | 0.499655 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16451.1 | 0.362033 | 471.813ms | 78778 | 320 | 87471 | 4566.77 | 0.377801 | 0.149623 | 1(Win) | true |
| Glaze | 5599.25 | 0.189909 | 1358.07ms | 78778 | 1280 | 831095 | 13417.6 | 0.166587 | 0.441241 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11221.8 | 0.0531316 | 469.307ms | 53331 | 80 | 463.909 | 4532.3 | 0.404849 | 0.219135 | 1(Win) | true |
| Jsonifier | 10559 | 0.32263 | 483.618ms | 53331 | 640 | 154562 | 4816.77 | 0.15097 | 0.233167 | 2(Loss) | true |
| simdjson (ondemand) | 7089.68 | 0.895584 | 678.511ms | 53331 | 80 | 330224 | 7173.86 | 0.0398859 | 0.347833 | 3(Loss) | true |
| Glaze | 6724.41 | 0.485454 | 769.915ms | 53331 | 640 | 862835 | 7563.55 | 0.0198152 | 0.366924 | 4(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11765.7 | 0.0766819 | 461.411ms | 53331 | 30 | 329.633 | 4322.77 | 0.325695 | 0.208984 | 1(Win) | true |
| Jsonifier | 11249.4 | 0.234303 | 480.424ms | 53331 | 1280 | 143636 | 4521.15 | 0.322947 | 0.218828 | 2(Loss) | true |
| simdjson (ondemand) | 7925.6 | 0.0611189 | 644.381ms | 53331 | 30 | 461.495 | 6417.23 | 0.564023 | 0.310989 | 3(Loss) | true |
| Glaze | 6964.38 | 0.115164 | 747.281ms | 53331 | 4890 | 345890 | 7302.93 | 0.227794 | 0.354183 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11479.7 | 0.0813886 | 552.684ms | 65103 | 30 | 581.289 | 5408.43 | 0.539437 | 0.214579 | 1(Win) | true |
| Jsonifier | 10953.1 | 0.135213 | 571.044ms | 65103 | 30 | 1762.33 | 5668.47 | 0.105372 | 0.224975 | 2(Loss) | true |
| simdjson (ondemand) | 8818.1 | 0.613594 | 734.136ms | 65103 | 160 | 298631 | 7040.87 | 0.0206871 | 0.279698 | 3(Loss) | true |
| Glaze | 6896.04 | 0.112767 | 892.193ms | 65103 | 4890 | 504051 | 9003.3 | 0.252718 | 0.357934 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12253.8 | 0.298877 | 541.684ms | 65103 | 640 | 146765 | 5066.74 | 0.342271 | 0.200909 | 1(Win) | true |
| Jsonifier | 11560.8 | 0.0465506 | 570.574ms | 65103 | 40 | 250 | 5370.5 | 0.253213 | 0.21317 | 2(Loss) | true |
| simdjson (ondemand) | 8778.44 | 0.14175 | 695.685ms | 65103 | 4890 | 491496 | 7072.68 | 0.464178 | 0.280882 | 3(Loss) | true |
| Glaze | 7041.91 | 0.419858 | 873.884ms | 65103 | 640 | 877014 | 8816.8 | 0.987624 | 0.350491 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2277.48 | 0.143865 | 511.041ms | 11812 | 40 | 2025.38 | 4946.18 | 0.164877 | 1.08152 | 1(Win) | true |
| Jsonifier (two-stage) | 1846.04 | 0.0622898 | 614.362ms | 11812 | 30 | 433.43 | 6102.13 | 0.269483 | 1.33507 | 2(Loss) | true |
| Glaze | 1550.6 | 0.216809 | 740.89ms | 11812 | 30 | 7442.58 | 7264.8 | 0.298672 | 1.59069 | 3(Loss) | true |
| simdjson (ondemand) | 1304.19 | 0.196463 | 901.793ms | 11812 | 40 | 11518.2 | 8637.4 | 0.134093 | 1.89248 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2436.47 | 0.308779 | 512.716ms | 11812 | 1280 | 260873 | 4623.41 | 0.185729 | 1.00931 | 1(Win) | true |
| Jsonifier (two-stage) | 2120.76 | 0.167268 | 588.002ms | 11812 | 2560 | 202083 | 5311.67 | 0.00786214 | 1.16153 | 2(Loss) | true |
| Glaze | 1708.54 | 0.308354 | 705.34ms | 11812 | 1280 | 529059 | 6593.22 | 0.0479771 | 1.44337 | 3(Loss) | true |
| simdjson (ondemand) | 1356.73 | 0.796871 | 880.317ms | 11812 | 80 | 350209 | 8302.91 | 0.181138 | 1.81872 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11871.3 | 0.0649648 | 101.047ms | 11812 | 320 | 121.606 | 948.909 | 0.0365418 | 0.20254 | 1(Win) | true |
| Glaze | 2985.65 | 0.130006 | 385.659ms | 11812 | 80 | 1924.81 | 3772.97 | 0.117805 | 0.823441 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12257.7 | 0.0738367 | 97.3166ms | 11812 | 80 | 36.8354 | 919 | 0.149843 | 0.195926 | 1(Win) | true |
| Glaze | 3219.4 | 0.369068 | 351.65ms | 11812 | 1280 | 213462 | 3499.04 | 0.116843 | 0.763118 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3646.2 | 0.123584 | 753.1ms | 25388 | 80 | 5387.58 | 6640.31 | 0.168007 | 0.676417 | 1(Win) | true |
| Jsonifier (two-stage) | 3290.93 | 0.184312 | 741.537ms | 25388 | 1280 | 235362 | 7357.15 | 0.150625 | 0.749433 | 2(Loss) | true |
| simdjson (ondemand) | 2532.23 | 0.0800456 | 965.054ms | 25388 | 40 | 2343.08 | 9561.5 | 0.278625 | 0.97497 | 3(Loss) | true |
| Glaze | 2120 | 0.257279 | 1149.92ms | 25388 | 640 | 552554 | 11420.7 | 0.840318 | 1.16511 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3795.44 | 0.528704 | 700.823ms | 25388 | 160 | 182002 | 6379.2 | 0.122422 | 0.649657 | 1(Win) | true |
| Jsonifier (two-stage) | 3615.22 | 0.107984 | 750.592ms | 25388 | 40 | 2092.01 | 6697.2 | 0.263489 | 0.681978 | 2(Loss) | true |
| simdjson (ondemand) | 2826.52 | 0.293473 | 948.676ms | 25388 | 320 | 202227 | 8565.97 | 0.352732 | 0.873229 | 3(Loss) | true |
| Glaze | 2328.69 | 0.348983 | 1106.77ms | 25388 | 320 | 421301 | 10397.2 | 0.12962 | 1.06054 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16926 | 0.0685533 | 180.128ms | 31235 | 80 | 116.446 | 1759.9 | 0.399338 | 0.143973 | 1(Win) | true |
| Glaze | 5137.02 | 0.0755603 | 590.813ms | 31235 | 40 | 767.908 | 5798.7 | 0.218536 | 0.479669 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18329.6 | 0.238587 | 175.369ms | 31235 | 30 | 451.016 | 1625.13 | 0.164359 | 0.133092 | 1(Win) | true |
| Glaze | 5420.52 | 0.159242 | 557.435ms | 31235 | 4890 | 374478 | 5495.41 | 0.15014 | 0.454488 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3625.23 | 0.156243 | 371.18ms | 11812 | 30 | 707.126 | 3107.33 | 0.734746 | 0.676707 | 1(Win) | true |
| simdjson (ondemand) | 2830.96 | 0.384567 | 394.958ms | 11812 | 1280 | 299732 | 3979.15 | 0.0202267 | 0.868714 | 2(Loss) | true |
| Jsonifier | 2781.23 | 0.0546469 | 420.157ms | 11812 | 40 | 195.959 | 4050.3 | 0.170648 | 0.884418 | 3(Loss) | true |
| Glaze | 2486.96 | 0.0673072 | 477.684ms | 11812 | 80 | 743.568 | 4529.54 | 0.0829969 | 0.989601 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3487.01 | 0.164486 | 334.562ms | 11812 | 4890 | 138073 | 3230.5 | 0.0202992 | 0.704067 | 1(Win) | true |
| simdjson (ondemand) | 2856.4 | 0.0429169 | 424.718ms | 11812 | 80 | 229.169 | 3943.71 | 0.463457 | 0.860912 | 2(Loss) | true |
| Jsonifier | 2781.62 | 0.0452681 | 418.773ms | 11812 | 30 | 100.823 | 4049.73 | 0.287257 | 0.884699 | 3(Loss) | true |
| Glaze | 2498.65 | 0.4715 | 463.791ms | 11812 | 320 | 144594 | 4508.35 | 0.0190655 | 0.985068 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 5504.45 | 0.035112 | 460.459ms | 25388 | 30 | 71.5586 | 4398.6 | 0.189814 | 0.446951 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5412.82 | 1.93444 | 406.269ms | 25388 | 80 | 598976 | 4473.06 | 0.453716 | 0.454318 | 1(Tie) | true |
| Jsonifier | 4369.52 | 0.218914 | 585.173ms | 25388 | 1280 | 188343 | 5541.08 | 0.598763 | 0.563967 | 3(Loss) | true |
| Glaze | 3477.4 | 0.247877 | 705.635ms | 25388 | 640 | 190633 | 6962.63 | 0.229294 | 0.709171 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6177.84 | 0.084545 | 412.646ms | 25388 | 40 | 439.156 | 3919.15 | 0.0777625 | 0.39789 | 1(Win) | true |
| simdjson (ondemand) | 5228.9 | 0.285141 | 475.109ms | 25388 | 2560 | 446267 | 4630.4 | 0.918636 | 0.470751 | 2(Loss) | true |
| Jsonifier | 4304.28 | 0.0495324 | 569.181ms | 25388 | 30 | 232.892 | 5625.07 | 0.418385 | 0.572541 | 3(Loss) | true |
| Glaze | 3562.94 | 0.498016 | 693.825ms | 25388 | 160 | 183252 | 6795.48 | 0.50813 | 0.692133 | 4(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2766.47 | 0.29529 | 3821.83ms | 108313 | 320 | 3.89006e+06 | 37338.3 | 0.00350667 | 0.894312 | 1(Win) | true |
| Jsonifier (two-stage) | 2589.94 | 0.288571 | 4037.7ms | 108313 | 640 | 8.47748e+06 | 39883.3 | 0.0254322 | 0.955264 | 2(Loss) | true |
| Glaze | 1732.64 | 0.387288 | 6169.11ms | 108313 | 40 | 2.13242e+06 | 59617.3 | 0.0794444 | 1.4283 | 3(Loss) | true |
| simdjson (ondemand) | 1671.62 | 0.11698 | 6133.46ms | 108313 | 2560 | 1.33766e+07 | 61793.4 | 0.321393 | 1.48045 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3225.37 | 0.120094 | 3443.9ms | 108313 | 2560 | 3.7869e+06 | 32025.9 | 0.766944 | 0.766992 | 1(Win) | true |
| Jsonifier (two-stage) | 3022.15 | 0.284367 | 3668.39ms | 108313 | 320 | 3.02299e+06 | 34179.4 | 0.228592 | 0.818554 | 2(Loss) | true |
| simdjson (ondemand) | 1843.06 | 0.114507 | 5805.62ms | 108313 | 1280 | 5.27177e+06 | 56045.6 | 0.0661662 | 1.34266 | 3(Loss) | true |
| Glaze | 1748.78 | 0.125846 | 5944.16ms | 108313 | 640 | 3.5363e+06 | 59067 | 0.228479 | 1.4151 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17536.9 | 0.398306 | 602.889ms | 108313 | 640 | 352266 | 5890.18 | 1.13662 | 0.14054 | 1(Win) | true |
| Glaze | 3790.18 | 0.183028 | 2752.36ms | 108313 | 640 | 1.59242e+06 | 27253.4 | 0.451031 | 0.652601 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17692 | 0.146611 | 586.363ms | 108313 | 4890 | 358303 | 5838.53 | 0.292205 | 0.139285 | 1(Win) | true |
| Glaze | 3984.77 | 0.189806 | 2565.2ms | 108313 | 2560 | 6.1975e+06 | 25922.5 | 0.464633 | 0.620683 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3828.25 | 0.175443 | 4525.24ms | 183677 | 4890 | 3.15128e+07 | 45756.6 | 0.789562 | 0.646328 | 1(Win) | true |
| Jsonifier | 3736.67 | 0.250032 | 4639.48ms | 183677 | 640 | 8.79252e+06 | 46878.1 | 0.31478 | 0.662196 | 2(Loss) | true |
| simdjson (ondemand) | 2680.09 | 0.0899925 | 6529.86ms | 183677 | 1280 | 4.42828e+06 | 65359.1 | 0.128368 | 0.923399 | 3(Loss) | true |
| Glaze | 2187.32 | 0.0862035 | 8080.43ms | 183677 | 2560 | 1.22004e+07 | 80083.5 | 0.0340081 | 1.13153 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4483.35 | 0.481077 | 4223.32ms | 183677 | 320 | 1.13053e+07 | 39070.8 | 0.340016 | 0.551828 | 1(Win) | true |
| Jsonifier | 4172.64 | 0.0952956 | 4401.6ms | 183677 | 2560 | 4.09707e+06 | 41980.1 | 0.182492 | 0.592971 | 2(Loss) | true |
| simdjson (ondemand) | 3042.55 | 0.284842 | 6280.96ms | 183677 | 80 | 2.15146e+06 | 57572.8 | 0.500369 | 0.813374 | 3(Loss) | true |
| Glaze | 2204.76 | 0.351095 | 7853.27ms | 183677 | 640 | 4.97982e+07 | 79449.8 | 0.471302 | 1.12256 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19884.4 | 0.0892696 | 1017.33ms | 213963 | 4890 | 410361 | 10261.8 | 0.440291 | 0.124173 | 1(Win) | true |
| Glaze | 3957.25 | 0.108439 | 5141.29ms | 213963 | 1280 | 4.00193e+06 | 51563.8 | 0.254639 | 0.625315 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19788.3 | 0.153672 | 1038.49ms | 213963 | 2560 | 642825 | 10311.7 | 0.158292 | 0.124787 | 1(Win) | true |
| Glaze | 4256.89 | 0.0818978 | 4752.37ms | 213963 | 1280 | 1.97264e+06 | 47934.3 | 0.111646 | 0.581277 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6893.13 | 0.127299 | 1553.14ms | 108313 | 2560 | 931572 | 14985.3 | 0.626901 | 0.358533 | 1(Win) | true |
| simdjson (ondemand) | 5839.56 | 0.157516 | 1802.01ms | 108313 | 2560 | 1.98741e+06 | 17688.9 | 0.0744113 | 0.423324 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 4258.23 | 0.128536 | 2433.91ms | 108313 | 2560 | 2.48882e+06 | 24257.8 | 0.0460481 | 0.580758 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 4249.57 | 0.282462 | 2434.79ms | 108313 | 160 | 754247 | 24307.3 | 0.0529186 | 0.581957 | 3(Tie) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7204.1 | 0.457337 | 1464ms | 108313 | 80 | 344005 | 14338.4 | 0.339664 | 0.342997 | 1(Win) | true |
| simdjson (ondemand) | 6356.61 | 0.358847 | 1687.02ms | 108313 | 160 | 544061 | 16250.1 | 0.114292 | 0.388814 | 2(Loss) | true |
| Glaze | 4428.14 | 0.332054 | 2378.07ms | 108313 | 160 | 959966 | 23327 | 0.0125675 | 0.558462 | 3(Loss) | true |
| Jsonifier | 4356.53 | 0.55659 | 2358.7ms | 108313 | 40 | 696644 | 23710.5 | 0.0887175 | 0.56767 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8901.65 | 0.190982 | 1960.11ms | 183677 | 4890 | 6.90657e+06 | 19678.2 | 0.066071 | 0.277735 | 1(Win) | true |
| simdjson (ondemand) | 8019.33 | 0.0691098 | 2176.24ms | 183677 | 4890 | 1.11435e+06 | 21843.2 | 0.480484 | 0.30831 | 2(Loss) | true |
| Jsonifier | 6302.25 | 0.158329 | 2953.58ms | 183677 | 640 | 1.23942e+06 | 27794.5 | 0.132012 | 0.392489 | 3(Loss) | true |
| Glaze | 5670.96 | 0.116931 | 3198.49ms | 183677 | 2560 | 3.33962e+06 | 30888.6 | 0.489116 | 0.436218 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9669.22 | 0.166309 | 1836.1ms | 183677 | 640 | 580952 | 18116 | 0.589266 | 0.255639 | 1(Win) | true |
| simdjson (ondemand) | 8722.64 | 0.314449 | 2035.26ms | 183677 | 640 | 2.55208e+06 | 20082 | 0.372329 | 0.283434 | 2(Loss) | true |
| Jsonifier | 6378.44 | 0.0823218 | 2835.69ms | 183677 | 4890 | 2.4993e+06 | 27462.5 | 0.284143 | 0.387788 | 3(Loss) | true |
| Glaze | 5662.54 | 0.220099 | 3088.92ms | 183677 | 4890 | 2.26691e+07 | 30934.6 | 0.202709 | 0.436855 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 851.298 | 0.676388 | 6275.21ms | 1834197 | 40 | 7.72647e+09 | 2.05478e+06 | 0.472743 | 2.90827 | 1(Win) | true |
| Jsonifier (two-stage) | 792.97 | 0.429889 | 6988ms | 1834197 | 30 | 2.69782e+09 | 2.20592e+06 | 1.54641 | 3.12219 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 663.415 | 0.203219 | 8512.38ms | 1834197 | 40 | 1.14845e+09 | 2.6367e+06 | 2.40964 | 3.7319 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 662.815 | 0.424115 | 8355.97ms | 1834197 | 160 | 2.00445e+10 | 2.63909e+06 | 0.451237 | 3.73528 | 3(Tie) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 978.35 | 0.166274 | 6346.67ms | 1834197 | 160 | 1.41407e+09 | 1.78794e+06 | 0.329515 | 2.53057 | 1(Win) | true |
| Jsonifier (two-stage) | 896.984 | 0.170133 | 6942.99ms | 1834197 | 80 | 8.80626e+08 | 1.95012e+06 | 0.977063 | 2.76013 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 731.36 | 0.369989 | 8398.35ms | 1834197 | 30 | 2.34924e+09 | 2.39175e+06 | 1.1042 | 3.38522 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 731.158 | 0.311702 | 8244.37ms | 1834197 | 160 | 8.89754e+09 | 2.39241e+06 | 1.12223 | 3.38614 | 3(Tie) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1991.17 | 0.188854 | 5836.44ms | 1922245 | 320 | 9.67392e+08 | 920664 | 0.0387625 | 1.24336 | 1(Win) | true |
| Glaze | 655.263 | 0.194561 | 8394.19ms | 1833577 | 160 | 4.31317e+09 | 2.6686e+06 | 0.757739 | 3.77834 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2053.36 | 0.243436 | 5813.92ms | 1922245 | 30 | 1.41702e+08 | 892778 | 0.198527 | 1.2057 | 1(Win) | true |
| Glaze | 665.214 | 0.285962 | 8144.66ms | 1833577 | 160 | 9.04093e+09 | 2.62868e+06 | 0.276337 | 3.72182 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2725.99 | 0.386138 | 7834.56ms | 7351818 | 160 | 1.57814e+10 | 2.572e+06 | 0.884712 | 0.908214 | 1(Win) | true |
| Jsonifier | 2661.91 | 0.262373 | 8348.1ms | 7351818 | 160 | 7.64123e+09 | 2.63392e+06 | 0.326422 | 0.930074 | 2(Loss) | true |
| simdjson (ondemand) | 2337.54 | 0.227101 | 9394.09ms | 7351818 | 160 | 7.42384e+09 | 2.9994e+06 | 0.342597 | 1.05911 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 2041.72 | 0.189708 | 5141.98ms | 7351818 | 30 | 1.27318e+09 | 3.43399e+06 | 2.70385 | 1.21261 | -(Loss) | false |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3007.46 | 0.27584 | 7995.65ms | 7351818 | 40 | 1.65412e+09 | 2.33128e+06 | 0.120607 | 0.823217 | 1(Win) | true |
| Jsonifier | 2832.85 | 0.583275 | 8340.55ms | 7351818 | 40 | 8.33584e+09 | 2.47498e+06 | 0.257687 | 0.873962 | 2(Loss) | true |
| simdjson (ondemand) | 2628.54 | 0.320267 | 9270.59ms | 7351818 | 80 | 5.83816e+09 | 2.66735e+06 | 2.32418 | 0.941868 | 3(Loss) | true |
| Glaze | 2216.54 | 0.479421 | 5192.17ms | 7351818 | 80 | 1.83976e+10 | 3.16314e+06 | 0.312581 | 1.11697 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7583.9 | 0.254656 | 7966.85ms | 10018896 | 160 | 1.64696e+09 | 1.25988e+06 | 0.0493333 | 0.326447 | 1(Win) | true |
| Glaze | 3026.73 | 0.295382 | 10094.8ms | 9930228 | 80 | 6.83328e+09 | 3.12885e+06 | 0.00726532 | 0.817906 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 7792.83 | 0.158765 | 7763.56ms | 10018896 | 40 | 1.51572e+08 | 1.2261e+06 | 3.29734 | 0.31769 | -(Win) | false |
| Glaze | 3834.44 | 0.349932 | 7778.44ms | 9930228 | 160 | 1.19509e+10 | 2.46977e+06 | 0.337023 | 0.645675 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 45119.9 | 0.732741 | 3901.38ms | 1834197 | 40 | 3.22788e+06 | 38768.4 | 0.887899 | 0.0548294 | 1(Win) | true |
| Glaze | 19520.8 | 0.143986 | 9061.97ms | 1834197 | 4890 | 8.14036e+07 | 89608.2 | 0.216816 | 0.126787 | 2(Loss) | true |
| Jsonifier (two-stage) | 7537.6 | 0.804635 | 5908.06ms | 1834197 | 320 | 1.11577e+09 | 232067 | 0.782495 | 0.328416 | 3(Loss) | true |
| simdjson (ondemand) | 5294.1 | 0.711274 | 8716.41ms | 1834197 | 40 | 2.20924e+08 | 330411 | 0.147555 | 0.467609 | 4(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 44755.6 | 0.516328 | 3935.62ms | 1834197 | 1280 | 5.21266e+07 | 39084 | 1.76609 | 0.0552789 | 1(Win) | true |
| Glaze | 19155.4 | 0.12626 | 9043.33ms | 1834197 | 640 | 8.50788e+06 | 91317.7 | 0.278021 | 0.12921 | 2(Loss) | true |
| Jsonifier (two-stage) | 7571.73 | 0.305452 | 5894.92ms | 1834197 | 320 | 1.59345e+08 | 231021 | 1.01269 | 0.326933 | 3(Loss) | true |
| simdjson (ondemand) | 5147.07 | 0.173649 | 8728.28ms | 1834197 | 1280 | 4.45787e+08 | 339849 | 0.137911 | 0.480944 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 39986.2 | 0.459647 | 9001.9ms | 7351818 | 80 | 5.19647e+07 | 175342 | 0.501759 | 0.0619075 | 1(Win) | true |
| Glaze | 19323.9 | 0.242314 | 9322.93ms | 7351818 | 80 | 6.18364e+07 | 362826 | 0.470899 | 0.128113 | 2(Loss) | true |
| Jsonifier (two-stage) | 15972.9 | 0.292333 | 5681.1ms | 7351818 | 30 | 4.93969e+07 | 438946 | 0.0273077 | 0.154988 | 3(Loss) | true |
| simdjson (ondemand) | 11461.6 | 0.779202 | 7771.24ms | 7351818 | 30 | 6.81587e+08 | 611716 | 0.178191 | 0.215994 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 41445.4 | 0.426925 | 9031.58ms | 7351818 | 40 | 2.08642e+07 | 169168 | 0.455022 | 0.0597277 | 1(Win) | true |
| Glaze | 19505.1 | 0.206015 | 9234.49ms | 7351818 | 40 | 2.19356e+07 | 359457 | 0.626206 | 0.126922 | 2(Loss) | true |
| Jsonifier (two-stage) | 15672.6 | 0.373045 | 5767.32ms | 7351818 | 30 | 8.35512e+07 | 447358 | 0.889978 | 0.157958 | 3(Loss) | true |
| simdjson (ondemand) | 11682.8 | 0.147713 | 7812.99ms | 7351818 | 640 | 5.02941e+08 | 600135 | 0.924614 | 0.211911 | 4(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1474.39 | 0.226535 | 5529.29ms | 650573 | 160 | 1.45398e+08 | 420807 | 0.00367435 | 1.67911 | 1(Win) | true |
| Jsonifier (two-stage) | 1419.07 | 0.189932 | 5695.42ms | 650573 | 320 | 2.20664e+08 | 437213 | 0.828715 | 1.74452 | 2(Loss) | true |
| Glaze | 1295.89 | 0.128885 | 6166.88ms | 650573 | 320 | 1.21846e+08 | 478770 | 0.340847 | 1.91035 | 3(Loss) | true |
| simdjson (ondemand) | 1124.61 | 0.111592 | 6921.78ms | 650573 | 160 | 6.06428e+07 | 551689 | 0.184859 | 2.20135 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1524.06 | 0.0980037 | 5540.25ms | 650573 | 320 | 5.09357e+07 | 407093 | 0.107926 | 1.62438 | 1(Win) | true |
| Jsonifier (two-stage) | 1471.65 | 0.089195 | 5783.65ms | 650573 | 640 | 9.04995e+07 | 421592 | 0.820597 | 1.68223 | 2(Loss) | true |
| Glaze | 1430.9 | 0.2606 | 5892.34ms | 650573 | 640 | 8.17147e+08 | 433597 | 0.0817711 | 1.73014 | 3(Loss) | true |
| simdjson (ondemand) | 1251.39 | 0.268096 | 6661.17ms | 650573 | 320 | 5.65377e+08 | 495797 | 0.00530739 | 1.97834 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1790.28 | 0.0841774 | 8891.54ms | 657773 | 640 | 5.56776e+07 | 350392 | 0.00199468 | 1.38282 | 1(Win) | true |
| Glaze | 925.447 | 0.0524314 | 8520.58ms | 642692 | 640 | 7.71731e+07 | 662295 | 0.252372 | 2.67512 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1846.95 | 0.133531 | 8715.86ms | 657773 | 1280 | 2.63278e+08 | 339642 | 0.59727 | 1.34039 | 1(Win) | true |
| Glaze | 950.067 | 0.254805 | 8272.6ms | 642692 | 40 | 1.08087e+08 | 645132 | 0.269806 | 2.60583 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2159.91 | 0.322669 | 5978.73ms | 1066167 | 40 | 9.22898e+07 | 470749 | 0.523511 | 1.14618 | 1(Win) | true |
| Jsonifier | 2013.39 | 0.161786 | 6519.96ms | 1066167 | 320 | 2.1361e+08 | 505006 | 0.136323 | 1.22962 | 2(Loss) | true |
| simdjson (ondemand) | 1872.32 | 0.329657 | 7140.02ms | 1066167 | 40 | 1.28196e+08 | 543056 | 0.0404035 | 1.32224 | 3(Loss) | true |
| Glaze | 1815.94 | 0.465152 | 7411.41ms | 1066167 | 40 | 2.71329e+08 | 559916 | 0.189419 | 1.3633 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2397.01 | 0.313728 | 5894.27ms | 1066167 | 40 | 7.08401e+07 | 424186 | 0.639302 | 1.0328 | 1(Win) | true |
| Jsonifier | 2151.6 | 0.156488 | 6508.88ms | 1066167 | 320 | 1.75001e+08 | 472566 | 1.41286 | 1.15062 | 2(Loss) | true |
| simdjson (ondemand) | 2000.11 | 0.134036 | 6770.97ms | 1066167 | 640 | 2.97145e+08 | 508361 | 1.05738 | 1.23777 | 3(Loss) | true |
| Glaze | 1908.69 | 0.192541 | 7133.48ms | 1066167 | 320 | 3.36649e+08 | 532710 | 2.26266 | 1.29707 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3388.53 | 0.176144 | 9136.02ms | 1241040 | 160 | 6.05626e+07 | 349280 | 0.0674736 | 0.7306 | 1(Win) | true |
| Glaze | 1770.65 | 0.155553 | 8547.98ms | 1225970 | 320 | 3.376e+08 | 660308 | 0.66963 | 1.39818 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3332.46 | 0.185017 | 9144.26ms | 1241040 | 320 | 1.3817e+08 | 355157 | 1.63391 | 0.742887 | 1(Win) | true |
| Glaze | 1787.34 | 0.226076 | 8246.1ms | 1225970 | 30 | 6.56104e+07 | 654141 | 0.121349 | 1.38514 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3432.24 | 0.158562 | 9443.84ms | 650573 | 320 | 2.62896e+07 | 180767 | 1.80869 | 0.721217 | 1(Win) | true |
| Glaze | 3254.67 | 0.461069 | 5002.5ms | 650573 | 160 | 1.23603e+08 | 190629 | 0.424431 | 0.760554 | 2(Loss) | true |
| Jsonifier (two-stage) | 2833.27 | 0.275229 | 5628.29ms | 650573 | 320 | 1.1624e+08 | 218982 | 0.395703 | 0.873677 | 3(Loss) | true |
| simdjson (ondemand) | 2100.4 | 0.342807 | 7573.46ms | 650573 | 40 | 4.10155e+07 | 295389 | 0.215515 | 1.17855 | 4(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3391.09 | 0.105656 | 9609.19ms | 650573 | 1280 | 4.78317e+07 | 182960 | 0.138615 | 0.729985 | 1(Win) | true |
| Jsonifier | 3248.77 | 0.539336 | 9515ms | 650573 | 640 | 6.78974e+08 | 190975 | 0.615979 | 0.761963 | 2(Loss) | true |
| Jsonifier (two-stage) | 2936.02 | 0.312497 | 5688.86ms | 650573 | 30 | 1.30824e+07 | 211318 | 0.837513 | 0.843122 | 3(Loss) | true |
| simdjson (ondemand) | 2177.7 | 0.168039 | 7181.16ms | 650573 | 80 | 1.83362e+07 | 284904 | 0.429525 | 1.13678 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4548.27 | 0.236925 | 5770.9ms | 1066167 | 160 | 4.48848e+07 | 223552 | 0.768471 | 0.544275 | 1(Win) | true |
| Jsonifier (two-stage) | 4270.42 | 0.181664 | 6148.04ms | 1066167 | 1280 | 2.39473e+08 | 238098 | 0.43314 | 0.579667 | 2(Loss) | true |
| Glaze | 3977.53 | 0.207398 | 6628.95ms | 1066167 | 640 | 1.79892e+08 | 255630 | 0.2082 | 0.622376 | 3(Loss) | true |
| simdjson (ondemand) | 3347.18 | 0.121836 | 7876.08ms | 1066167 | 320 | 4.3832e+07 | 303771 | 0.167993 | 0.739587 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4431.9 | 0.167192 | 5864.23ms | 1066167 | 80 | 1.17704e+07 | 229422 | 0.375169 | 0.558574 | 1(Win) | true |
| Jsonifier (two-stage) | 4256.73 | 0.316382 | 6052.72ms | 1066167 | 30 | 1.71334e+07 | 238863 | 1.05236 | 0.581549 | 2(Loss) | true |
| Glaze | 4119.75 | 0.583716 | 6427.2ms | 1066167 | 40 | 8.3018e+07 | 246805 | 0.268885 | 0.6009 | 3(Loss) | true |
| simdjson (ondemand) | 3411.48 | 0.23161 | 7643.65ms | 1066167 | 640 | 3.0497e+08 | 298045 | 0.826489 | 0.725659 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1245.49 | 0.822855 | 9892.25ms | 8588350 | 80 | 2.34249e+11 | 6.57613e+06 | 0.604686 | 1.98778 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1110.11 | 0.655703 | 5230.69ms | 8588350 | 30 | 7.02139e+10 | 7.37809e+06 | 0.0251705 | 2.23023 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1100.69 | 0.813582 | 5443.63ms | 8588350 | 40 | 1.46608e+11 | 7.44126e+06 | 0.575595 | 2.24926 | 2(Tie) | true |
| simdjson (ondemand) DID NOT CONVERGE | 986.425 | 0.643329 | 6133.09ms | 8588350 | 30 | 8.56011e+10 | 8.3032e+06 | 4.88637 | 2.50981 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2314.4 | 0.263737 | 8982.65ms | 8588350 | 30 | 2.61341e+09 | 3.53892e+06 | 0.770369 | 1.06973 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 1955.45 | 0.636921 | 5039.47ms | 8588350 | 30 | 2.1351e+10 | 4.18854e+06 | 16.422 | 1.26611 | -(Loss) | false |
| Glaze STATISTICAL TIE | 1589.78 | 0.570634 | 5037.65ms | 8588350 | 40 | 3.45719e+10 | 5.15198e+06 | 1.21865 | 1.5573 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1566.83 | 0.814442 | 5567.34ms | 8588350 | 40 | 7.25033e+10 | 5.22744e+06 | 2.32175 | 1.58011 | 3(Tie) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7787.97 | 0.396936 | 6513.86ms | 8588566 | 320 | 5.57678e+09 | 1.05171e+06 | 0.00308287 | 0.317869 | 1(Win) | true |
| Glaze | 3033.78 | 0.403419 | 8532.07ms | 8588562 | 160 | 1.89804e+10 | 2.69983e+06 | 1.0541 | 0.815983 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8239.3 | 0.951422 | 6438.39ms | 8588566 | 30 | 2.68366e+09 | 994101 | 1.0196 | 0.30046 | 1(Win) | true |
| Glaze | 4182.49 | 0.512434 | 6069.7ms | 8588562 | 40 | 4.02816e+09 | 1.95833e+06 | 0.548697 | 0.591875 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1395.28 | 0.78748 | 5041.03ms | 10377903 | 40 | 1.24806e+11 | 7.0933e+06 | 1.55333 | 1.77441 | 1(Win) | true |
| Jsonifier (two-stage) | 1189.66 | 1.74577 | 5857.84ms | 10377903 | 30 | 6.32805e+11 | 8.31932e+06 | 0.691298 | 2.08106 | 2(Loss) | true |
| Glaze | 1138.8 | 0.450538 | 6198.83ms | 10377903 | 30 | 4.59951e+10 | 8.69087e+06 | 0.238431 | 2.17401 | 3(Loss) | true |
| simdjson (ondemand) | 1113.99 | 0.520259 | 6301.6ms | 10377903 | 40 | 8.54589e+10 | 8.88441e+06 | 0.33606 | 2.22243 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2397.67 | 0.897595 | 9801.43ms | 10377903 | 30 | 4.11833e+10 | 4.12781e+06 | 0.394821 | 1.03253 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 2104.38 | 0.815984 | 5498.24ms | 10377903 | 40 | 5.89106e+10 | 4.70311e+06 | 2.6372 | 1.17651 | -(Loss) | false |
| simdjson (ondemand) | 1803.3 | 0.997889 | 5738.27ms | 10377903 | 30 | 8.99845e+10 | 5.48834e+06 | 1.91613 | 1.37289 | 3(Loss) | true |
| Glaze | 1739.96 | 0.10803 | 5751.27ms | 10377903 | 40 | 1.51038e+09 | 5.68813e+06 | 0.73963 | 1.42288 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3481.75 | 0.684439 | 9497.69ms | 11078530 | 40 | 1.72543e+10 | 3.03448e+06 | 1.66825 | 0.711024 | 1(Win) | true |
| Glaze | 2963.58 | 0.742782 | 5271.7ms | 11078526 | 40 | 2.80487e+10 | 3.56505e+06 | 0.454295 | 0.835336 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7277.29 | 0.476451 | 9562.03ms | 11078530 | 40 | 1.91391e+09 | 1.45182e+06 | 0.0358835 | 0.340182 | 1(Win) | true |
| Glaze | 3864.59 | 0.335375 | 8472.49ms | 11078526 | 80 | 6.72524e+09 | 2.73387e+06 | 0.725576 | 0.640609 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5943.95 | 0.224283 | 8593ms | 8588350 | 80 | 7.64102e+08 | 1.37795e+06 | 1.79693 | 0.416507 | 1(Win) | true |
| simdjson (ondemand) | 5072.64 | 0.921426 | 10011.3ms | 8588350 | 40 | 8.85385e+09 | 1.61464e+06 | 0.355745 | 0.488064 | 2(Loss) | true |
| Jsonifier | 4657.25 | 0.138465 | 5557.36ms | 8588350 | 80 | 4.74383e+08 | 1.75865e+06 | 1.04779 | 0.531598 | 3(Loss) | true |
| Glaze | 3977 | 0.431084 | 6529.82ms | 8588350 | 80 | 6.30554e+09 | 2.05947e+06 | 0.706232 | 0.622524 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6771.74 | 0.185973 | 8745.63ms | 8588350 | 80 | 4.04769e+08 | 1.20951e+06 | 1.85412 | 0.365604 | 1(Win) | true |
| simdjson (ondemand) | 5787.06 | 0.433731 | 9568.21ms | 8588350 | 30 | 1.13049e+09 | 1.41531e+06 | 0.151612 | 0.42781 | 2(Loss) | true |
| Jsonifier | 4789.77 | 0.0711587 | 5584.76ms | 8588350 | 40 | 5.92252e+07 | 1.71e+06 | 0.109178 | 0.516892 | 3(Loss) | true |
| Glaze | 4095 | 0.323613 | 6362.33ms | 8588350 | 40 | 1.6758e+09 | 2.00012e+06 | 0.408837 | 0.604584 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6936.66 | 0.279514 | 8951.97ms | 10377903 | 160 | 2.54476e+09 | 1.42679e+06 | 0.374055 | 0.356903 | 1(Win) | true |
| simdjson (ondemand) | 6434.99 | 0.525753 | 5022.24ms | 10377903 | 40 | 2.61546e+09 | 1.53802e+06 | 0.692637 | 0.384734 | 2(Loss) | true |
| Jsonifier | 5139.48 | 0.211105 | 6079.76ms | 10377903 | 30 | 4.95792e+08 | 1.92571e+06 | 1.88132 | 0.481722 | 3(Loss) | true |
| Glaze | 4223.61 | 0.277879 | 7393.79ms | 10377903 | 30 | 1.27199e+09 | 2.34329e+06 | 1.64234 | 0.586106 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7845.51 | 0.246652 | 8565.55ms | 10377903 | 320 | 3.0981e+09 | 1.2615e+06 | 0.0719649 | 0.315566 | 1(Win) | true |
| simdjson (ondemand) | 7025.41 | 0.200513 | 9398.32ms | 10377903 | 320 | 2.55335e+09 | 1.40876e+06 | 0.907797 | 0.352405 | 2(Loss) | true |
| Jsonifier | 5372.65 | 0.229546 | 6052.72ms | 10377903 | 40 | 7.15225e+08 | 1.84213e+06 | 1.31023 | 0.460816 | 3(Loss) | true |
| Glaze | 4374.08 | 0.583911 | 7260.47ms | 10377903 | 80 | 1.39646e+10 | 2.26268e+06 | 1.17941 | 0.566016 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1882.27 | 0.314661 | 6072.49ms | 466906 | 1280 | 7.09238e+08 | 236563 | 0.00261829 | 1.31514 | 1(Win) | true |
| Jsonifier (two-stage) | 1805.72 | 0.161722 | 6295.56ms | 466906 | 320 | 5.08916e+07 | 246593 | 0.999638 | 1.37085 | 2(Loss) | true |
| Glaze | 1650.56 | 0.421228 | 7001.88ms | 466906 | 30 | 3.87394e+07 | 269773 | 0.443091 | 1.49974 | 3(Loss) | true |
| simdjson (ondemand) | 1540.1 | 0.076438 | 7473.88ms | 466906 | 1280 | 6.25161e+07 | 289122 | 0.755709 | 1.60732 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2479.15 | 0.241045 | 5509.65ms | 466906 | 80 | 1.49948e+07 | 179609 | 0.056605 | 0.998456 | 1(Win) | true |
| Jsonifier (two-stage) | 2407.07 | 0.296957 | 5809.98ms | 466906 | 40 | 1.20706e+07 | 184987 | 0.240649 | 1.0284 | 2(Loss) | true |
| Glaze | 1951.05 | 0.109924 | 6584.14ms | 466906 | 320 | 2.01399e+07 | 228224 | 0.395094 | 1.26882 | 3(Loss) | true |
| simdjson (ondemand) | 1890.32 | 0.170317 | 6811.19ms | 466906 | 320 | 5.1506e+07 | 235557 | 0.752748 | 1.30958 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17037.9 | 0.464454 | 2739.56ms | 475954 | 80 | 1.22483e+06 | 26641 | 0.179382 | 0.14516 | 1(Win) | true |
| Glaze | 5439.8 | 0.103271 | 8251.94ms | 475954 | 4890 | 3.631e+07 | 83441.5 | 0.540335 | 0.454903 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17254 | 0.252766 | 2694.46ms | 475954 | 640 | 2.82987e+06 | 26307.2 | 0.287181 | 0.143337 | 1(Win) | true |
| Glaze | 6193.37 | 0.844313 | 7433.1ms | 475954 | 30 | 1.14869e+07 | 73288.9 | 0.335552 | 0.399606 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2454.04 | 0.18553 | 6485.41ms | 631514 | 160 | 3.31706e+07 | 245416 | 0.435374 | 1.00869 | 1(Win) | true |
| Jsonifier (two-stage) | 2381.52 | 0.175092 | 6586.96ms | 631514 | 160 | 3.13698e+07 | 252888 | 0.445666 | 1.03936 | 2(Loss) | true |
| simdjson (ondemand) | 2028.02 | 0.153468 | 7609.14ms | 631514 | 1280 | 2.65867e+08 | 296969 | 0.539452 | 1.22064 | 3(Loss) | true |
| Glaze | 1859.87 | 0.227149 | 8440ms | 631514 | 30 | 1.6231e+07 | 323817 | 0.0574479 | 1.33099 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3005.6 | 0.0986604 | 6041.68ms | 631514 | 640 | 2.50132e+07 | 200379 | 0.0045638 | 0.823612 | 1(Win) | true |
| Jsonifier (two-stage) | 2906.33 | 0.136876 | 6137.86ms | 631514 | 320 | 2.57441e+07 | 207223 | 0.0281268 | 0.851699 | 2(Loss) | true |
| simdjson (ondemand) | 2431.04 | 0.149844 | 7061.11ms | 631514 | 1280 | 1.76388e+08 | 247737 | 0.0883891 | 1.0183 | 3(Loss) | true |
| Glaze | 2172.05 | 0.411292 | 7904.13ms | 631514 | 40 | 5.2022e+07 | 277277 | 0.279589 | 1.13974 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8592.35 | 0.0914518 | 8074.8ms | 716365 | 2560 | 1.35354e+07 | 79510.2 | 0.00429946 | 0.288034 | 1(Win) | true |
| Glaze | 4388.21 | 0.266183 | 7875.88ms | 716365 | 160 | 2.74774e+07 | 155685 | 0.0471082 | 0.564043 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8396.22 | 0.272737 | 7909.84ms | 716365 | 1280 | 6.30374e+07 | 81367.5 | 0.01949 | 0.294767 | 1(Win) | true |
| Glaze | 5167.72 | 0.140832 | 6725.33ms | 716365 | 640 | 2.21846e+07 | 132201 | 1.51268 | 0.478994 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11263.1 | 0.121949 | 3912.46ms | 466906 | 4890 | 1.13659e+07 | 39533.9 | 0.25895 | 0.219614 | 1(Win) | true |
| simdjson (ondemand) | 7823.34 | 0.121107 | 5712.17ms | 466906 | 1280 | 6.08163e+06 | 56916.4 | 0.443101 | 0.316302 | 2(Loss) | true |
| Jsonifier | 6567.38 | 0.382601 | 6633.05ms | 466906 | 40 | 2.69171e+06 | 67801.2 | 0.251011 | 0.376806 | 3(Loss) | true |
| Glaze | 3455.05 | 0.224881 | 6664.02ms | 466906 | 2560 | 2.15028e+08 | 128877 | 0.0556212 | 0.716429 | 4(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11650.6 | 0.171779 | 3886.65ms | 466906 | 1280 | 5.51708e+06 | 38219.1 | 0.295623 | 0.212345 | 1(Win) | true |
| simdjson (ondemand) | 8005.38 | 0.23524 | 5613.74ms | 466906 | 1280 | 2.19142e+07 | 55622.1 | 0.75054 | 0.309114 | 2(Loss) | true |
| Jsonifier | 6592.16 | 0.0825363 | 6661.49ms | 466906 | 1280 | 3.97836e+06 | 67546.4 | 0.157418 | 0.375416 | 3(Loss) | true |
| Glaze | 3442.1 | 0.128295 | 6711.6ms | 466906 | 320 | 8.81417e+06 | 129362 | 0.107324 | 0.71913 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12033.4 | 0.148114 | 5119.39ms | 631514 | 4890 | 2.68717e+07 | 50049.1 | 0.40865 | 0.205579 | 1(Win) | true |
| simdjson (ondemand) | 9446.74 | 0.308757 | 6647.34ms | 631514 | 160 | 6.1995e+06 | 63753.1 | 0.133237 | 0.26195 | 2(Loss) | true |
| Jsonifier | 8074.71 | 0.222347 | 7557.55ms | 631514 | 640 | 1.76018e+07 | 74585.8 | 0.181069 | 0.30648 | 3(Loss) | true |
| Glaze | 3987.77 | 0.119407 | 7706.25ms | 631514 | 1280 | 4.1627e+07 | 151027 | 0.39197 | 0.620713 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12466.2 | 0.167464 | 4906.66ms | 631514 | 1280 | 8.3782e+06 | 48311.3 | 0.434331 | 0.198476 | 1(Win) | true |
| simdjson (ondemand) | 9508.54 | 0.138931 | 6478.75ms | 631514 | 2560 | 1.98234e+07 | 63338.7 | 0.148576 | 0.260212 | 2(Loss) | true |
| Jsonifier | 8344.68 | 0.0658383 | 7499.17ms | 631514 | 2560 | 5.78021e+06 | 72172.8 | 0.539772 | 0.29658 | 3(Loss) | true |
| Glaze | 4227.3 | 0.111362 | 7694.93ms | 631514 | 320 | 8.05498e+06 | 142469 | 0.338704 | 0.585572 | 4(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1148.84 | 0.171027 | 5871.63ms | 532959 | 160 | 9.16059e+07 | 442421 | 1.02919 | 2.15485 | 1(Win) | true |
| Jsonifier (two-stage) | 1000.46 | 0.575544 | 6393.7ms | 532959 | 80 | 6.83971e+08 | 508037 | 0.25437 | 2.47447 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 861.977 | 1.4919 | 7487.22ms | 532959 | 30 | 2.32166e+09 | 589656 | 0.205144 | 2.87207 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 859.468 | 0.124532 | 7645.77ms | 532959 | 320 | 1.73556e+08 | 591377 | 0.247888 | 2.88045 | 3(Tie) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1675.16 | 0.22903 | 5589.89ms | 532959 | 160 | 7.72643e+07 | 303416 | 0.262484 | 1.47782 | 1(Win) | true |
| Jsonifier (two-stage) | 1427.35 | 0.178816 | 6264.71ms | 532959 | 320 | 1.29745e+08 | 356093 | 0.571867 | 1.73441 | 2(Loss) | true |
| simdjson (ondemand) | 1298.78 | 0.189939 | 6543.09ms | 532959 | 640 | 3.53611e+08 | 391344 | 0.46439 | 1.9061 | 3(Loss) | true |
| Glaze | 1177.29 | 0.110171 | 7333.84ms | 532959 | 160 | 3.61975e+07 | 431730 | 0.33748 | 2.10285 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12514.6 | 0.60761 | 4302.06ms | 565748 | 40 | 2.74488e+06 | 43112.9 | 0.114124 | 0.197606 | 1(Win) | true |
| Glaze | 3974.18 | 0.250785 | 7228.81ms | 565748 | 320 | 3.7094e+07 | 135761 | 0.123021 | 0.622778 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12860.8 | 0.63755 | 4405.86ms | 565748 | 160 | 1.14462e+07 | 41952.3 | 0.0283438 | 0.192331 | 1(Win) | true |
| Glaze | 4635.62 | 0.22196 | 5943.72ms | 565748 | 640 | 4.27129e+07 | 116390 | 0.974489 | 0.533945 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1354.81 | 0.259722 | 6172.56ms | 704785 | 80 | 1.3282e+08 | 496111 | 0.57244 | 1.8273 | 1(Win) | true |
| Jsonifier (two-stage) | 1232.05 | 0.0948008 | 6931.16ms | 704785 | 320 | 8.55916e+07 | 545543 | 1.00735 | 2.00937 | 2(Loss) | true |
| simdjson (ondemand) | 1163.02 | 0.169152 | 7430.27ms | 704785 | 640 | 6.11603e+08 | 577920 | 0.47562 | 2.12865 | 3(Loss) | true |
| Glaze | 984.655 | 0.111271 | 8569.95ms | 704785 | 80 | 4.61528e+07 | 682610 | 0.292964 | 2.51427 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2040.75 | 0.16745 | 5923.83ms | 704785 | 40 | 1.21665e+07 | 329358 | 0.0116906 | 1.2131 | 1(Win) | true |
| simdjson (ondemand) | 1748.74 | 0.0722233 | 6509.47ms | 704785 | 320 | 2.46585e+07 | 384354 | 0.0345761 | 1.41566 | 2(Loss) | true |
| Jsonifier (two-stage) | 1710.5 | 0.20829 | 6604.78ms | 704785 | 80 | 5.35911e+07 | 392946 | 0.759574 | 1.44731 | 3(Loss) | true |
| Glaze | 1288.49 | 0.115098 | 8426.28ms | 704785 | 40 | 1.44193e+07 | 521644 | 0.167057 | 1.92137 | 4(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5578.67 | 0.0836807 | 7311.8ms | 824646 | 1280 | 1.78129e+07 | 140973 | 0.283978 | 0.443687 | 1(Win) | true |
| Glaze | 3673.47 | 0.22535 | 5378.16ms | 824646 | 40 | 9.31015e+06 | 214088 | 0.553737 | 0.673826 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5084.17 | 0.409488 | 7267.76ms | 824646 | 80 | 3.20972e+07 | 154685 | 0.115141 | 0.486876 | 1(Win) | true |
| Glaze | 4438.91 | 0.158763 | 9134.34ms | 824646 | 160 | 1.26591e+07 | 177170 | 0.329199 | 0.557633 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4663.44 | 0.0562479 | 5556.07ms | 532959 | 2560 | 9.62117e+06 | 108990 | 0.354573 | 0.53068 | 1(Win) | true |
| simdjson (ondemand) | 4231.51 | 0.118382 | 6355.75ms | 532959 | 640 | 1.29405e+07 | 120115 | 0.0667564 | 0.584902 | 2(Loss) | true |
| Glaze | 2866.51 | 0.25244 | 8650.82ms | 532959 | 30 | 6.01065e+06 | 177313 | 0.0562341 | 0.863543 | 3(Loss) | true |
| Jsonifier | 2839.95 | 0.147696 | 9121.8ms | 532959 | 160 | 1.11795e+07 | 178971 | 0.47832 | 0.871441 | 4(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6225.28 | 0.469726 | 9417.73ms | 532959 | 40 | 5.88327e+06 | 81646.1 | 0.709182 | 0.39756 | 1(Win) | true |
| simdjson (ondemand) | 5102.19 | 0.311552 | 5699.76ms | 532959 | 30 | 2.88972e+06 | 99617.8 | 0.240641 | 0.485092 | 2(Loss) | true |
| Glaze | 3384.91 | 0.0484556 | 8345.01ms | 532959 | 2560 | 1.35526e+07 | 150157 | 0.0528881 | 0.731298 | 3(Loss) | true |
| Jsonifier | 3267.21 | 0.363798 | 8566.8ms | 532959 | 320 | 1.02495e+08 | 155567 | 0.479672 | 0.757635 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5355.69 | 0.0971002 | 6445.48ms | 704785 | 2560 | 3.80157e+07 | 125499 | 0.156482 | 0.462102 | 1(Win) | true |
| simdjson (ondemand) | 4937.64 | 0.22735 | 6959.6ms | 704785 | 640 | 6.12978e+07 | 136125 | 0.207878 | 0.501261 | 2(Loss) | true |
| Jsonifier | 3709.12 | 0.107262 | 9351.09ms | 704785 | 320 | 1.20897e+07 | 181211 | 0.303417 | 0.667367 | 3(Loss) | true |
| Glaze | 3176.49 | 0.365281 | 5284.29ms | 704785 | 160 | 9.55855e+07 | 211597 | 0.778477 | 0.779267 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6621.32 | 0.123178 | 5934.83ms | 704785 | 2560 | 4.0025e+07 | 101511 | 0.32017 | 0.373805 | 1(Win) | true |
| simdjson (ondemand) | 5984.02 | 0.0748431 | 6387.97ms | 704785 | 2560 | 1.80914e+07 | 112322 | 0.191013 | 0.413614 | 2(Loss) | true |
| Jsonifier | 4043.78 | 0.079155 | 9242.55ms | 704785 | 640 | 1.10784e+07 | 166215 | 1.12263 | 0.612152 | 3(Loss) | true |
| Glaze | 3636.14 | 0.288827 | 5006.18ms | 704785 | 40 | 1.14016e+07 | 184849 | 0.0649195 | 0.680785 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3063.09 | 0.0835876 | 86.605ms | 2632 | 320 | 150.136 | 819.456 | 0.221674 | 0.781582 | 1(Win) | true |
| Jsonifier (two-stage) | 2701.2 | 0.345268 | 94.7613ms | 2632 | 4890 | 50336.2 | 929.243 | 0.0985859 | 0.888316 | 2(Loss) | true |
| simdjson (ondemand) | 2062.28 | 0.277649 | 124.217ms | 2632 | 30 | 342.602 | 1217.13 | 0.2486 | 1.17318 | 3(Loss) | true |
| Glaze | 2016.77 | 0.0822709 | 131.681ms | 2632 | 40 | 41.9385 | 1244.6 | 0.0749344 | 1.20097 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3480.53 | 0.124581 | 82.323ms | 2632 | 80 | 64.5766 | 721.175 | 0.0832668 | 0.684665 | 1(Win) | true |
| Jsonifier (two-stage) | 3164.77 | 0.0889371 | 88.6339ms | 2632 | 320 | 159.222 | 793.128 | 0.235456 | 0.755571 | 2(Loss) | true |
| Glaze | 2399.51 | 0.108586 | 114.236ms | 2632 | 40 | 51.6096 | 1046.08 | 0.0246894 | 1.00462 | 3(Loss) | true |
| simdjson (ondemand) | 2284.47 | 0.114685 | 123.542ms | 2632 | 160 | 254.06 | 1098.76 | 0.137275 | 1.05634 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12129.2 | 0.219235 | 22.9553ms | 2632 | 160 | 32.9339 | 206.944 | 0.00302005 | 0.177216 | 1(Win) | true |
| Glaze | 3409.74 | 0.306326 | 74.9738ms | 2632 | 4890 | 24866 | 736.148 | 0.0673589 | 0.699587 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13562 | 0.215631 | 21.7207ms | 2632 | 160 | 25.4839 | 185.081 | 0.245907 | 0.15629 | 1(Win) | true |
| Glaze | 4252.68 | 0.326217 | 62.9628ms | 2632 | 30 | 111.22 | 590.233 | 0.112822 | 0.555788 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3106.5 | 0.182322 | 107.945ms | 3370 | 30 | 106.737 | 1034.57 | 0.132275 | 0.776133 | 1(Win) | true |
| Jsonifier (two-stage) | 3049.01 | 0.1462 | 109.36ms | 3370 | 40 | 94.9942 | 1054.08 | 0.295759 | 0.790223 | 2(Loss) | true |
| simdjson (ondemand) | 2632.98 | 0.23985 | 124.649ms | 3370 | 4890 | 41913.2 | 1220.62 | 0.104286 | 0.919154 | 3(Loss) | true |
| Glaze | 2233.61 | 0.062815 | 152.028ms | 3370 | 40 | 32.6763 | 1438.88 | 0.00521268 | 1.08724 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3541.01 | 0.0322696 | 100.115ms | 3370 | 640 | 54.9002 | 907.617 | 0.0501219 | 0.677919 | 1(Win) | true |
| Jsonifier (two-stage) | 3415.44 | 0.0830299 | 103.753ms | 3370 | 640 | 390.674 | 940.986 | 0.140842 | 0.702371 | 2(Loss) | true |
| simdjson (ondemand) | 2796.6 | 0.309727 | 128.168ms | 3370 | 2560 | 32433.8 | 1149.21 | 0.183956 | 0.863969 | 3(Loss) | true |
| Glaze | 2579.57 | 0.0917445 | 134.397ms | 3370 | 30 | 39.1966 | 1245.9 | 0.168269 | 0.93814 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11743 | 0.0533046 | 32.2918ms | 3643 | 1280 | 31.8349 | 295.857 | 0.0467174 | 0.191835 | 1(Win) | true |
| Glaze | 4269.34 | 0.119302 | 85.3003ms | 3682 | 40 | 38.5122 | 822.475 | 0.0516466 | 0.560993 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14288.4 | 0.301627 | 26.8627ms | 3643 | 40 | 21.5154 | 243.15 | 0.102712 | 0.15466 | 1(Win) | true |
| Glaze | 4674.74 | 0.437626 | 77.8006ms | 3682 | 4890 | 52840.8 | 751.15 | 0.019172 | 0.510685 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4671.26 | 0.0616258 | 56.7238ms | 2632 | 1280 | 140.359 | 537.344 | 0.0346151 | 0.503015 | 1(Win) | true |
| Jsonifier | 3644.25 | 0.150664 | 72.8619ms | 2632 | 80 | 86.1513 | 688.775 | 0.0362832 | 0.65255 | 2(Loss) | true |
| simdjson (ondemand) | 3528.57 | 0.0675114 | 73.7466ms | 2632 | 320 | 73.8037 | 711.356 | 0.119633 | 0.674963 | 3(Loss) | true |
| Glaze | 2879.62 | 0.128803 | 90.7604ms | 2632 | 30 | 37.8161 | 871.667 | 0.0649673 | 0.833713 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5210.59 | 0.11619 | 53.3128ms | 2632 | 80 | 25.0627 | 481.725 | 0.0571191 | 0.448319 | 1(Win) | true |
| simdjson (ondemand) | 4084.4 | 0.249159 | 68.7403ms | 2632 | 80 | 187.567 | 614.55 | 0.0569198 | 0.57946 | 2(Loss) | true |
| Jsonifier | 3811.26 | 0.0749502 | 70.2847ms | 2632 | 640 | 155.941 | 658.594 | 0.220627 | 0.622998 | 3(Loss) | true |
| Glaze | 3232.54 | 0.118571 | 82.263ms | 2632 | 30 | 25.431 | 776.5 | 0.0429461 | 0.739856 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4922.21 | 0.0558686 | 68.4478ms | 3370 | 320 | 42.5819 | 652.934 | 0.0148347 | 0.48156 | 1(Win) | true |
| simdjson (ondemand) | 4232.55 | 0.13215 | 78.6787ms | 3370 | 40 | 40.2763 | 759.325 | 0.154504 | 0.56431 | 2(Loss) | true |
| Jsonifier | 3750.51 | 0.066664 | 88.2234ms | 3370 | 160 | 52.2135 | 856.919 | 0.117289 | 0.639266 | 3(Loss) | true |
| Glaze | 2912.09 | 0.112073 | 110.458ms | 3370 | 30 | 45.8954 | 1103.63 | 0.151245 | 0.83087 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5268.98 | 0.0818676 | 65.2053ms | 3370 | 160 | 39.898 | 609.962 | 0.0286821 | 0.447428 | 1(Win) | true |
| simdjson (ondemand) | 4964.29 | 0.106739 | 69.2967ms | 3370 | 320 | 152.805 | 647.4 | 0.0656903 | 0.477227 | 2(Loss) | true |
| Jsonifier | 3822.48 | 0.0688924 | 87.5686ms | 3370 | 640 | 214.73 | 840.784 | 0.191048 | 0.626934 | 3(Loss) | true |
| Glaze | 3340.15 | 0.0368373 | 100.903ms | 3370 | 320 | 40.2025 | 962.197 | 0.029546 | 0.720328 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 906.956 | 0.0611543 | 522.377ms | 4953 | 30 | 304.326 | 5208.13 | 0.134586 | 2.71547 | 1(Win) | true |
| Jsonifier (two-stage) | 895.585 | 0.0438413 | 540.011ms | 4953 | 80 | 427.74 | 5274.26 | 0.144598 | 2.74966 | 2(Loss) | true |
| simdjson (ondemand) | 737.413 | 0.0935539 | 661.534ms | 4953 | 30 | 1077.36 | 6405.57 | 0.150683 | 3.34347 | 3(Loss) | true |
| Glaze | 711.677 | 0.202419 | 665.607ms | 4953 | 1280 | 231039 | 6637.21 | 0.450225 | 3.46457 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1090.58 | 0.0593462 | 523.939ms | 4953 | 40 | 264.281 | 4331.23 | 0.0201981 | 2.25538 | 1(Win) | true |
| Jsonifier | 1085.24 | 0.0692129 | 521.546ms | 4953 | 30 | 272.257 | 4352.53 | 0.261065 | 2.26751 | 2(Loss) | true |
| Glaze | 820.834 | 0.0804243 | 664.52ms | 4953 | 40 | 856.763 | 5754.57 | 0.162599 | 3.00233 | 3(Loss) | true |
| simdjson (ondemand) | 789.913 | 0.209083 | 690.011ms | 4953 | 2560 | 400178 | 5979.83 | 0.0592707 | 3.1199 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1749.34 | 0.0551636 | 257.739ms | 4630 | 30 | 58.1621 | 2524.1 | 0.263425 | 1.39976 | 1(Win) | true |
| Glaze | 998.843 | 0.0455653 | 449.627ms | 4630 | 40 | 162.292 | 4420.62 | 0.0212971 | 2.4638 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1772.6 | 0.0455117 | 254.748ms | 4630 | 40 | 51.4096 | 2490.97 | 0.00836423 | 1.38086 | 1(Win) | true |
| Glaze | 1028.98 | 0.045111 | 436.53ms | 4630 | 40 | 149.892 | 4291.18 | 0.0250577 | 2.3915 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1989.07 | 0.409405 | 583.29ms | 11902 | 320 | 174661 | 5706.51 | 0.653719 | 1.23895 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1978.99 | 0.0603371 | 563.633ms | 11902 | 30 | 359.289 | 5735.57 | 0.301875 | 1.24494 | 1(Tie) | true |
| simdjson (ondemand) | 1674.76 | 0.102287 | 694.874ms | 11902 | 30 | 1441.77 | 6777.47 | 0.182307 | 1.47257 | 3(Loss) | true |
| Glaze | 1453.22 | 0.0582949 | 788.515ms | 11902 | 30 | 621.954 | 7810.67 | 0.149146 | 1.69765 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2336.33 | 0.0550108 | 573.534ms | 11902 | 40 | 285.712 | 4858.32 | 0.188175 | 1.05385 | 1(Win) | true |
| Jsonifier | 2271.98 | 0.0672039 | 589.343ms | 11902 | 160 | 1803.6 | 4995.93 | 0.168354 | 1.08375 | 2(Loss) | true |
| simdjson (ondemand) | 1879.74 | 0.540672 | 706.991ms | 11902 | 160 | 170542 | 6038.39 | 0.447581 | 1.31138 | 3(Loss) | true |
| Glaze | 1647.49 | 0.0547228 | 776.09ms | 11902 | 30 | 426.437 | 6889.67 | 0.183513 | 1.49703 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4758.44 | 0.060749 | 297.701ms | 14795 | 40 | 129.789 | 2965.18 | 0.0812866 | 0.515382 | 1(Win) | true |
| Glaze | 3038.85 | 0.113652 | 480.452ms | 14795 | 4890 | 136168 | 4643.08 | 0.120443 | 0.809975 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4905.01 | 0.330309 | 285.113ms | 14795 | 1280 | 115559 | 2876.57 | 0.19402 | 0.49998 | 1(Win) | true |
| Glaze | 3402.18 | 0.0621053 | 422.069ms | 14795 | 40 | 265.358 | 4147.23 | 0.0239173 | 0.722881 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24221.6 | 0.115423 | 22.23ms | 4953 | 2560 | 129.705 | 195.014 | 0.114444 | 0.08741 | 1(Win) | true |
| Glaze | 13281.5 | 0.16469 | 37.9721ms | 4953 | 80 | 27.4456 | 355.65 | 0.112344 | 0.173188 | 2(Loss) | true |
| Jsonifier (two-stage) | 11405.4 | 0.0922035 | 44.2704ms | 4953 | 640 | 93.3233 | 414.15 | 0.00830082 | 0.202198 | 3(Loss) | true |
| simdjson (ondemand) | 7913.03 | 0.209903 | 64.5214ms | 4953 | 30 | 47.0989 | 596.933 | 0.0111694 | 0.297988 | 4(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25275 | 0.0908189 | 21.5087ms | 4953 | 1280 | 36.8736 | 186.886 | 0.0753031 | 0.0836578 | 1(Win) | true |
| Glaze | 13507.8 | 0.0742963 | 38.014ms | 4953 | 320 | 21.5999 | 349.691 | 0.131194 | 0.169223 | 2(Loss) | true |
| Jsonifier (two-stage) | 11770.6 | 0.246063 | 42.9798ms | 4953 | 30 | 29.2517 | 401.3 | 0.0997755 | 0.193351 | 3(Loss) | true |
| simdjson (ondemand) | 8016.04 | 0.179713 | 62.2471ms | 4953 | 80 | 89.715 | 589.263 | 0.108303 | 0.295051 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 35501.2 | 0.131552 | 34.9305ms | 11902 | 40 | 7.07628 | 319.725 | 0.0704225 | 0.0639934 | 1(Win) | true |
| Glaze | 16319.2 | 0.0605473 | 72.221ms | 11902 | 160 | 28.3759 | 695.538 | 0.0557434 | 0.145767 | 2(Loss) | true |
| Jsonifier (two-stage) | 16222.1 | 0.178051 | 76.4445ms | 11902 | 30 | 46.5621 | 699.7 | 0.00476372 | 0.146499 | 3(Loss) | true |
| simdjson (ondemand) | 11863.3 | 0.0788094 | 98.7894ms | 11902 | 80 | 45.4859 | 956.788 | 0.0379016 | 0.202849 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 35198.5 | 0.203828 | 36.3353ms | 11902 | 40 | 17.2814 | 322.475 | 0.110996 | 0.0643841 | 1(Win) | true |
| Glaze | 17149.5 | 0.0525967 | 69.1948ms | 11902 | 160 | 19.3898 | 661.862 | 0.0566262 | 0.138654 | 2(Loss) | true |
| Jsonifier (two-stage) | 16431.7 | 0.141905 | 71.6165ms | 11902 | 40 | 38.4353 | 690.775 | 0.112319 | 0.144012 | 3(Loss) | true |
| simdjson (ondemand) | 11972.4 | 0.106915 | 99.0607ms | 11902 | 30 | 30.823 | 948.067 | 0.00703235 | 0.200888 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1766.53 | 0.178604 | 180.435ms | 3223 | 160 | 1545.19 | 1739.96 | 0.428201 | 1.37875 | 1(Win) | true |
| Jsonifier (two-stage) | 1507.78 | 0.116309 | 208.367ms | 3223 | 40 | 224.869 | 2038.55 | 0.155913 | 1.62006 | 2(Loss) | true |
| Glaze | 1292.77 | 0.121525 | 243.464ms | 3223 | 30 | 250.455 | 2377.6 | 0.208459 | 1.89225 | 3(Loss) | true |
| simdjson (ondemand) | 1232.2 | 0.20846 | 257.988ms | 3223 | 40 | 1081.59 | 2494.47 | 0.0610978 | 1.9859 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2268.59 | 0.229924 | 159.531ms | 3223 | 4890 | 47455.7 | 1354.89 | 0.0849862 | 1.06965 | 1(Win) | true |
| Jsonifier (two-stage) | 1876.64 | 0.191776 | 188.492ms | 3223 | 30 | 295.982 | 1637.87 | 0.156463 | 1.29716 | 2(Loss) | true |
| Glaze | 1562.89 | 0.09033 | 219.158ms | 3223 | 80 | 252.475 | 1966.67 | 0.0114419 | 1.56264 | 3(Loss) | true |
| simdjson (ondemand) | 1500.81 | 0.129723 | 226.896ms | 3223 | 40 | 282.333 | 2048.03 | 0.0995903 | 1.6269 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9040.27 | 0.321155 | 35.6433ms | 3223 | 40 | 47.6923 | 340 | 0.2457 | 0.252249 | 1(Win) | true |
| Glaze | 2718.94 | 0.345934 | 114.584ms | 3223 | 40 | 611.743 | 1130.47 | 0.0788132 | 0.887977 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10310.5 | 0.248825 | 37.709ms | 3223 | 160 | 88.0376 | 298.113 | 0.138562 | 0.21893 | 1(Win) | true |
| Glaze | 3042.88 | 0.292434 | 103.303ms | 3223 | 4890 | 42669.5 | 1010.13 | 0.0257102 | 0.791742 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2414.96 | 0.0940795 | 234.738ms | 5839 | 30 | 141.178 | 2305.83 | 0.00578277 | 1.01168 | 1(Win) | true |
| Jsonifier | 2388.61 | 0.11515 | 233.394ms | 5839 | 40 | 288.256 | 2331.28 | 0.120609 | 1.02393 | 2(Loss) | true |
| simdjson (ondemand) | 2142.39 | 0.0511577 | 263.521ms | 5839 | 160 | 282.894 | 2599.21 | 0.381111 | 1.14343 | 3(Loss) | true |
| Glaze | 1750.87 | 0.295196 | 326.533ms | 5839 | 1280 | 112823 | 3180.41 | 0.363519 | 1.40208 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2907.85 | 0.0861344 | 241.222ms | 5839 | 80 | 217.658 | 1914.99 | 0.00587506 | 0.838962 | 1(Win) | true |
| Jsonifier | 2875.76 | 0.204877 | 222.143ms | 5839 | 4890 | 76960.4 | 1936.36 | 0.0148046 | 0.848802 | 2(Loss) | true |
| simdjson (ondemand) | 2612.88 | 0.120416 | 239.538ms | 5839 | 40 | 263.43 | 2131.18 | 0.0332478 | 0.934976 | 3(Loss) | true |
| Glaze | 1983.6 | 0.588693 | 307.618ms | 5839 | 320 | 87397.5 | 2807.28 | 0.0730823 | 1.23617 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9931.47 | 0.162525 | 69.7285ms | 6938 | 40 | 46.8968 | 666.225 | 0.166084 | 0.239716 | 1(Win) | true |
| Glaze | 4124.22 | 0.123911 | 169.431ms | 6960 | 160 | 636.319 | 1609.41 | 0.225504 | 0.59054 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11336.6 | 0.172599 | 62.0169ms | 6938 | 40 | 40.5923 | 583.65 | 0.0771605 | 0.208154 | 1(Win) | true |
| Glaze | 4726.83 | 0.0828141 | 151.22ms | 6960 | 320 | 432.751 | 1404.23 | 0.0198101 | 0.514086 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7081.83 | 0.131411 | 46.4063ms | 3223 | 80 | 26.0247 | 434.025 | 0.086326 | 0.326815 | 1(Win) | true |
| Jsonifier | 5969.49 | 0.113571 | 52.8825ms | 3223 | 80 | 27.357 | 514.9 | 0.126398 | 0.390017 | 2(Loss) | true |
| simdjson (ondemand) | 5695.85 | 0.0722852 | 57.4936ms | 3223 | 160 | 24.3458 | 539.638 | 0.292717 | 0.412355 | 3(Loss) | true |
| Glaze | 4528.46 | 0.134364 | 70.8012ms | 3223 | 40 | 33.2692 | 678.75 | 0.012279 | 0.525132 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7133.55 | 0.163069 | 45.6433ms | 3223 | 640 | 315.96 | 430.878 | 0.192549 | 0.32192 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 6129.81 | 0.168539 | 56.2998ms | 3223 | 30 | 21.4264 | 501.433 | 0.199031 | 0.381829 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 6103.82 | 0.135984 | 52.6606ms | 3223 | 320 | 150.052 | 503.569 | 0.222659 | 0.378669 | 2(Tie) | true |
| Glaze | 4498.47 | 0.0865049 | 71.3037ms | 3223 | 80 | 27.9487 | 683.275 | 0.14614 | 0.528568 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10337.4 | 0.109118 | 56.5438ms | 5839 | 80 | 27.6399 | 538.675 | 0.0789596 | 0.227029 | 1(Win) | true |
| Jsonifier | 10103.2 | 0.042594 | 58.5532ms | 5839 | 640 | 35.2725 | 551.163 | 0.0679918 | 0.233116 | 2(Loss) | true |
| simdjson (ondemand) | 8299.68 | 0.193107 | 69.3975ms | 5839 | 1280 | 2148.63 | 670.93 | 0.059188 | 0.28602 | 3(Loss) | true |
| Glaze | 6314.75 | 0.0892264 | 91.2031ms | 5839 | 40 | 24.7635 | 881.825 | 0.246041 | 0.380789 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10604.7 | 0.196123 | 55.3902ms | 5839 | 30 | 31.8172 | 525.1 | 0.0063484 | 0.22159 | 1(Win) | true |
| Jsonifier | 10510.7 | 0.0747755 | 56.8738ms | 5839 | 320 | 50.2207 | 529.794 | 0.0777999 | 0.223215 | 2(Loss) | true |
| simdjson (ondemand) | 8930.5 | 0.0935812 | 67.0219ms | 5839 | 80 | 27.2391 | 623.538 | 0.0943093 | 0.265367 | 3(Loss) | true |
| Glaze | 6487.43 | 0.0398961 | 92.8773ms | 5839 | 320 | 37.5269 | 858.353 | 0.0601075 | 0.369364 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2139.23 | 0.0889644 | 218.844ms | 4857 | 80 | 296.854 | 2165.26 | 0.0213554 | 1.14287 | 1(Win) | true |
| Jsonifier (two-stage) | 1914.27 | 0.0824739 | 245.744ms | 4857 | 80 | 318.607 | 2419.72 | 0.614045 | 1.27885 | 2(Loss) | true |
| Glaze | 1603.85 | 0.0802306 | 293.603ms | 4857 | 80 | 429.516 | 2888.05 | 0.00952109 | 1.52878 | 3(Loss) | true |
| simdjson (ondemand) | 1437.99 | 0.0996511 | 328.523ms | 4857 | 30 | 309.109 | 3221.17 | 0.0186233 | 1.70692 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2981.84 | 0.0658114 | 183.564ms | 4857 | 80 | 83.6101 | 1553.4 | 0.0531375 | 0.81633 | 1(Win) | true |
| Jsonifier (two-stage) | 2505.05 | 0.138475 | 211.018ms | 4857 | 30 | 196.685 | 1849.07 | 0.127829 | 0.972836 | 2(Loss) | true |
| Glaze | 2106.6 | 0.127009 | 237.712ms | 4857 | 40 | 311.959 | 2198.8 | 0.301067 | 1.16027 | 3(Loss) | true |
| simdjson (ondemand) | 1777.53 | 0.101108 | 284.691ms | 4857 | 30 | 208.257 | 2605.87 | 0.716281 | 1.37822 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9840.13 | 0.20692 | 50.1496ms | 4857 | 80 | 75.8981 | 470.725 | 0.106106 | 0.236324 | 1(Win) | true |
| Glaze | 3677.28 | 0.162293 | 131.846ms | 4857 | 40 | 167.163 | 1259.62 | 0.285643 | 0.659203 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13725.4 | 0.175935 | 36.8474ms | 4857 | 80 | 28.2019 | 337.475 | 0.0148137 | 0.165923 | 1(Win) | true |
| Glaze | 4071.37 | 0.103246 | 118.129ms | 4857 | 40 | 55.1897 | 1137.7 | 0.179043 | 0.59352 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2547.03 | 0.0724794 | 259.948ms | 6701 | 40 | 132.281 | 2509.03 | 0.00166064 | 0.961364 | 1(Win) | true |
| Jsonifier (two-stage) | 2372.15 | 0.0941753 | 273.937ms | 6701 | 30 | 193.103 | 2694 | 0.124813 | 1.03286 | 2(Loss) | true |
| simdjson (ondemand) | 1937.87 | 0.190236 | 335.182ms | 6701 | 2560 | 100752 | 3297.73 | 0.0413348 | 1.26661 | 3(Loss) | true |
| Glaze | 1773.12 | 0.0477431 | 375.385ms | 6701 | 160 | 473.747 | 3604.14 | 0.256165 | 1.38536 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3067.53 | 0.0452455 | 228.879ms | 6701 | 160 | 142.158 | 2083.29 | 0.256446 | 0.79622 | 1(Win) | true |
| Jsonifier (two-stage) | 2936.08 | 0.0468587 | 243.993ms | 6701 | 160 | 166.435 | 2176.57 | 0.0439145 | 0.832259 | 2(Loss) | true |
| simdjson (ondemand) | 2356.12 | 0.0928349 | 298.892ms | 6701 | 40 | 253.61 | 2712.32 | 0.616723 | 1.04003 | 3(Loss) | true |
| Glaze | 2295.2 | 0.211446 | 305.667ms | 6701 | 1280 | 44365.5 | 2784.32 | 0.251252 | 1.06652 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11729 | 0.0497084 | 62.9433ms | 7376 | 640 | 56.8801 | 599.736 | 0.109804 | 0.201242 | 1(Win) | true |
| Glaze | 3303.13 | 0.0979257 | 221.508ms | 7376 | 80 | 347.916 | 2129.59 | 0.0781278 | 0.739786 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15068.6 | 0.0629024 | 49.9918ms | 7376 | 1280 | 110.367 | 466.817 | 0.233168 | 0.154668 | 1(Win) | true |
| Glaze | 3574.89 | 0.12083 | 202.939ms | 7376 | 40 | 226.113 | 1967.7 | 0.0101631 | 0.683297 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5747.96 | 0.198038 | 84.9941ms | 4857 | 80 | 203.749 | 805.85 | 0.0807253 | 0.415599 | 1(Win) | true |
| simdjson (ondemand) | 4958.65 | 0.128405 | 98.1331ms | 4857 | 40 | 57.5481 | 934.125 | 0.100706 | 0.484425 | 2(Loss) | true |
| Jsonifier | 3315.44 | 0.160284 | 142.074ms | 4857 | 30 | 150.438 | 1397.1 | 0.0501289 | 0.73194 | 3(Loss) | true |
| Glaze | 2846.76 | 0.115884 | 167.036ms | 4857 | 320 | 1137.72 | 1627.11 | 0.054131 | 0.855251 | 4(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5973.97 | 0.0959245 | 85.3482ms | 4857 | 160 | 88.5093 | 775.362 | 0.0387066 | 0.399507 | 1(Win) | true |
| simdjson (ondemand) | 5522.42 | 0.0976633 | 90.8874ms | 4857 | 160 | 107.365 | 838.763 | 0.341596 | 0.433516 | 2(Loss) | true |
| Jsonifier | 3381.02 | 0.088537 | 144.257ms | 4857 | 30 | 44.1379 | 1370 | 0.0534993 | 0.718372 | 3(Loss) | true |
| Glaze | 3068.36 | 0.155194 | 158.791ms | 4857 | 30 | 164.662 | 1509.6 | 0.264271 | 0.792588 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6795.77 | 0.117955 | 98.6596ms | 6701 | 40 | 49.2147 | 940.375 | 0.140703 | 0.352791 | 1(Win) | true |
| simdjson (ondemand) | 6161.42 | 0.0622308 | 106.896ms | 6701 | 320 | 133.315 | 1037.19 | 0.0418624 | 0.390893 | 2(Loss) | true |
| Jsonifier | 3759.6 | 0.0931192 | 171.706ms | 6701 | 40 | 100.215 | 1699.8 | 0.140994 | 0.648153 | 3(Loss) | true |
| Glaze | 2991.6 | 0.0549481 | 216.161ms | 6701 | 80 | 110.222 | 2136.18 | 0.141408 | 0.817022 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7111.7 | 0.115609 | 97.8216ms | 6701 | 40 | 43.1692 | 898.6 | 0.0852452 | 0.336588 | 1(Win) | true |
| simdjson (ondemand) | 6662.48 | 0.140952 | 103.563ms | 6701 | 80 | 146.23 | 959.188 | 0.154839 | 0.360927 | 2(Loss) | true |
| Jsonifier | 3935.29 | 0.0672629 | 169.899ms | 6701 | 80 | 95.4479 | 1623.91 | 0.171359 | 0.618551 | 3(Loss) | true |
| Glaze | 3234.31 | 0.117852 | 199.651ms | 6701 | 30 | 162.671 | 1975.87 | 0.119635 | 0.754917 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2277.61 | 0.125607 | 72.5516ms | 1691 | 40 | 31.6385 | 708.05 | 0.0964161 | 1.04358 | 1(Win) | true |
| Jsonifier (two-stage) | 2021.19 | 0.0905778 | 83.0061ms | 1691 | 640 | 334.268 | 797.877 | 0.23932 | 1.18 | 2(Loss) | true |
| Glaze | 1797.84 | 0.135751 | 95.4747ms | 1691 | 30 | 44.4828 | 897 | 0.181757 | 1.33456 | 3(Loss) | true |
| simdjson (ondemand) | 1501.13 | 0.193829 | 109.01ms | 1691 | 30 | 130.079 | 1074.3 | 0.0589184 | 1.60516 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3268.64 | 0.134638 | 57.6684ms | 1691 | 80 | 35.3006 | 493.375 | 0.333316 | 0.717386 | 1(Win) | true |
| Jsonifier (two-stage) | 2918.43 | 0.0911527 | 62.574ms | 1691 | 320 | 81.1851 | 552.578 | 0.306143 | 0.80265 | 2(Loss) | true |
| Glaze | 2124.02 | 0.298299 | 84.2491ms | 1691 | 4890 | 25083.2 | 759.252 | 0.00208114 | 1.12268 | 3(Loss) | true |
| simdjson (ondemand) | 1994.84 | 0.087931 | 90.6622ms | 1691 | 320 | 161.699 | 808.419 | 0.120461 | 1.19823 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13055.8 | 0.417591 | 17.2785ms | 1996 | 80 | 29.6557 | 145.8 | 0.613497 | 0.154321 | 1(Win) | true |
| Glaze | 4549.01 | 0.246549 | 44.939ms | 1996 | 160 | 170.299 | 418.45 | 0.110649 | 0.508135 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14638.7 | 0.525629 | 15.2068ms | 1996 | 1280 | 597.977 | 130.034 | 0.210724 | 0.133952 | 1(Win) | true |
| Glaze | 4904.95 | 0.197839 | 41.5084ms | 1996 | 1280 | 754.543 | 388.084 | 0.0120771 | 0.469086 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2464.53 | 0.237601 | 86.9213ms | 2158 | 4890 | 19250.4 | 835.06 | 0.105826 | 0.968199 | 1(Win) | true |
| Jsonifier | 2337.54 | 0.28618 | 90.4858ms | 2158 | 4890 | 31043.6 | 880.424 | 0.18316 | 1.02548 | 2(Loss) | true |
| Glaze | 1965.57 | 0.124079 | 107.996ms | 2158 | 80 | 135.024 | 1047.04 | 1.06654 | 1.2278 | 3(Loss) | true |
| simdjson (ondemand) | 1893.53 | 0.253925 | 111.722ms | 2158 | 4890 | 37246.1 | 1086.88 | 0.0252532 | 1.27322 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 3381.08 | 0.396721 | 69.4555ms | 2158 | 2560 | 14928 | 608.69 | 0.0148265 | 0.698985 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 3356.35 | 0.148519 | 69.8256ms | 2158 | 40 | 33.1737 | 613.175 | 0.0394279 | 0.703881 | 1(Tie) | true |
| simdjson (ondemand) | 2485.74 | 0.200854 | 94.5652ms | 2158 | 30 | 82.9609 | 827.933 | 0.83839 | 0.963006 | 3(Loss) | true |
| Glaze | 2396.84 | 0.06015 | 94.1912ms | 2158 | 320 | 85.3586 | 858.644 | 0.0466068 | 0.999632 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12680.8 | 0.152295 | 24.0194ms | 2866 | 320 | 34.4811 | 215.541 | 0.103045 | 0.170775 | 1(Win) | true |
| Glaze | 4073.39 | 0.119884 | 68.963ms | 2866 | 1280 | 828.276 | 670.996 | 0.077367 | 0.582572 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16089.7 | 0.171872 | 19.5269ms | 2866 | 80 | 6.81962 | 169.875 | 0.354453 | 0.128114 | 1(Win) | true |
| Glaze | 4798.51 | 0.146417 | 58.8887ms | 2866 | 320 | 222.573 | 569.6 | 0.241982 | 0.491182 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6826.81 | 0.491743 | 25.8402ms | 1691 | 80 | 107.949 | 236.225 | 0.467836 | 0.318081 | 1(Win) | true |
| simdjson (ondemand) | 5469.78 | 0.107566 | 33.2664ms | 1691 | 320 | 32.1846 | 294.831 | 0.114603 | 0.410245 | 2(Loss) | true |
| Jsonifier | 5325.4 | 0.182842 | 33.2471ms | 1691 | 80 | 24.5259 | 302.825 | 0.131915 | 0.423352 | 3(Loss) | true |
| Glaze | 3773.26 | 0.143059 | 45.3848ms | 1691 | 1280 | 478.517 | 427.393 | 0.0543194 | 0.613959 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7431.31 | 0.158395 | 24.8438ms | 1691 | 320 | 37.8087 | 217.009 | 0.0273531 | 0.288858 | 1(Win) | true |
| simdjson (ondemand) | 6022.18 | 0.297878 | 30.331ms | 1691 | 80 | 50.9036 | 267.788 | 0.426589 | 0.369899 | 2(Loss) | true |
| Jsonifier | 5663.68 | 0.0773222 | 31.7354ms | 1691 | 1280 | 62.0452 | 284.738 | 0.0713886 | 0.39606 | 3(Loss) | true |
| Glaze | 4012.97 | 0.129494 | 43.6348ms | 1691 | 80 | 21.6644 | 401.863 | 0.0652782 | 0.573854 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7754.44 | 0.434554 | 29.7551ms | 2158 | 30 | 39.9034 | 265.4 | 0.365562 | 0.288276 | 1(Win) | true |
| simdjson (ondemand) | 6470.39 | 0.0951944 | 35.3333ms | 2158 | 320 | 29.337 | 318.069 | 0.0510635 | 0.347825 | 2(Loss) | true |
| Jsonifier | 5827.84 | 0.160627 | 37.6427ms | 2158 | 80 | 25.7403 | 353.137 | 0.173747 | 0.391983 | 3(Loss) | true |
| Glaze | 4661.05 | 0.102079 | 46.2913ms | 2158 | 80 | 16.2517 | 441.538 | 0.138528 | 0.500533 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8048.81 | 0.159926 | 28.9587ms | 2158 | 160 | 26.7547 | 255.694 | 0.124816 | 0.274299 | 1(Win) | true |
| simdjson (ondemand) | 6792.18 | 0.233369 | 33.6162ms | 2158 | 40 | 20 | 303 | 0.0550358 | 0.330688 | 2(Loss) | true |
| Jsonifier | 6302.58 | 0.1316 | 36.1849ms | 2158 | 160 | 29.5458 | 326.538 | 0.0957928 | 0.359827 | 3(Loss) | true |
| Glaze | 5004.08 | 0.0552563 | 44.2175ms | 2158 | 640 | 33.052 | 411.27 | 0.0749004 | 0.46306 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2351.64 | 0.203439 | 184.389ms | 4390 | 30 | 393.528 | 1780.3 | 0.110346 | 1.03741 | 1(Win) | true |
| Jsonifier (two-stage) | 1927.75 | 0.117688 | 221.242ms | 4390 | 40 | 261.307 | 2171.78 | 0.58705 | 1.2683 | 2(Loss) | true |
| Glaze | 1505.93 | 0.091893 | 285.553ms | 4390 | 160 | 1044.24 | 2780.09 | 0.0251727 | 1.62793 | 3(Loss) | true |
| simdjson (ondemand) | 1336 | 0.100553 | 325.966ms | 4390 | 30 | 297.872 | 3133.7 | 0.0734496 | 1.83774 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2627.83 | 0.0417517 | 178.908ms | 4390 | 320 | 141.591 | 1593.19 | 0.513588 | 0.926721 | 1(Win) | true |
| Jsonifier (two-stage) | 2154.28 | 0.0752472 | 211.044ms | 4390 | 80 | 171.078 | 1943.4 | 0.0655637 | 1.13335 | 2(Loss) | true |
| Glaze | 1640.58 | 0.324263 | 271.724ms | 4390 | 640 | 43823.8 | 2551.93 | 0.0102853 | 1.48802 | 3(Loss) | true |
| simdjson (ondemand) | 1381.28 | 0.215947 | 320.749ms | 4390 | 2560 | 109673 | 3030.98 | 0.359074 | 1.77559 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10864 | 0.0568647 | 41.5463ms | 4390 | 640 | 30.7339 | 385.369 | 0.0632111 | 0.211916 | 1(Win) | true |
| Glaze | 2822.01 | 0.252976 | 151.951ms | 4390 | 80 | 1126.83 | 1483.56 | 0.395033 | 0.861341 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11308.1 | 0.0983569 | 39.9242ms | 4390 | 30 | 3.97816 | 370.233 | 0.00900414 | 0.202551 | 1(Win) | true |
| Glaze | 2966.57 | 0.444463 | 142.745ms | 4390 | 1280 | 50361.7 | 1411.27 | 0.200521 | 0.818162 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3673.41 | 0.108644 | 246.284ms | 9378 | 40 | 279.866 | 2434.68 | 0.000342278 | 0.666283 | 1(Win) | true |
| Jsonifier (two-stage) | 3281.62 | 0.0811098 | 275.517ms | 9378 | 80 | 390.914 | 2725.35 | 0.173072 | 0.74658 | 2(Loss) | true |
| simdjson (ondemand) | 2626.29 | 0.0850453 | 342.934ms | 9378 | 30 | 251.628 | 3405.4 | 0.00195764 | 0.935502 | 3(Loss) | true |
| Glaze | 2047.91 | 0.0821366 | 444.34ms | 9378 | 30 | 386.006 | 4367.17 | 0.236815 | 1.20184 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4014.93 | 0.0747686 | 243.01ms | 9378 | 80 | 221.918 | 2227.57 | 0.126981 | 0.6093 | 1(Win) | true |
| Jsonifier (two-stage) | 3552.27 | 0.118303 | 275.311ms | 9378 | 30 | 266.148 | 2517.7 | 0.11399 | 0.689682 | 2(Loss) | true |
| simdjson (ondemand) | 2727.99 | 0.212972 | 348.326ms | 9378 | 2560 | 124801 | 3278.44 | 0.0903732 | 0.899907 | 3(Loss) | true |
| Glaze | 2196.77 | 0.111866 | 427.134ms | 9378 | 30 | 622.254 | 4071.23 | 0.0302847 | 1.11905 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15221.5 | 0.32746 | 75.0728ms | 11521 | 40 | 223.481 | 721.825 | 0.0795958 | 0.15633 | 1(Win) | true |
| Glaze | 4488.22 | 0.0666002 | 246.436ms | 11521 | 160 | 425.308 | 2448.03 | 0.108133 | 0.54534 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17862.9 | 0.037322 | 65.0586ms | 11521 | 640 | 33.7276 | 615.089 | 0.125393 | 0.132134 | 1(Win) | true |
| Glaze | 5490.9 | 0.105538 | 208.147ms | 11521 | 30 | 133.793 | 2001 | 0.135115 | 0.444872 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3319.75 | 0.333193 | 131.047ms | 4390 | 2560 | 45201.2 | 1261.13 | 0.016073 | 0.729235 | 1(Win) | true |
| simdjson (ondemand) | 2758.4 | 0.0752875 | 157.319ms | 4390 | 40 | 52.2301 | 1517.78 | 0.0543264 | 0.881253 | 2(Loss) | true |
| Jsonifier | 2709.9 | 0.0939442 | 160.019ms | 4390 | 160 | 337.04 | 1544.94 | 0.098807 | 0.896895 | 3(Loss) | true |
| Glaze | 2211.87 | 0.0852414 | 191.701ms | 4390 | 30 | 78.0966 | 1892.8 | 0.0510968 | 1.10237 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3476.4 | 0.0702446 | 126.868ms | 4390 | 40 | 28.6256 | 1204.3 | 0.0442662 | 0.695154 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 2707.47 | 0.109405 | 161.625ms | 4390 | 40 | 114.481 | 1546.33 | 0.474673 | 0.897397 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2706.77 | 0.396765 | 160.638ms | 4390 | 1280 | 48206.2 | 1546.72 | 0.861379 | 0.89846 | 2(Tie) | true |
| Glaze | 2300.58 | 0.0798335 | 186.71ms | 4390 | 320 | 675.419 | 1819.81 | 0.0505115 | 1.05986 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5885.73 | 0.0774011 | 157.34ms | 9378 | 30 | 41.4989 | 1519.53 | 0.162067 | 0.413176 | 1(Win) | true |
| simdjson (ondemand) | 5044.66 | 0.0719689 | 182.685ms | 9378 | 80 | 130.237 | 1772.88 | 0.338692 | 0.483327 | 2(Loss) | true |
| Jsonifier | 4082.84 | 0.0900202 | 219.268ms | 9378 | 40 | 155.538 | 2190.53 | 0.246289 | 0.59884 | 3(Loss) | true |
| Glaze | 3299.27 | 0.126371 | 275.457ms | 9378 | 30 | 352.047 | 2710.77 | 0.10932 | 0.74363 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5965.42 | 0.103564 | 158.171ms | 9378 | 30 | 72.323 | 1499.23 | 0.042226 | 0.407084 | 1(Win) | true |
| simdjson (ondemand) | 5041.57 | 0.0469773 | 183.576ms | 9378 | 160 | 111.118 | 1773.96 | 0.102068 | 0.483486 | 2(Loss) | true |
| Jsonifier | 4178.11 | 0.0663943 | 233.744ms | 9378 | 80 | 161.589 | 2140.57 | 0.311632 | 0.585215 | 3(Loss) | true |
| Glaze | 3435.95 | 0.0652273 | 268.583ms | 9378 | 30 | 86.4782 | 2602.93 | 0.195032 | 0.712703 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2824.66 | 0.104459 | 161.443ms | 4669 | 30 | 81.3437 | 1576.37 | 0.465146 | 0.861084 | 1(Win) | true |
| Jsonifier (two-stage) | 2465.87 | 0.131747 | 185.258ms | 4669 | 30 | 169.789 | 1805.73 | 0.0554098 | 0.988063 | 2(Loss) | true |
| simdjson (ondemand) | 1599.51 | 0.0656162 | 282.394ms | 4669 | 30 | 100.097 | 2783.8 | 0.0610303 | 1.53301 | 3(Loss) | true |
| Glaze | 1585.61 | 0.098502 | 286.329ms | 4669 | 30 | 229.545 | 2808.2 | 0.093861 | 1.54674 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2993.69 | 0.0789669 | 155.716ms | 4669 | 80 | 110.361 | 1487.36 | 0.0411972 | 0.812029 | 1(Win) | true |
| Jsonifier (two-stage) | 2674.16 | 0.0957793 | 170.276ms | 4669 | 80 | 203.473 | 1665.09 | 0.142086 | 0.910457 | 2(Loss) | true |
| simdjson (ondemand) | 1737.21 | 0.0903283 | 265.195ms | 4669 | 30 | 160.809 | 2563.13 | 0.0247154 | 1.40977 | 3(Loss) | true |
| Glaze | 1717.93 | 0.0553235 | 264.415ms | 4669 | 40 | 82.2462 | 2591.9 | 0.117168 | 1.42596 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14630.2 | 0.199253 | 33.2114ms | 4669 | 80 | 29.4203 | 304.35 | 0.114867 | 0.15415 | 1(Win) | true |
| Glaze | 3704.11 | 0.243378 | 124.076ms | 4669 | 30 | 256.783 | 1202.1 | 0.171626 | 0.653188 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16988.6 | 0.317031 | 29.7083ms | 4669 | 30 | 20.7138 | 262.1 | 0.253711 | 0.130827 | 1(Win) | true |
| Glaze | 4084.77 | 0.0811664 | 113.598ms | 4669 | 160 | 125.252 | 1090.08 | 0.0952676 | 0.591126 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3803.83 | 0.109649 | 204.252ms | 7932 | 30 | 142.644 | 1988.67 | 0.0335345 | 0.641583 | 1(Win) | true |
| Jsonifier | 3747.24 | 0.088332 | 203.673ms | 7932 | 30 | 95.3897 | 2018.7 | 0.0181668 | 0.652063 | 2(Loss) | true |
| simdjson (ondemand) | 2638.06 | 0.291932 | 302.765ms | 7932 | 1280 | 89695 | 2867.46 | 0.192805 | 0.929914 | 3(Loss) | true |
| Glaze | 1996.11 | 0.0470367 | 389.418ms | 7932 | 160 | 508.382 | 3789.64 | 0.191843 | 1.23148 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4124.47 | 0.146651 | 198.39ms | 7932 | 30 | 217.03 | 1834.07 | 0.160192 | 0.591532 | 1(Win) | true |
| Jsonifier | 3947.37 | 0.0961572 | 203.229ms | 7932 | 40 | 135.823 | 1916.35 | 0.530304 | 0.618438 | 2(Loss) | true |
| simdjson (ondemand) | 2658.82 | 0.194717 | 294.179ms | 7932 | 2560 | 78566.4 | 2845.07 | 0.113744 | 0.921667 | 3(Loss) | true |
| Glaze | 2082.63 | 0.219285 | 370.484ms | 7932 | 2560 | 162406 | 3632.21 | 0.116822 | 1.17971 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16149.3 | 0.533698 | 58.0899ms | 9249 | 80 | 679.775 | 546.188 | 0.665807 | 0.145779 | 1(Win) | true |
| Glaze | 3759.5 | 0.128346 | 242.552ms | 9249 | 30 | 272.028 | 2346.2 | 0.11353 | 0.65104 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18708.6 | 0.248392 | 49.577ms | 9249 | 160 | 219.433 | 471.469 | 0.13407 | 0.124713 | 1(Win) | true |
| Glaze | 4145.25 | 0.0869108 | 222.22ms | 9249 | 30 | 102.602 | 2127.87 | 0.114486 | 0.589858 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6924.49 | 0.308199 | 66.5732ms | 4669 | 160 | 628.426 | 643.038 | 0.278752 | 0.342087 | 1(Win) | true |
| simdjson (ondemand) | 5774.11 | 0.104089 | 79.9882ms | 4669 | 40 | 25.7718 | 771.15 | 0.301322 | 0.414013 | 2(Loss) | true |
| Jsonifier | 4878.76 | 0.0670095 | 94.4993ms | 4669 | 320 | 119.688 | 912.672 | 0.0414477 | 0.492254 | 3(Loss) | true |
| Glaze | 4185.41 | 0.0644747 | 112.397ms | 4669 | 80 | 37.6391 | 1063.86 | 0.0717242 | 0.576403 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7069.98 | 0.363976 | 66.1398ms | 4669 | 4890 | 25695.9 | 629.804 | 0.188563 | 0.333296 | 1(Win) | true |
| simdjson (ondemand) | 6244.77 | 0.377798 | 74.6087ms | 4669 | 4890 | 35484.8 | 713.029 | 0.399558 | 0.380243 | 2(Loss) | true |
| Jsonifier | 4992.52 | 0.0815072 | 92.8973ms | 4669 | 40 | 21.1378 | 891.875 | 0.204207 | 0.480842 | 3(Loss) | true |
| Glaze | 4297.84 | 0.395916 | 106.551ms | 4669 | 2560 | 43071.9 | 1036.03 | 0.486378 | 0.560759 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9637.44 | 0.112505 | 82.2276ms | 7932 | 80 | 62.3847 | 784.913 | 0.0589585 | 0.247997 | 1(Win) | true |
| simdjson (ondemand) | 8139.46 | 0.130053 | 97.3582ms | 7932 | 30 | 43.8264 | 929.367 | 0.0430215 | 0.295436 | 2(Loss) | true |
| Jsonifier | 6914.36 | 0.0763508 | 113.242ms | 7932 | 320 | 223.275 | 1094.03 | 0.423517 | 0.349323 | 3(Loss) | true |
| Glaze | 5461.52 | 0.0848781 | 146.248ms | 7932 | 80 | 110.566 | 1385.06 | 0.0912343 | 0.444265 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9915.51 | 0.163313 | 80.8402ms | 7932 | 40 | 62.0923 | 762.9 | 0.0305757 | 0.240337 | 1(Win) | true |
| simdjson (ondemand) | 8819.06 | 0.119809 | 90.6194ms | 7932 | 40 | 42.2436 | 857.75 | 0.338885 | 0.271804 | 2(Loss) | true |
| Jsonifier | 7048.15 | 0.101077 | 110.959ms | 7932 | 30 | 35.3057 | 1073.27 | 0.121272 | 0.342205 | 3(Loss) | true |
| Glaze | 5797.31 | 0.0597293 | 136.486ms | 7932 | 80 | 48.5935 | 1304.84 | 0.0124521 | 0.418079 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1026.79 | 0.206743 | 431.627ms | 4604 | 2560 | 200084 | 4276.17 | 0.17734 | 2.3957 | 1(Win) | true |
| Jsonifier (two-stage) | 893.591 | 0.070779 | 491.819ms | 4604 | 80 | 967.591 | 4913.56 | 0.228717 | 2.75431 | 2(Loss) | true |
| Glaze | 620.392 | 0.136588 | 727.318ms | 4604 | 40 | 3737.87 | 7077.32 | 0.0243796 | 3.97524 | 3(Loss) | true |
| simdjson (ondemand) | 590.059 | 0.0864027 | 735.481ms | 4604 | 40 | 1653.46 | 7441.15 | 0.17973 | 4.18035 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1256.29 | 0.0990633 | 432.029ms | 4604 | 80 | 958.975 | 3494.99 | 0.213065 | 1.95577 | 1(Win) | true |
| Jsonifier (two-stage) | 1058.31 | 0.167518 | 520.408ms | 4604 | 2560 | 123652 | 4148.78 | 0.141771 | 2.32341 | 2(Loss) | true |
| Glaze | 732.113 | 0.233559 | 702.568ms | 4604 | 1280 | 251141 | 5997.32 | 0.283087 | 3.36663 | 3(Loss) | true |
| simdjson (ondemand) | 685.102 | 0.182387 | 740.754ms | 4604 | 40 | 5465.21 | 6408.85 | 0.576733 | 3.5973 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2568.23 | 0.149157 | 178.406ms | 4918 | 40 | 296.794 | 1826.22 | 0.0278275 | 0.949588 | 1(Win) | true |
| Glaze | 861.41 | 0.0677517 | 528.07ms | 4604 | 40 | 477.035 | 5097.12 | 0.128833 | 2.8592 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2997.63 | 0.0670985 | 164.092ms | 4918 | 40 | 44.0865 | 1564.62 | 0.0473797 | 0.812276 | 1(Win) | true |
| Glaze | 882.9 | 0.0423512 | 503.123ms | 4604 | 80 | 354.869 | 4973.06 | 0.113232 | 2.78902 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3100.61 | 0.0864034 | 576.602ms | 18245 | 30 | 705.306 | 5611.73 | 0.508657 | 0.793704 | 1(Win) | true |
| Jsonifier | 2811.02 | 0.118806 | 640.001ms | 18245 | 4890 | 264451 | 6189.85 | 0.398888 | 0.876859 | 2(Loss) | true |
| simdjson (ondemand) | 2167.95 | 0.407758 | 794.178ms | 18245 | 160 | 171362 | 8025.93 | 0.181851 | 1.13817 | 3(Loss) | true |
| Glaze | 1782.96 | 0.345074 | 987.954ms | 18245 | 160 | 181447 | 9758.95 | 0.518106 | 1.38478 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3542.47 | 0.161274 | 566.213ms | 18245 | 30 | 1882.46 | 4911.77 | 0.140959 | 0.694473 | 1(Win) | true |
| Jsonifier | 3207.13 | 0.319593 | 681.57ms | 18245 | 320 | 96205.3 | 5425.35 | 0.0196953 | 0.76821 | 2(Loss) | true |
| simdjson (ondemand) | 2413.08 | 0.191126 | 812.412ms | 18245 | 1280 | 243105 | 7210.6 | 0.126455 | 1.02203 | 3(Loss) | true |
| Glaze | 1890.44 | 0.186734 | 994.891ms | 18245 | 2560 | 756221 | 9204.11 | 0.133111 | 1.30586 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8947.19 | 0.0872928 | 271.852ms | 24893 | 40 | 214.584 | 2653.32 | 0.0994616 | 0.273907 | 1(Win) | true |
| Glaze | 3605.65 | 0.112409 | 656.933ms | 24579 | 30 | 1602.07 | 6501 | 0.15512 | 0.683801 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9309.43 | 0.320163 | 264.963ms | 24893 | 640 | 42661 | 2550.08 | 0.362943 | 0.26322 | 1(Win) | true |
| Glaze | 4138.81 | 0.0359991 | 594.086ms | 24579 | 160 | 665.092 | 5663.55 | 0.156679 | 0.595327 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9818.75 | 0.0570669 | 47.4481ms | 4604 | 1280 | 83.3558 | 447.177 | 0.0328558 | 0.236663 | 1(Win) | true |
| Glaze | 6893.28 | 0.0603649 | 66.5451ms | 4604 | 320 | 47.3084 | 636.956 | 0.0686389 | 0.343741 | 2(Loss) | true |
| Jsonifier (two-stage) | 6101.82 | 0.207617 | 74.9413ms | 4604 | 40 | 89.2763 | 719.575 | 0.0312587 | 0.390204 | 3(Loss) | true |
| simdjson (ondemand) | 4691.44 | 0.131854 | 99.0889ms | 4604 | 40 | 60.9128 | 935.9 | 0.378964 | 0.512055 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10261.7 | 0.118646 | 46.1787ms | 4604 | 80 | 20.6171 | 427.875 | 0.00584249 | 0.223474 | 1(Win) | true |
| Glaze | 7130.1 | 0.100129 | 68.0449ms | 4604 | 80 | 30.4152 | 615.8 | 0.052749 | 0.332255 | 2(Loss) | true |
| Jsonifier (two-stage) | 6358.33 | 0.387982 | 71.6471ms | 4604 | 4890 | 35100.7 | 690.546 | 0.193242 | 0.372507 | 3(Loss) | true |
| simdjson (ondemand) | 4748.39 | 0.269386 | 97.4172ms | 4604 | 4890 | 30341.5 | 924.674 | 0.0266055 | 0.506737 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22022.1 | 0.0628793 | 82.2534ms | 18245 | 160 | 39.4918 | 790.106 | 0.00711879 | 0.108504 | 1(Win) | true |
| Jsonifier (two-stage) | 14089.9 | 0.0396393 | 128.725ms | 18245 | 320 | 76.6783 | 1234.91 | 0.0924505 | 0.171538 | 2(Loss) | true |
| Glaze | 13488.6 | 0.0939186 | 134.31ms | 18245 | 30 | 44.0333 | 1289.97 | 0.023251 | 0.179697 | 3(Loss) | true |
| simdjson (ondemand) | 10924.7 | 0.10156 | 168.398ms | 18245 | 30 | 78.4931 | 1592.7 | 0.106623 | 0.222868 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22662.6 | 0.0569274 | 80.4152ms | 18245 | 160 | 30.5654 | 767.775 | 0.0439389 | 0.105307 | 1(Win) | true |
| Jsonifier (two-stage) | 14240.7 | 0.0804531 | 126.76ms | 18245 | 160 | 154.607 | 1221.83 | 0.337996 | 0.169652 | 2(Loss) | true |
| Glaze | 13665.4 | 0.0708132 | 131.84ms | 18245 | 80 | 65.0373 | 1273.28 | 0.125818 | 0.177255 | 3(Loss) | true |
| simdjson (ondemand) | 10888.3 | 0.083767 | 167.021ms | 18245 | 30 | 53.7575 | 1598.03 | 0.0814162 | 0.223539 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1140.81 | 0.319132 | 119.006ms | 1219 | 2560 | 27074.4 | 1019.03 | 0.555096 | 2.11049 | 1(Win) | true |
| Jsonifier (two-stage) | 1124.67 | 0.310583 | 108.965ms | 1219 | 4890 | 50399.2 | 1033.66 | 0.227761 | 2.13832 | 2(Loss) | true |
| Glaze | 864.486 | 0.161015 | 139.365ms | 1219 | 80 | 375.069 | 1344.76 | 0.000929524 | 2.80598 | 3(Loss) | true |
| simdjson (ondemand) | 828.16 | 0.117743 | 145.665ms | 1219 | 80 | 218.544 | 1403.75 | 0.137321 | 2.93136 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1456.25 | 0.026757 | 92.5117ms | 1219 | 640 | 29.2006 | 798.303 | 0.0497396 | 1.64269 | 1(Win) | true |
| Jsonifier (two-stage) | 1403.68 | 0.133955 | 95.4557ms | 1219 | 30 | 36.9241 | 828.2 | 0.197605 | 1.70621 | 2(Loss) | true |
| Glaze | 1084.15 | 0.28923 | 122.302ms | 1219 | 30 | 288.562 | 1072.3 | 0.0590282 | 2.22598 | 3(Loss) | true |
| simdjson (ondemand) | 1074.49 | 0.246576 | 122.998ms | 1219 | 30 | 213.513 | 1081.93 | 0.1203 | 2.24591 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1918.47 | 0.0666277 | 66.0922ms | 1251 | 160 | 27.4686 | 621.875 | 0.0261238 | 1.23778 | 1(Win) | true |
| Glaze | 800.277 | 0.057155 | 146.207ms | 1181 | 40 | 25.8814 | 1407.38 | 0.0242828 | 3.03584 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1852.08 | 0.173297 | 69.0993ms | 1251 | 30 | 37.3851 | 644.167 | 0.0258665 | 1.28423 | 1(Win) | true |
| Glaze | 832.285 | 0.0602634 | 139.859ms | 1181 | 40 | 26.6026 | 1353.25 | 0.0431247 | 2.91804 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1866.13 | 0.234558 | 113.197ms | 2157 | 4890 | 32691 | 1102.32 | 0.151783 | 1.29223 | 1(Win) | true |
| Jsonifier | 1754.4 | 0.231339 | 123.692ms | 2157 | 40 | 294.307 | 1172.53 | 0.0490154 | 1.37713 | 2(Loss) | true |
| simdjson (ondemand) | 1424.81 | 0.343653 | 146.777ms | 2157 | 2560 | 63018.7 | 1443.76 | 0.0970362 | 1.70318 | 3(Loss) | true |
| Glaze | 1355.35 | 0.152958 | 159.841ms | 2157 | 40 | 215.577 | 1517.75 | 0.187426 | 1.79328 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2299.85 | 0.110822 | 101.333ms | 2157 | 80 | 78.6036 | 894.438 | 0.301374 | 1.04233 | 1(Win) | true |
| Jsonifier | 1973.37 | 0.245116 | 116.369ms | 2157 | 4890 | 31925.6 | 1042.42 | 0.152378 | 1.22113 | 2(Loss) | true |
| simdjson (ondemand) | 1863.5 | 0.13597 | 129.049ms | 2157 | 40 | 90.1122 | 1103.88 | 0.195142 | 1.29455 | 3(Loss) | true |
| Glaze | 1659.77 | 0.127402 | 137.659ms | 2157 | 40 | 99.7276 | 1239.38 | 0.00739565 | 1.45938 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3390.75 | 0.0745948 | 76.1356ms | 2566 | 160 | 46.3723 | 721.706 | 0.0354935 | 0.703641 | 1(Win) | true |
| Glaze | 1520.87 | 0.087629 | 161.714ms | 2507 | 30 | 56.9299 | 1572.03 | 0.0233189 | 1.60053 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3363.29 | 0.127455 | 75.7449ms | 2566 | 40 | 34.4 | 727.6 | 0.160602 | 0.708223 | 1(Win) | true |
| Glaze | 1574.07 | 0.0431373 | 158.723ms | 2507 | 80 | 34.3443 | 1518.9 | 0.108513 | 1.54357 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3608.13 | 0.0838389 | 35.4761ms | 1219 | 320 | 23.3498 | 322.197 | 0.259637 | 0.626487 | 1(Win) | true |
| Jsonifier | 3441.98 | 0.209022 | 38.2745ms | 1219 | 40 | 19.9359 | 337.75 | 0.163108 | 0.662121 | 2(Loss) | true |
| Glaze | 3186.98 | 0.154138 | 40.2488ms | 1219 | 80 | 25.2905 | 364.775 | 0.150551 | 0.721657 | 3(Loss) | true |
| simdjson (ondemand) | 2526.14 | 0.137695 | 49.1309ms | 1219 | 40 | 16.0615 | 460.2 | 0.0940734 | 0.922436 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3809.07 | 0.188548 | 33.4338ms | 1219 | 80 | 26.4911 | 305.2 | 0.0900237 | 0.594452 | 1(Win) | true |
| Glaze | 3732.04 | 0.136344 | 34.4902ms | 1219 | 80 | 14.4304 | 311.5 | 0.160772 | 0.604635 | 2(Loss) | true |
| Jsonifier | 3619.71 | 0.204194 | 36.174ms | 1219 | 30 | 12.9023 | 321.167 | 0.218431 | 0.627017 | 3(Loss) | true |
| simdjson (ondemand) | 2663.91 | 0.133191 | 46.6798ms | 1219 | 80 | 27.0278 | 436.4 | 0.0573197 | 0.862726 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 5457.41 | 0.571112 | 39.5954ms | 2157 | 2560 | 11863.4 | 376.932 | 0.0355334 | 0.419901 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5394.9 | 0.198581 | 41.1408ms | 2157 | 40 | 22.9333 | 381.3 | 0.192695 | 0.426657 | 1(Tie) | true |
| Glaze | 4465.84 | 0.0993472 | 48.6427ms | 2157 | 160 | 33.5063 | 460.625 | 0.0733237 | 0.520619 | 3(Loss) | true |
| simdjson (ondemand) | 4064.36 | 0.193772 | 52.87ms | 2157 | 80 | 76.9462 | 506.125 | 0.0247036 | 0.576889 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5785.26 | 0.091893 | 38.8302ms | 2157 | 320 | 34.1641 | 355.572 | 0.104695 | 0.394892 | 1(Win) | true |
| Jsonifier | 5397.95 | 0.0736014 | 40.2814ms | 2157 | 320 | 25.1747 | 381.084 | 0.175996 | 0.426424 | 2(Loss) | true |
| Glaze | 5293.56 | 0.170597 | 41.7161ms | 2157 | 40 | 17.5795 | 388.6 | 0.00857854 | 0.433901 | 3(Loss) | true |
| simdjson (ondemand) | 4587.59 | 0.106719 | 48.0354ms | 2157 | 80 | 18.319 | 448.4 | 0.111383 | 0.50561 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3583.75 | 0.140154 | 95.0403ms | 3450 | 160 | 264.905 | 918.081 | 0.279015 | 0.670505 | 1(Win) | true |
| Jsonifier (two-stage) | 3051.64 | 0.100454 | 111.051ms | 3450 | 320 | 375.367 | 1078.17 | 0.353405 | 0.790295 | 2(Loss) | true |
| simdjson (ondemand) | 2088.24 | 0.20136 | 162.412ms | 3450 | 40 | 402.61 | 1575.58 | 0.100064 | 1.16433 | 3(Loss) | true |
| Glaze | 1925.11 | 0.0447587 | 180.445ms | 3450 | 160 | 93.6275 | 1709.09 | 0.302977 | 1.26522 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4066.84 | 0.15318 | 93.7376ms | 3450 | 160 | 245.723 | 809.025 | 0.212124 | 0.588553 | 1(Win) | true |
| Jsonifier (two-stage) | 3419.23 | 0.161841 | 107.327ms | 3450 | 160 | 388.041 | 962.256 | 0.431358 | 0.702178 | 2(Loss) | true |
| simdjson (ondemand) | 2466.63 | 0.2505 | 146.485ms | 3450 | 80 | 893.174 | 1333.88 | 0.121677 | 0.982703 | 3(Loss) | true |
| Glaze | 2253.24 | 0.0762603 | 161.125ms | 3450 | 80 | 99.2 | 1460.2 | 0.13678 | 1.07795 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13256.3 | 0.170697 | 27.2205ms | 3450 | 320 | 57.4376 | 248.197 | 0.155107 | 0.166335 | 1(Win) | true |
| Glaze | 5321.61 | 0.171476 | 66.5122ms | 3450 | 30 | 33.7195 | 618.267 | 0.0539433 | 0.445585 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18585.6 | 0.162742 | 20.4426ms | 3450 | 320 | 26.5603 | 177.028 | 0.265845 | 0.114111 | 1(Win) | true |
| Glaze | 6072.91 | 0.0338179 | 56.627ms | 3450 | 1280 | 42.9683 | 541.779 | 0.105588 | 0.38769 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3878.97 | 0.0900369 | 113.064ms | 4321 | 80 | 73.1924 | 1062.35 | 0.0235272 | 0.622136 | 1(Win) | true |
| Jsonifier (two-stage) | 3531.81 | 0.30128 | 119.886ms | 4321 | 40 | 494.281 | 1166.78 | 0.143764 | 0.683522 | 2(Loss) | true |
| simdjson (ondemand) | 2470.27 | 0.194451 | 172.678ms | 4321 | 30 | 315.661 | 1668.17 | 0.32476 | 0.985999 | 3(Loss) | true |
| Glaze | 2053.48 | 0.0972179 | 223.426ms | 4321 | 40 | 152.244 | 2006.75 | 0.343486 | 1.18956 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4255.28 | 0.0547166 | 110.516ms | 4321 | 320 | 89.8464 | 968.403 | 0.267584 | 0.565524 | 1(Win) | true |
| Jsonifier (two-stage) | 4028.15 | 0.578214 | 113.929ms | 4321 | 2560 | 89572.4 | 1023.01 | 0.156187 | 0.598475 | 2(Loss) | true |
| simdjson (ondemand) | 2982.76 | 0.217315 | 149.938ms | 4321 | 80 | 721.111 | 1381.55 | 0.0705231 | 0.81357 | 3(Loss) | true |
| Glaze | 2250.5 | 0.0425463 | 193.672ms | 4321 | 320 | 194.215 | 1831.07 | 0.0371912 | 1.08348 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17037.2 | 0.118879 | 28.7024ms | 4654 | 160 | 15.3458 | 260.512 | 0.429984 | 0.130079 | 1(Win) | true |
| Glaze | 4519.3 | 0.867687 | 151.987ms | 4654 | 30 | 2178.51 | 982.1 | 0.470588 | 0.532209 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19104.3 | 0.275001 | 26.1489ms | 4654 | 40 | 16.3276 | 232.325 | 0.0107619 | 0.115186 | 1(Win) | true |
| Glaze | 5057.05 | 0.160049 | 91.1867ms | 4654 | 30 | 59.1954 | 877.667 | 0.0417949 | 0.475025 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8582.7 | 0.0854392 | 41.0138ms | 3450 | 320 | 34.3285 | 383.35 | 0.0570953 | 0.267254 | 1(Win) | true |
| simdjson (ondemand) | 7428.71 | 0.0851518 | 47.1543ms | 3450 | 160 | 22.7572 | 442.9 | 0.197172 | 0.312504 | 2(Loss) | true |
| Jsonifier | 4358.14 | 0.0541119 | 79.2195ms | 3450 | 160 | 26.7019 | 754.95 | 0.0894899 | 0.548259 | 3(Loss) | true |
| Glaze | 3566.97 | 0.115727 | 94.8857ms | 3450 | 40 | 45.5795 | 922.4 | 0.00361389 | 0.673333 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8951.03 | 0.260071 | 41.3368ms | 3450 | 80 | 73.1082 | 367.575 | 0.197628 | 0.255833 | 1(Win) | true |
| simdjson (ondemand) | 8378.08 | 0.131224 | 42.9633ms | 3450 | 80 | 21.2454 | 392.712 | 0.162069 | 0.273935 | 2(Loss) | true |
| Jsonifier | 4494.62 | 0.127502 | 77.3746ms | 3450 | 40 | 34.8455 | 732.025 | 0.0307461 | 0.529971 | 3(Loss) | true |
| Glaze | 3677.54 | 0.200042 | 93.2801ms | 3450 | 30 | 96.092 | 894.667 | 0.00372592 | 0.652367 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9633.16 | 0.128712 | 46.9144ms | 4321 | 80 | 24.2525 | 427.775 | 0.256485 | 0.240676 | 1(Win) | true |
| simdjson (ondemand) | 8727.91 | 0.0982802 | 49.722ms | 4321 | 160 | 34.4509 | 472.144 | 0.0886126 | 0.266739 | 2(Loss) | true |
| Jsonifier | 4914.33 | 0.0976626 | 87.9674ms | 4321 | 30 | 20.1195 | 838.533 | 0.0516508 | 0.488367 | 3(Loss) | true |
| Glaze | 4008.85 | 0.04865 | 107.426ms | 4321 | 160 | 40.0141 | 1027.93 | 0.0298017 | 0.601724 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9319.45 | 0.296299 | 48.4639ms | 4321 | 40 | 68.6609 | 442.175 | 0.035795 | 0.247153 | 1(Win) | true |
| simdjson (ondemand) | 9196.86 | 0.1214 | 48.589ms | 4321 | 640 | 189.369 | 448.069 | 0.0704909 | 0.252809 | 2(Loss) | true |
| Jsonifier | 4884.23 | 0.0578272 | 86.6603ms | 4321 | 160 | 38.0855 | 843.7 | 0.0963948 | 0.490452 | 3(Loss) | true |
| Glaze | 4124.83 | 0.295914 | 103.962ms | 4321 | 2560 | 22373.2 | 999.029 | 0.173986 | 0.584006 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2540.56 | 0.286116 | 109.004ms | 2889 | 4890 | 47079.2 | 1084.47 | 0.153097 | 0.947066 | 1(Win) | true |
| Jsonifier (two-stage) | 2238.17 | 0.357443 | 136.037ms | 2889 | 2560 | 49563.8 | 1230.99 | 0.611618 | 1.08037 | 2(Loss) | true |
| Glaze | 2142.89 | 0.0989701 | 133.774ms | 2889 | 40 | 64.7686 | 1285.72 | 0.0136091 | 1.13078 | 3(Loss) | true |
| simdjson (ondemand) | 2015.34 | 0.0486301 | 142.03ms | 2889 | 320 | 141.436 | 1367.1 | 0.44059 | 1.20473 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2986.37 | 0.0700421 | 103.435ms | 2889 | 160 | 66.811 | 922.581 | 0.0372457 | 0.805592 | 1(Win) | true |
| Jsonifier (two-stage) | 2521.82 | 0.784929 | 114.882ms | 2889 | 640 | 47066.1 | 1092.53 | 0.0137315 | 0.95005 | 2(Loss) | true |
| Glaze | 2332.41 | 0.0839499 | 131.784ms | 2889 | 80 | 78.6709 | 1181.25 | 0.0423101 | 1.0383 | 3(Loss) | true |
| simdjson (ondemand) | 2113.38 | 0.158857 | 141.528ms | 2889 | 40 | 171.558 | 1303.67 | 0.0031962 | 1.14719 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11124.7 | 0.22205 | 29.3119ms | 2963 | 160 | 50.8993 | 254.006 | 0.0516453 | 0.200179 | 1(Win) | true |
| Glaze | 5264.04 | 0.225678 | 56.927ms | 2963 | 30 | 44.0276 | 536.8 | 0.118122 | 0.447486 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12627.9 | 0.20244 | 24.8986ms | 2963 | 160 | 32.833 | 223.769 | 0.0307331 | 0.172178 | 1(Win) | true |
| Glaze | 5550.52 | 0.0961348 | 54.1076ms | 2963 | 160 | 38.3245 | 509.094 | 0.0872407 | 0.421994 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3007.81 | 0.133569 | 124.386ms | 3808 | 80 | 208.063 | 1207.39 | 0.0279607 | 0.804021 | 1(Win) | true |
| Jsonifier (two-stage) | 2977.94 | 0.130324 | 125.259ms | 3808 | 30 | 75.7759 | 1219.5 | 0.0464455 | 0.812946 | 2(Loss) | true |
| simdjson (ondemand) | 2564.09 | 0.160037 | 145.927ms | 3808 | 40 | 205.507 | 1416.33 | 0.439084 | 0.947985 | 3(Loss) | true |
| Glaze | 2253.27 | 0.102802 | 169.451ms | 3808 | 30 | 82.3552 | 1611.7 | 0.0206864 | 1.07968 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3389.3 | 0.107146 | 116.437ms | 3808 | 80 | 105.443 | 1071.49 | 0.272559 | 0.712428 | 1(Win) | true |
| Jsonifier (two-stage) | 3343.62 | 0.0591532 | 117.73ms | 3808 | 80 | 33.0222 | 1086.12 | 0.229647 | 0.720326 | 2(Loss) | true |
| simdjson (ondemand) | 2631.06 | 0.112806 | 146.98ms | 3808 | 40 | 96.9737 | 1380.28 | 0.105544 | 0.920378 | 3(Loss) | true |
| Glaze | 2382.94 | 0.205226 | 163.476ms | 3808 | 4890 | 47834.5 | 1523.99 | 0.221356 | 1.02041 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10826.1 | 0.146937 | 40.7772ms | 4300 | 160 | 49.5646 | 378.788 | 0.305961 | 0.211981 | 1(Win) | true |
| Glaze | 3897.08 | 0.103096 | 110.879ms | 4300 | 40 | 47.0763 | 1052.28 | 0.374759 | 0.618971 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12250.3 | 0.243961 | 36.3581ms | 4300 | 80 | 53.3544 | 334.75 | 0.0746269 | 0.185983 | 1(Win) | true |
| Glaze | 4503.16 | 0.112973 | 94.5202ms | 4300 | 40 | 42.3359 | 910.65 | 0.0384489 | 0.533581 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8400.97 | 0.0724429 | 35.7842ms | 2889 | 640 | 36.125 | 327.958 | 0.0672222 | 0.269642 | 1(Win) | true |
| simdjson (ondemand) | 6673.22 | 0.0812424 | 44.0937ms | 2889 | 160 | 18.0015 | 412.869 | 0.0317999 | 0.346141 | 2(Loss) | true |
| Jsonifier | 4300.41 | 0.0412228 | 67.9823ms | 2889 | 320 | 22.3204 | 640.675 | 0.05173 | 0.551413 | 3(Loss) | true |
| Glaze | 3503.28 | 0.0447777 | 83.3298ms | 2889 | 320 | 39.6843 | 786.453 | 0.0282042 | 0.683912 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8512.3 | 0.125885 | 35.2646ms | 2889 | 160 | 26.5625 | 323.669 | 0.0212454 | 0.265754 | 1(Win) | true |
| simdjson (ondemand) | 6925.14 | 0.175335 | 45.2021ms | 2889 | 40 | 19.4641 | 397.85 | 0.0628773 | 0.33207 | 2(Loss) | true |
| Jsonifier | 4378.27 | 0.0602927 | 65.7401ms | 2889 | 320 | 46.0649 | 629.281 | 0.0357423 | 0.541653 | 3(Loss) | true |
| Glaze | 3415.96 | 0.0469356 | 92.6288ms | 2889 | 320 | 45.8589 | 806.556 | 0.0961799 | 0.700845 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9577.3 | 0.130695 | 41.0881ms | 3808 | 80 | 19.6479 | 379.188 | 0.0164799 | 0.239286 | 1(Win) | true |
| simdjson (ondemand) | 8190.79 | 0.166424 | 47.849ms | 3808 | 40 | 21.7788 | 443.375 | 0.06574 | 0.284519 | 2(Loss) | true |
| Jsonifier | 4954.2 | 0.0357315 | 78.765ms | 3808 | 640 | 43.9066 | 733.033 | 0.081572 | 0.481617 | 3(Loss) | true |
| Glaze | 3830.29 | 0.216356 | 99.6855ms | 3808 | 40 | 168.317 | 948.125 | 0.0342899 | 0.627626 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9110.58 | 0.124438 | 43.0666ms | 3808 | 80 | 19.6834 | 398.613 | 0.253363 | 0.252278 | 1(Win) | true |
| simdjson (ondemand) | 8457.73 | 0.111008 | 45.9071ms | 3808 | 160 | 36.3506 | 429.381 | 0.00436694 | 0.273692 | 2(Loss) | true |
| Jsonifier | 4979.53 | 0.113747 | 76.2284ms | 3808 | 640 | 440.431 | 729.305 | 0.0644462 | 0.478686 | 3(Loss) | true |
| Glaze | 3995.7 | 0.0796103 | 94.6222ms | 3808 | 80 | 41.8829 | 908.875 | 0.168072 | 0.601326 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4273.62 | 0.0892013 | 105.658ms | 4557 | 160 | 131.653 | 1016.91 | 0.0122906 | 0.563238 | 1(Win) | true |
| Jsonifier (two-stage) | 3137.93 | 0.216575 | 141.832ms | 4557 | 4890 | 43994.2 | 1384.95 | 0.152534 | 0.772255 | 2(Loss) | true |
| simdjson (ondemand) | 2810.74 | 0.0853917 | 163.477ms | 4557 | 320 | 557.823 | 1546.17 | 0.978061 | 0.865657 | 3(Loss) | true |
| Glaze | 2255.41 | 0.0582366 | 201.087ms | 4557 | 40 | 50.3686 | 1926.88 | 0.686785 | 1.08275 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5733.89 | 0.0605992 | 88.9976ms | 4557 | 320 | 67.5062 | 757.931 | 0.0156701 | 0.415973 | 1(Win) | true |
| Jsonifier (two-stage) | 3930.22 | 0.0741742 | 123.375ms | 4557 | 640 | 430.537 | 1105.76 | 0.286169 | 0.613951 | 2(Loss) | true |
| simdjson (ondemand) | 3085.87 | 0.0768735 | 154.961ms | 4557 | 320 | 375.064 | 1408.32 | 0.624046 | 0.786271 | 3(Loss) | true |
| Glaze | 2693.12 | 0.139651 | 174.682ms | 4557 | 40 | 203.138 | 1613.7 | 0.184181 | 0.90429 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18978.5 | 0.269418 | 26.4378ms | 4743 | 80 | 32.9859 | 238.338 | 0.0157315 | 0.1159 | 1(Win) | true |
| Glaze | 6361.26 | 0.245993 | 74.4822ms | 4743 | 30 | 91.7885 | 711.067 | 0.0421723 | 0.374201 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23014.9 | 0.0720466 | 22.2883ms | 4743 | 1280 | 25.664 | 196.537 | 0.0162952 | 0.0931181 | 1(Win) | true |
| Glaze | 7669.9 | 0.0707467 | 62.6032ms | 4743 | 160 | 27.8522 | 589.744 | 0.0392273 | 0.308158 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3950.69 | 0.0922341 | 129.93ms | 5312 | 80 | 111.904 | 1282.29 | 0.0653557 | 0.612556 | 1(Win) | true |
| Jsonifier (two-stage) | 3406.63 | 0.153232 | 151.104ms | 5312 | 80 | 415.387 | 1487.08 | 0.0555088 | 0.713444 | 2(Loss) | true |
| simdjson (ondemand) | 3027.6 | 0.200315 | 170.762ms | 5312 | 4890 | 54936 | 1673.25 | 0.107315 | 0.804037 | 3(Loss) | true |
| Glaze | 2357.81 | 0.0769378 | 219.316ms | 5312 | 30 | 81.9782 | 2148.57 | 0.142935 | 1.03634 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5179.74 | 0.103724 | 108.983ms | 5312 | 80 | 82.3285 | 978.025 | 0.189515 | 0.46466 | 1(Win) | true |
| Jsonifier (two-stage) | 4414.13 | 0.355486 | 130.191ms | 5312 | 1280 | 21304.9 | 1147.66 | 0.394691 | 0.547217 | 2(Loss) | true |
| simdjson (ondemand) | 3546.13 | 0.190666 | 159.76ms | 5312 | 40 | 296.763 | 1428.58 | 0.033261 | 0.68509 | 3(Loss) | true |
| Glaze | 2711.95 | 0.139172 | 201.343ms | 5312 | 30 | 202.759 | 1868 | 0.162121 | 0.899448 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20513.6 | 0.123223 | 34.0562ms | 5865 | 160 | 18.0615 | 272.663 | 0.128199 | 0.108898 | 1(Win) | true |
| Glaze | 5155.56 | 0.107758 | 113.631ms | 5865 | 320 | 437.358 | 1084.91 | 0.00172823 | 0.468453 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21526.7 | 0.125809 | 29.2649ms | 5865 | 160 | 17.0971 | 259.831 | 0.495452 | 0.103274 | 1(Win) | true |
| Glaze | 6148.68 | 0.133923 | 93.9706ms | 5865 | 160 | 237.466 | 909.675 | 0.0343647 | 0.390016 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10061.5 | 0.145975 | 46.2145ms | 4557 | 30 | 11.9264 | 431.933 | 0.0848176 | 0.229552 | 1(Win) | true |
| simdjson (ondemand) | 9083.93 | 0.063731 | 51.5187ms | 4557 | 320 | 29.7483 | 478.416 | 0.16029 | 0.256185 | 2(Loss) | true |
| Jsonifier | 6491.19 | 0.0765605 | 70.835ms | 4557 | 160 | 42.0377 | 669.506 | 0.0755583 | 0.365638 | 3(Loss) | true |
| Glaze | 6007.18 | 0.099059 | 73.6809ms | 4557 | 80 | 41.0861 | 723.45 | 0.0103659 | 0.397638 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10516.5 | 0.0944493 | 47.8855ms | 4557 | 160 | 24.3742 | 413.244 | 0.263976 | 0.219548 | 1(Win) | true |
| simdjson (ondemand) | 9268.03 | 0.0619123 | 50.3393ms | 4557 | 320 | 26.9704 | 468.913 | 0.108079 | 0.251026 | 2(Loss) | true |
| Jsonifier | 6505.83 | 0.12739 | 70.0944ms | 4557 | 30 | 21.7241 | 668 | 0.0499251 | 0.36456 | 3(Loss) | true |
| Glaze | 6318.54 | 0.0858744 | 72.6206ms | 4557 | 80 | 27.9089 | 687.8 | 0.0290698 | 0.37619 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 10278.6 | 0.105955 | 52.5345ms | 5312 | 80 | 21.8163 | 492.863 | 0.0785606 | 0.228134 | 1(Win) | true |
| Jsonifier (two-stage) | 10211.5 | 0.194101 | 53.3889ms | 5312 | 30 | 27.8172 | 496.1 | 0 | 0.228414 | 2(Loss) | true |
| Jsonifier | 6581.11 | 0.174923 | 78.1833ms | 5312 | 30 | 54.392 | 769.767 | 0.212637 | 0.362036 | 3(Loss) | true |
| Glaze | 5491.1 | 0.05125 | 93.8474ms | 5312 | 160 | 35.7688 | 922.569 | 0.0481225 | 0.437471 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10721.5 | 0.129048 | 51.2214ms | 5312 | 40 | 14.8718 | 472.5 | 0.119786 | 0.217192 | 1(Win) | true |
| simdjson (ondemand) | 10572.6 | 0.0889481 | 52.3019ms | 5312 | 160 | 29.0635 | 479.156 | 0.0404193 | 0.220883 | 2(Loss) | true |
| Jsonifier | 7031.85 | 0.0833272 | 77.7299ms | 5312 | 80 | 28.8297 | 720.425 | 0.0173539 | 0.338933 | 3(Loss) | true |
| Glaze | 5580.84 | 0.123415 | 92.5082ms | 5312 | 30 | 37.6506 | 907.733 | 0 | 0.429738 | 4(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26150.9 | 0.302311 | 1745.65ms | 466906 | 320 | 847897 | 17027.2 | 0.229399 | 0.0945159 | 1(Win) | true |
| simdjson (ondemand) | 22544.9 | 0.493859 | 1954.21ms | 466906 | 1280 | 1.21781e+07 | 19750.6 | 0.200351 | 0.109654 | 2(Loss) | true |
| Glaze | 2704.72 | 0.251466 | 8496.79ms | 466906 | 40 | 6.85538e+06 | 164629 | 0.291401 | 0.915222 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26188.4 | 0.128244 | 1712.58ms | 466906 | 2560 | 1.21719e+06 | 17002.8 | 0.145555 | 0.0943867 | 1(Win) | true |
| simdjson (ondemand) | 23324.4 | 0.205346 | 1922.12ms | 466906 | 640 | 983538 | 19090.6 | 0.612166 | 0.105994 | 2(Loss) | true |
| Glaze | 2746.18 | 0.141397 | 8429ms | 466906 | 160 | 8.41017e+06 | 162144 | 0.677549 | 0.901401 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6052.85 | 0.150135 | 5761.6ms | 699405 | 1280 | 3.5036e+07 | 110197 | 0.428125 | 0.408916 | 1(Win) | true |
| Glaze | 3843.63 | 0.14952 | 8744.74ms | 699405 | 160 | 1.07719e+07 | 173535 | 1.74348 | 0.643985 | 2(Loss) | true |
| simdjson (ondemand) | 2627.36 | 0.0946415 | 7143.6ms | 767297 | 1280 | 8.89329e+07 | 278512 | 0.189238 | 0.942129 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6022.22 | 0.145968 | 5751.56ms | 699405 | 640 | 1.67278e+07 | 110757 | 0.245313 | 0.410988 | 1(Win) | true |
| Glaze | 4023.89 | 0.118352 | 8734.83ms | 699405 | 1280 | 4.92636e+07 | 165761 | 0.609478 | 0.615162 | 2(Loss) | true |
| simdjson (ondemand) | 2649.78 | 0.184292 | 7109.8ms | 767297 | 80 | 2.07211e+07 | 276156 | 0.392838 | 0.93424 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6245.09 | 0.197917 | 9844.58ms | 631514 | 80 | 2.91436e+06 | 96437.1 | 0.449662 | 0.39631 | 1(Win) | true |
| Glaze | 2541.87 | 0.127087 | 6027.84ms | 631514 | 80 | 7.25354e+06 | 236935 | 0.165122 | 0.973898 | 2(Loss) | true |
