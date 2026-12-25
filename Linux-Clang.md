# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the Clang 24.0.0 compiler).  

Latest results: (Dec 25, 2026)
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

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3992.83 | 0.18093 | 25.645ms | 905 | 160 | 24.4723 | 216.156 | 0.327802 | 0.543204 | 1(Win) | true |
| Glaze | 2159.67 | 2.03208 | 42.9149ms | 905 | 30 | 1978.45 | 399.633 | 1.04003 | 1.06866 | 2(Loss) | true |
| simdjson (ondemand) | 499.195 | 0.0649144 | 172.25ms | 905 | 30 | 37.7885 | 1728.93 | 0.0752474 | 4.8867 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2845.85 | 0.116906 | 34.1875ms | 905 | 160 | 20.1126 | 303.275 | 0.00824266 | 0.79529 | 1(Win) | true |
| Glaze | 202.671 | 0.63787 | 423.035ms | 905 | 640 | 472234 | 4258.5 | 0.148087 | 12.1404 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4275.16 | 0.164472 | 27.4707ms | 905 | 160 | 17.6399 | 201.881 | 0.0402626 | 0.501416 | 1(Win) | true |
| Glaze | 1081.54 | 0.345202 | 87.7758ms | 905 | 2560 | 19426.6 | 798.003 | 0.0719598 | 2.21491 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1383.23 | 0.0812413 | 128.809ms | 1811 | 30 | 30.869 | 1248.6 | 0.0560942 | 1.7529 | 1(Win) | true |
| Glaze | 963.195 | 0.210263 | 184.518ms | 1811 | 30 | 426.438 | 1793.1 | 0.637956 | 2.53055 | 2(Loss) | true |
| simdjson (ondemand) | 462.008 | 0.139194 | 378.805ms | 1811 | 4890 | 132401 | 3738.26 | 0.300685 | 5.3219 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 428.047 | 0.15306 | 458.701ms | 1997 | 40 | 1855.06 | 4449.25 | 0.243705 | 5.75098 | 1(Win) | true |
| Glaze | 289.912 | 0.227924 | 600.018ms | 1798 | 2560 | 465228 | 5914.57 | 0.502485 | 8.50268 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1186.33 | 0.251604 | 168.147ms | 1997 | 4890 | 79778.8 | 1605.36 | 0.168294 | 2.05312 | 1(Win) | true |
| Glaze | 592.832 | 0.119787 | 299.976ms | 1798 | 80 | 960.344 | 2892.4 | 0.20615 | 4.13909 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2104.85 | 0.105536 | 63.7856ms | 1313 | 80 | 31.5342 | 594.9 | 0.0799092 | 1.12317 | 1(Win) | true |
| Glaze | 1015.13 | 0.0514548 | 129.953ms | 1313 | 80 | 32.2277 | 1233.51 | 0.227489 | 2.38558 | 2(Loss) | true |
| simdjson (ondemand) | 358.268 | 0.0602292 | 354.69ms | 1313 | 40 | 177.251 | 3495.07 | 0.147329 | 6.85636 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1292.93 | 0.170734 | 101.157ms | 1313 | 160 | 437.458 | 968.475 | 0.0786701 | 1.86303 | 1(Win) | true |
| Glaze | 271.749 | 0.359174 | 457.73ms | 1313 | 640 | 175300 | 4607.83 | 0.0361346 | 9.057 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2407.91 | 0.0962085 | 61.0484ms | 1313 | 80 | 20.0247 | 520.025 | 0.0480515 | 0.976647 | 1(Win) | true |
| Glaze | 1022.36 | 0.276782 | 127.94ms | 1313 | 4890 | 56195.9 | 1224.78 | 0.842495 | 2.36642 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1727.62 | 0.137888 | 238.099ms | 4215 | 40 | 411.731 | 2326.75 | 0.195935 | 1.41623 | 1(Win) | true |
| Glaze | 1123.43 | 0.26941 | 369.223ms | 4215 | 30 | 2787.75 | 3578.1 | 0.345882 | 2.1883 | 2(Loss) | true |
| simdjson (ondemand) | 906.922 | 0.388138 | 455.705ms | 4215 | 320 | 94706.1 | 4432.28 | 0.45319 | 2.71366 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3183.29 | 0.458179 | 130.908ms | 4215 | 1280 | 42847.2 | 1262.76 | 1.82247 | 0.761097 | 1(Win) | true |
| Glaze | 1545.92 | 0.298676 | 269.027ms | 4215 | 40 | 2412.59 | 2600.22 | 0.800206 | 1.58587 | 2(Loss) | true |
| simdjson (ondemand) | 1059.09 | 0.435143 | 388.735ms | 4215 | 1280 | 349144 | 3795.47 | 0.170064 | 2.32135 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3630.91 | 0.225051 | 115.346ms | 4215 | 80 | 496.613 | 1107.09 | 0.0395337 | 0.665848 | 1(Win) | true |
| Glaze | 847.326 | 0.157174 | 473.371ms | 4215 | 4890 | 271870 | 4744.03 | 0.541184 | 2.90559 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8463.22 | 0.0295386 | 54.9742ms | 4215 | 1280 | 25.1951 | 474.966 | 0.176346 | 0.275922 | 1(Win) | true |
| Glaze | 2505.56 | 0.0914482 | 172.128ms | 4215 | 80 | 172.197 | 1604.33 | 0.178883 | 0.972031 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1994.51 | 0.0432444 | 61.1922ms | 1213 | 640 | 40.2613 | 579.995 | 0.0621924 | 1.18541 | 1(Win) | true |
| Glaze | 1066.75 | 0.066766 | 111.714ms | 1213 | 40 | 20.9686 | 1084.42 | 0.134661 | 2.26235 | 2(Loss) | true |
| simdjson (ondemand) | 363.939 | 0.537395 | 324.263ms | 1213 | 80 | 23342.2 | 3178.57 | 0.0243761 | 6.73354 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1236.61 | 0.184637 | 101.025ms | 1213 | 30 | 89.4989 | 935.467 | 0.138775 | 1.94328 | 1(Win) | true |
| Glaze | 253.338 | 0.232675 | 460.351ms | 1213 | 2560 | 288975 | 4566.26 | 0.695198 | 9.70874 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2364.36 | 0.0500647 | 57.3388ms | 1213 | 320 | 19.2003 | 489.269 | 0.0319456 | 0.988371 | 1(Win) | true |
| Glaze | 902.474 | 0.665303 | 137.711ms | 1213 | 1280 | 93089.7 | 1281.82 | 1.14977 | 2.68366 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1715.01 | 0.0581538 | 5303.69ms | 94653 | 4890 | 4.58145e+06 | 52634.3 | 0.232446 | 1.44283 | 1(Win) | true |
| Jsonifier (two-stage) | 1584.83 | 0.101178 | 5780.17ms | 94653 | 2560 | 8.50185e+06 | 56957.6 | 0.0624504 | 1.56137 | 2(Loss) | true |
| Glaze | 1408.17 | 0.372503 | 6420.48ms | 94653 | 40 | 2.28075e+06 | 64103.2 | 0.102049 | 1.7574 | 3(Loss) | true |
| simdjson (ondemand) | 1339.68 | 0.0478043 | 6758.62ms | 94653 | 4890 | 5.07352e+06 | 67380.3 | 0.264091 | 1.84727 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2603.83 | 0.310335 | 4750.55ms | 94653 | 640 | 7.4077e+06 | 34667.4 | 0.431613 | 0.950083 | 1(Win) | true |
| Jsonifier (two-stage) | 2313.32 | 0.494546 | 5173.66ms | 94653 | 40 | 1.4896e+06 | 39020.9 | 0.0459798 | 1.06943 | 2(Loss) | true |
| Glaze | 1896.33 | 0.157176 | 6030.43ms | 94653 | 640 | 3.58252e+06 | 47601.4 | 0.238423 | 1.30482 | 3(Loss) | true |
| simdjson (ondemand) | 1837.96 | 0.079053 | 6149.61ms | 94653 | 1280 | 1.9295e+06 | 49113.3 | 0.00125349 | 1.34627 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20518.6 | 0.0468533 | 451.644ms | 94653 | 80 | 339.893 | 4399.32 | 0.904842 | 0.119911 | 1(Win) | true |
| Glaze | 5298.36 | 0.112376 | 1729.31ms | 94653 | 2560 | 938374 | 17037 | 0.508996 | 0.466538 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20697.5 | 0.0517768 | 449.158ms | 94653 | 30 | 152.976 | 4361.3 | 0.440579 | 0.118866 | 1(Win) | true |
| Glaze | 5811.27 | 0.20748 | 1570.67ms | 94653 | 1280 | 1.3295e+06 | 15533.3 | 0.140395 | 0.425289 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1963.13 | 0.186247 | 6083.66ms | 124597 | 320 | 4.06676e+06 | 60528.4 | 0.31048 | 1.26056 | 1(Win) | true |
| Jsonifier (two-stage) | 1766.26 | 0.276109 | 6704.66ms | 124597 | 320 | 1.10413e+07 | 67275 | 0.103703 | 1.40111 | 2(Loss) | true |
| simdjson (ondemand) | 1710.05 | 0.141109 | 6943.91ms | 124597 | 640 | 6.15304e+06 | 69486.4 | 0.510246 | 1.44721 | 3(Loss) | true |
| Glaze | 1643.98 | 0.137829 | 7353.11ms | 124597 | 640 | 6.35166e+06 | 72279 | 0.00906345 | 1.5054 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2762.06 | 0.0836706 | 5552.18ms | 124597 | 2560 | 3.31692e+06 | 43020.4 | 0.109487 | 0.895785 | 1(Win) | true |
| Jsonifier (two-stage) | 2433.24 | 0.106346 | 6193.41ms | 124597 | 2560 | 6.90437e+06 | 48834.1 | 0.229002 | 1.0169 | 2(Loss) | true |
| simdjson (ondemand) | 2389.71 | 0.108965 | 6294.66ms | 124597 | 1280 | 3.75759e+06 | 49723.6 | 0.380899 | 1.03544 | 3(Loss) | true |
| Glaze | 2146.74 | 0.391508 | 6852.58ms | 124597 | 640 | 3.00551e+07 | 55351.5 | 0.311586 | 1.15273 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18410.2 | 0.0399901 | 699.247ms | 136037 | 40 | 317.661 | 7046.93 | 0.162101 | 0.13394 | 1(Win) | true |
| Glaze | 5902.85 | 0.15383 | 2211.42ms | 136076 | 2560 | 2.92794e+06 | 21984.7 | 0.145564 | 0.418901 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18945.9 | 0.035067 | 716.928ms | 136037 | 40 | 230.644 | 6847.65 | 0.0639713 | 0.130159 | 1(Win) | true |
| Glaze | 6275.94 | 0.291061 | 2038ms | 136076 | 320 | 1.15911e+06 | 20677.7 | 0.0659997 | 0.393959 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 882.114 | 0.194483 | 7559.63ms | 2251027 | 80 | 1.79212e+09 | 2.43364e+06 | 0.492881 | 2.80661 | 1(Win) | true |
| Jsonifier (two-stage) | 862.069 | 0.112685 | 7581.88ms | 2251027 | 40 | 3.14971e+08 | 2.49023e+06 | 0.273959 | 2.87186 | 2(Loss) | true |
| Glaze | 742.472 | 0.369247 | 9057.15ms | 2251027 | 160 | 1.82371e+10 | 2.89135e+06 | 0.114877 | 3.33448 | 3(Loss) | true |
| simdjson (ondemand) | 735.781 | 0.156205 | 8870.39ms | 2251027 | 80 | 1.66167e+09 | 2.91765e+06 | 0.85311 | 3.3648 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1070.62 | 0.114361 | 7542.83ms | 2251027 | 160 | 8.41331e+08 | 2.00515e+06 | 0.314732 | 2.31245 | 1(Win) | true |
| Jsonifier (two-stage) | 1065.99 | 0.122089 | 7631.48ms | 2251027 | 30 | 1.81353e+08 | 2.01385e+06 | 0.601205 | 2.32249 | 2(Loss) | true |
| Glaze | 900.268 | 0.145891 | 9023.66ms | 2251027 | 80 | 9.68197e+08 | 2.38456e+06 | 0.167822 | 2.75001 | 3(Loss) | true |
| simdjson (ondemand) | 893.098 | 0.0618954 | 8836.42ms | 2251027 | 40 | 8.854e+07 | 2.40371e+06 | 0.776268 | 2.77207 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1622.65 | 0.161342 | 7690.66ms | 2090326 | 40 | 1.57157e+08 | 1.22854e+06 | 1.07803 | 1.52562 | 1(Win) | true |
| Glaze | 985.757 | 0.0375022 | 6338.43ms | 2090234 | 30 | 1.72538e+07 | 2.0222e+06 | 0.11558 | 2.51151 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1627.01 | 0.119954 | 7781.48ms | 2090326 | 40 | 8.64054e+07 | 1.22525e+06 | 0.107578 | 1.52164 | 1(Win) | true |
| Glaze | 1002.43 | 0.0356303 | 6169.15ms | 2090234 | 160 | 8.03235e+07 | 1.98857e+06 | 1.24046 | 2.46974 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1954.7 | 0.131532 | 8195.63ms | 5373214 | 80 | 9.51178e+08 | 2.62152e+06 | 0.237227 | 1.26656 | 1(Win) | true |
| Jsonifier | 1867.86 | 0.302464 | 8381.81ms | 5373214 | 30 | 2.06562e+09 | 2.74341e+06 | 1.62006 | 1.32545 | 2(Loss) | true |
| simdjson (ondemand) | 1675.98 | 0.214959 | 9444.65ms | 5373214 | 160 | 6.91132e+09 | 3.05749e+06 | 1.49067 | 1.47719 | 3(Loss) | true |
| Glaze | 1556.37 | 0.0889387 | 10261.6ms | 5373214 | 40 | 3.42993e+08 | 3.29247e+06 | 0.186493 | 1.59073 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2366.64 | 0.17178 | 8286.51ms | 5373214 | 40 | 5.53365e+08 | 2.16522e+06 | 0.387421 | 1.0461 | 1(Win) | true |
| Jsonifier | 2216.93 | 0.655941 | 8306.61ms | 5373214 | 40 | 9.19507e+09 | 2.31144e+06 | 0.15692 | 1.11677 | 2(Loss) | true |
| simdjson (ondemand) | 2016.14 | 0.167868 | 9353.75ms | 5373214 | 80 | 1.4563e+09 | 2.54163e+06 | 0.00983717 | 1.22791 | 3(Loss) | true |
| Glaze | 1797.01 | 0.191653 | 10121.8ms | 5373214 | 30 | 8.96023e+08 | 2.85157e+06 | 0.266679 | 1.37771 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4454.21 | 0.12361 | 8869.44ms | 6661989 | 80 | 2.48694e+08 | 1.42637e+06 | 0.353515 | 0.555817 | 1(Win) | true |
| Glaze | 3063.59 | 0.0745925 | 6389.04ms | 6661897 | 160 | 3.82865e+08 | 2.0738e+06 | 1.32691 | 0.808074 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4607.64 | 0.132002 | 8724.79ms | 6661989 | 30 | 9.93885e+07 | 1.37888e+06 | 0.00961559 | 0.537301 | 1(Win) | true |
| Glaze | 3388.74 | 0.0924703 | 5786.75ms | 6661897 | 80 | 2.40444e+08 | 1.87482e+06 | 0.674944 | 0.730576 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1995.47 | 0.0783847 | 6137.93ms | 500299 | 640 | 2.24809e+07 | 239103 | 0.108886 | 1.24051 | 1(Win) | true |
| Jsonifier (two-stage) | 1777.4 | 0.149738 | 6955.82ms | 500299 | 160 | 2.58508e+07 | 268438 | 0.120907 | 1.39269 | 2(Loss) | true |
| Glaze | 1463.01 | 0.0672653 | 8299.53ms | 500299 | 1280 | 6.1597e+07 | 326124 | 0.461929 | 1.69205 | 3(Loss) | true |
| simdjson (ondemand) | 1394.29 | 0.142152 | 8768.27ms | 500299 | 160 | 3.78602e+07 | 342198 | 0.0654346 | 1.77542 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2425.32 | 0.259441 | 5934.47ms | 500299 | 40 | 1.04197e+07 | 196725 | 0.129809 | 1.02063 | 1(Win) | true |
| Jsonifier (two-stage) | 2103.07 | 0.107561 | 6729.57ms | 500299 | 320 | 1.9055e+07 | 226869 | 0.0365735 | 1.17707 | 2(Loss) | true |
| Glaze | 1674.01 | 0.0804956 | 8124.29ms | 500299 | 640 | 3.36873e+07 | 285017 | 0.0980051 | 1.4788 | 3(Loss) | true |
| simdjson (ondemand) | 1641.55 | 0.234368 | 8120.05ms | 500299 | 80 | 3.71223e+07 | 290653 | 0.104538 | 1.50804 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9671.89 | 0.308028 | 5010.44ms | 500299 | 160 | 3.69435e+06 | 49330.8 | 0.231959 | 0.25583 | 1(Win) | true |
| Glaze | 3689.99 | 0.0858472 | 6604.29ms | 500299 | 1280 | 1.57714e+07 | 129302 | 0.0887252 | 0.670732 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9519.44 | 0.0947941 | 4951.8ms | 500299 | 2560 | 5.77882e+06 | 50120.8 | 0.235605 | 0.259924 | 1(Win) | true |
| Glaze | 4063.79 | 0.384144 | 6101.11ms | 500299 | 30 | 6.10248e+06 | 117408 | 0.199703 | 0.609074 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3627.32 | 0.136606 | 7686.79ms | 1151920 | 80 | 1.36931e+07 | 302856 | 0.297361 | 0.682426 | 1(Win) | true |
| Jsonifier | 3478.96 | 0.272459 | 8040.53ms | 1151920 | 640 | 4.73726e+08 | 315772 | 0.190101 | 0.711562 | 2(Loss) | true |
| simdjson (ondemand) | 2942.01 | 0.365304 | 9658.82ms | 1151920 | 40 | 7.44262e+07 | 373404 | 0.0944933 | 0.841422 | 3(Loss) | true |
| Glaze | 2346.16 | 0.0595896 | 5964.9ms | 1151920 | 640 | 4.98253e+07 | 468236 | 0.169777 | 1.05515 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4322.4 | 0.120445 | 7498.32ms | 1151920 | 640 | 5.99725e+07 | 254154 | 0.118277 | 0.572707 | 1(Win) | true |
| Jsonifier | 4086.28 | 0.119828 | 7681.75ms | 1151920 | 640 | 6.64182e+07 | 268840 | 0.153656 | 0.605814 | 2(Loss) | true |
| simdjson (ondemand) | 3458.14 | 0.104676 | 9026.43ms | 1151920 | 1280 | 1.41536e+08 | 317673 | 0.0841804 | 0.715858 | 3(Loss) | true |
| Glaze | 2621.73 | 0.138452 | 5848.59ms | 1151920 | 80 | 2.69252e+07 | 419019 | 0.254921 | 0.944266 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13775.4 | 0.279513 | 5131.23ms | 1439562 | 320 | 2.48319e+07 | 99661.5 | 0.106091 | 0.179664 | 1(Win) | true |
| Glaze | 4909.65 | 0.119808 | 7225.13ms | 1439584 | 320 | 3.59163e+07 | 279632 | 0.476859 | 0.504191 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15998.7 | 0.353237 | 8788.04ms | 1439562 | 80 | 7.35045e+06 | 85811.7 | 1.54677 | 0.154697 | 1(Win) | true |
| Glaze | 5826.51 | 0.227761 | 6032.84ms | 1439584 | 160 | 4.60826e+07 | 235629 | 0.0891123 | 0.424862 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2163.46 | 0.18488 | 2507.57ms | 56369 | 1280 | 2.7013e+06 | 24848 | 0.478013 | 1.14278 | 1(Win) | true |
| Jsonifier (two-stage) | 1995.34 | 0.213069 | 2722.63ms | 56369 | 2560 | 8.43583e+06 | 26941.7 | 0.00452242 | 1.23931 | 2(Loss) | true |
| Glaze | 1599.91 | 0.265842 | 3373.89ms | 56369 | 320 | 2.55323e+06 | 33600.5 | 0.0930633 | 1.54616 | 3(Loss) | true |
| simdjson (ondemand) | 1445.18 | 0.0843122 | 3639.66ms | 56369 | 1280 | 1.25901e+06 | 37198 | 0.644055 | 1.71184 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3060.49 | 0.102004 | 2123.34ms | 56369 | 4890 | 1.5698e+06 | 17565.1 | 0.0253058 | 0.8077 | 1(Win) | true |
| Jsonifier (two-stage) | 2686.06 | 0.0326234 | 2449.86ms | 56369 | 40 | 1705.17 | 20013.6 | 0.523513 | 0.920383 | 2(Loss) | true |
| Glaze | 2029.79 | 0.130717 | 3002.15ms | 56369 | 640 | 767051 | 26484.3 | 0.0283385 | 1.21848 | 3(Loss) | true |
| simdjson (ondemand) | 1797.05 | 0.371185 | 3437.4ms | 56369 | 160 | 1.97271e+06 | 29914.4 | 0.262559 | 1.37646 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14998.7 | 0.0553843 | 361.314ms | 56369 | 40 | 157.618 | 3584.15 | 0.148119 | 0.163845 | 1(Win) | true |
| Glaze | 3653.11 | 0.103202 | 1491.58ms | 56369 | 2560 | 590428 | 14715.6 | 0.559998 | 0.67639 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15462.5 | 0.0350119 | 354.196ms | 56369 | 80 | 118.534 | 3476.65 | 0.0610847 | 0.158818 | 1(Win) | true |
| Glaze | 3866.66 | 0.129586 | 1401.57ms | 56369 | 2560 | 830935 | 13902.9 | 0.0541384 | 0.639044 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2780.99 | 0.467825 | 2900.66ms | 83958 | 40 | 725691 | 28791.4 | 0.101663 | 0.889381 | 1(Win) | true |
| Jsonifier (two-stage) | 2643.87 | 0.0872096 | 2989.69ms | 83958 | 4890 | 3.411e+06 | 30284.6 | 0.20881 | 0.93552 | 2(Loss) | true |
| simdjson (ondemand) | 2061.16 | 0.0871336 | 3869.12ms | 83958 | 2560 | 2.93301e+06 | 38846.4 | 0.00148419 | 1.2003 | 3(Loss) | true |
| Glaze | 1863.42 | 0.153071 | 4274.46ms | 83958 | 640 | 2.76864e+06 | 42968.6 | 0.0274798 | 1.32774 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3632.32 | 0.0983547 | 2554.43ms | 83958 | 2560 | 1.20334e+06 | 22043.4 | 0.466795 | 0.680707 | 1(Win) | true |
| Jsonifier (two-stage) | 3433.11 | 0.184071 | 2727.06ms | 83958 | 640 | 1.17951e+06 | 23322.5 | 0.284702 | 0.720269 | 2(Loss) | true |
| simdjson (ondemand) | 2544.42 | 0.592798 | 3455.82ms | 83958 | 40 | 1.39194e+06 | 31468.3 | 0.30944 | 0.972165 | 3(Loss) | true |
| Glaze | 2289.9 | 0.0733883 | 3892.51ms | 83958 | 2560 | 1.68571e+06 | 34965.9 | 0.0626278 | 1.08033 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17597.2 | 0.19968 | 520.189ms | 94370 | 1280 | 133493 | 5114.35 | 0.260396 | 0.139871 | 1(Win) | true |
| Glaze | 3372.25 | 0.122839 | 2676.29ms | 94370 | 1280 | 1.37566e+06 | 26687.9 | 0.303545 | 0.733415 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18042.7 | 0.0483582 | 504.572ms | 94370 | 40 | 232.738 | 4988.07 | 0.316253 | 0.136473 | 1(Win) | true |
| Glaze | 3631.91 | 0.20287 | 2528.27ms | 94370 | 30 | 75815.4 | 24779.9 | 0.0675735 | 0.680935 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1862.1 | 0.352596 | 2760.83ms | 53331 | 320 | 2.96796e+06 | 27313.4 | 0.0736389 | 1.32814 | 1(Win) | true |
| Jsonifier (two-stage) | 1686.4 | 0.634266 | 3034.24ms | 53331 | 40 | 1.46367e+06 | 30159.2 | 0.0857764 | 1.46629 | 2(Loss) | true |
| simdjson (ondemand) | 1506.06 | 0.389686 | 3432.17ms | 53331 | 160 | 2.77093e+06 | 33770.5 | 0.241527 | 1.64253 | 3(Loss) | true |
| Glaze | 1406.55 | 0.136539 | 3568.89ms | 53331 | 2560 | 6.24022e+06 | 36159.6 | 0.439658 | 1.75884 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2572.22 | 0.323415 | 2545.54ms | 53331 | 160 | 654311 | 19773 | 0.232167 | 0.961144 | 1(Win) | true |
| Jsonifier (two-stage) | 2245.25 | 0.208337 | 2822.67ms | 53331 | 1280 | 2.85082e+06 | 22652.4 | 0.125119 | 1.10126 | 2(Loss) | true |
| simdjson (ondemand) | 1938.58 | 0.0768643 | 3128.94ms | 53331 | 2560 | 1.04108e+06 | 26235.9 | 0.872787 | 1.2758 | 3(Loss) | true |
| Glaze | 1770.87 | 0.075803 | 3455.1ms | 53331 | 4890 | 2.31775e+06 | 28720.5 | 0.337243 | 1.39673 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17027.9 | 0.0479252 | 330.661ms | 58581 | 160 | 395.585 | 3280.92 | 0.0196172 | 0.144199 | 1(Win) | true |
| Glaze | 6026.53 | 0.495482 | 956.181ms | 58581 | 160 | 337563 | 9270.21 | 0.0459343 | 0.409677 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17901.3 | 0.0484324 | 326.708ms | 58581 | 160 | 365.541 | 3120.84 | 0.410017 | 0.137119 | 1(Win) | true |
| Glaze | 6422.63 | 0.0837577 | 872.898ms | 58581 | 4890 | 259565 | 8698.49 | 0.570865 | 0.384239 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 2244.18 | 0.21049 | 2889.09ms | 65103 | 320 | 1.08517e+06 | 27665.8 | 0.0447956 | 1.10216 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2241.57 | 0.0647123 | 2797.67ms | 65103 | 4890 | 1.57102e+06 | 27698.1 | 0.179169 | 1.10334 | 1(Tie) | true |
| simdjson (ondemand) | 1864.53 | 0.285896 | 3386.26ms | 65103 | 160 | 1.45011e+06 | 33299.1 | 0.168983 | 1.32675 | 3(Loss) | true |
| Glaze | 1583.8 | 0.195583 | 4029.1ms | 65103 | 320 | 1.88109e+06 | 39201.2 | 0.643406 | 1.56213 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2954.31 | 0.338618 | 2610.48ms | 65103 | 160 | 810273 | 21015.8 | 0.453898 | 0.836949 | 1(Win) | true |
| Jsonifier (two-stage) | 2779.5 | 0.102398 | 2620.97ms | 65103 | 2560 | 1.33935e+06 | 22337.5 | 0.473966 | 0.889589 | 2(Loss) | true |
| simdjson (ondemand) | 2320.97 | 0.422345 | 3276.25ms | 65103 | 80 | 1.02115e+06 | 26750.5 | 0.0476854 | 1.06564 | 3(Loss) | true |
| Glaze | 1931.46 | 0.0942274 | 3768.81ms | 65103 | 2560 | 2.34869e+06 | 32145.2 | 0.385837 | 1.28075 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15887.1 | 0.0898853 | 483.958ms | 78778 | 30 | 542.024 | 4728.9 | 0.0626955 | 0.154931 | 1(Win) | true |
| Glaze | 4942.29 | 0.248311 | 1571.96ms | 78778 | 640 | 911851 | 15201.2 | 0.368163 | 0.500036 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16249.9 | 0.122479 | 508.764ms | 78778 | 30 | 961.954 | 4623.33 | 0.453593 | 0.151477 | 1(Win) | true |
| Glaze | 5624.11 | 0.178397 | 1349.06ms | 78778 | 1280 | 726924 | 13358.3 | 0.0202256 | 0.439312 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2130.55 | 0.229543 | 545.346ms | 11812 | 2560 | 377079 | 5287.27 | 0.222695 | 1.15412 | 1(Win) | true |
| Jsonifier (two-stage) | 1875.04 | 0.0702969 | 608.116ms | 11812 | 30 | 535.082 | 6007.77 | 0.251417 | 1.31431 | 2(Loss) | true |
| Glaze | 1553.73 | 0.108432 | 727.793ms | 11812 | 4890 | 302220 | 7250.17 | 0.0547988 | 1.58747 | 3(Loss) | true |
| simdjson (ondemand) | 1303.63 | 0.358773 | 866.404ms | 11812 | 640 | 615115 | 8641.08 | 0.180946 | 1.89328 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2338.35 | 0.0340967 | 523.06ms | 11812 | 160 | 431.691 | 4817.42 | 0.452929 | 1.0529 | 1(Win) | true |
| Jsonifier (two-stage) | 2063.45 | 0.0778711 | 589.242ms | 11812 | 30 | 542.166 | 5459.2 | 0.0671198 | 1.19398 | 2(Loss) | true |
| Glaze | 1753.69 | 0.0993772 | 691.401ms | 11812 | 40 | 1629.95 | 6423.48 | 0.173233 | 1.40598 | 3(Loss) | true |
| simdjson (ondemand) | 1441.22 | 0.400781 | 874.128ms | 11812 | 160 | 157008 | 7816.17 | 0.719643 | 1.71206 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11868.9 | 0.110949 | 100.935ms | 11812 | 30 | 33.2655 | 949.1 | 0.210283 | 0.202356 | 1(Win) | true |
| Glaze | 2995.57 | 0.213556 | 392.436ms | 11812 | 2560 | 165103 | 3760.49 | 0.163769 | 0.820803 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11894.4 | 0.122337 | 97.6099ms | 11812 | 30 | 40.2713 | 947.067 | 0.140984 | 0.202277 | 1(Win) | true |
| Glaze | 3476.58 | 0.128633 | 335.236ms | 11812 | 80 | 1389.76 | 3240.2 | 0.069392 | 0.706424 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3723.2 | 0.341613 | 673.236ms | 25388 | 320 | 157922 | 6502.98 | 0.127219 | 0.662366 | 1(Win) | true |
| Jsonifier (two-stage) | 3271.36 | 0.0778521 | 731.995ms | 25388 | 30 | 996.006 | 7401.17 | 0.0937668 | 0.753911 | 2(Loss) | true |
| simdjson (ondemand) | 2706.8 | 0.0880877 | 940.21ms | 25388 | 40 | 2483.33 | 8944.83 | 0.0194674 | 0.91211 | 3(Loss) | true |
| Glaze | 2400.59 | 0.0455096 | 1019.45ms | 25388 | 40 | 842.728 | 10085.8 | 0.890944 | 1.02855 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3994.59 | 0.121553 | 692.517ms | 25388 | 30 | 1628.42 | 6061.17 | 0.120584 | 0.617293 | 1(Win) | true |
| Jsonifier (two-stage) | 3528.63 | 0.0553682 | 749.648ms | 25388 | 40 | 577.331 | 6861.55 | 0.466836 | 0.698899 | 2(Loss) | true |
| simdjson (ondemand) | 2790.15 | 0.31897 | 894.793ms | 25388 | 320 | 245162 | 8677.64 | 0.145026 | 0.884564 | 3(Loss) | true |
| Glaze | 2635.75 | 0.0412721 | 992.464ms | 25388 | 30 | 431.206 | 9185.97 | 0.238562 | 0.936738 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17799 | 0.0786643 | 174.652ms | 31235 | 40 | 69.3276 | 1673.58 | 0.160093 | 0.137011 | 1(Win) | true |
| Glaze | 5203.22 | 0.12867 | 599.495ms | 31235 | 40 | 2170.48 | 5724.93 | 0.0955431 | 0.47363 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18014.8 | 0.0729378 | 169.985ms | 31235 | 30 | 43.6368 | 1653.53 | 0.140913 | 0.135207 | 1(Win) | true |
| Glaze | 5643.49 | 0.0747357 | 534.381ms | 31235 | 30 | 466.838 | 5278.3 | 0.171478 | 0.436478 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2716.28 | 0.136249 | 3766.38ms | 108313 | 2560 | 6.87253e+06 | 38028.3 | 0.150606 | 0.910821 | 1(Win) | true |
| Jsonifier (two-stage) | 2672.1 | 0.238757 | 3893.04ms | 108313 | 320 | 2.72597e+06 | 38657 | 0.699576 | 0.925886 | 2(Loss) | true |
| Glaze | 1704.07 | 0.0912111 | 6138.17ms | 108313 | 2560 | 7.82572e+06 | 60617 | 0.133091 | 1.45217 | 3(Loss) | true |
| simdjson (ondemand) | 1643.2 | 0.064213 | 6242.12ms | 108313 | 2560 | 4.17123e+06 | 62862.2 | 0.0255516 | 1.50602 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3091.77 | 0.292214 | 3417.74ms | 108313 | 320 | 3.05e+06 | 33409.8 | 0.237659 | 0.800122 | 1(Win) | true |
| Jsonifier (two-stage) | 3041.23 | 0.305212 | 3723.6ms | 108313 | 320 | 3.43888e+06 | 33965 | 0.208922 | 0.813417 | 2(Loss) | true |
| simdjson (ondemand) | 1864.46 | 0.100769 | 5935.21ms | 108313 | 1280 | 3.98955e+06 | 55402.3 | 0.781648 | 1.32727 | 3(Loss) | true |
| Glaze | 1847.3 | 0.350619 | 6033.69ms | 108313 | 40 | 1.5375e+06 | 55916.8 | 0.0827926 | 1.33962 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18380.3 | 0.0659194 | 592.407ms | 108313 | 80 | 1097.92 | 5619.89 | 0.0295912 | 0.134097 | 1(Win) | true |
| Glaze | 3637.42 | 0.114456 | 2819.22ms | 108313 | 2560 | 2.70454e+06 | 28398 | 0.255247 | 0.679993 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17436.8 | 0.0359686 | 601.93ms | 108313 | 30 | 136.207 | 5924 | 0.0844737 | 0.14133 | 1(Win) | true |
| Glaze | 3973.7 | 0.224501 | 2646.96ms | 108313 | 320 | 1.08983e+06 | 25994.7 | 0.564471 | 0.622418 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 3778.48 | 0.128224 | 4634.56ms | 183677 | 640 | 2.26147e+06 | 46359.3 | 0.44767 | 0.654848 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3771.25 | 0.203792 | 4669.24ms | 183677 | 640 | 5.73448e+06 | 46448.2 | 0.000248932 | 0.656057 | 1(Tie) | true |
| simdjson (ondemand) | 2732.64 | 0.38146 | 6513.26ms | 183677 | 30 | 1.79377e+06 | 64102.2 | 0.400404 | 0.905569 | 3(Loss) | true |
| Glaze | 2080.3 | 0.24432 | 8018.64ms | 183677 | 160 | 6.77165e+06 | 84203.1 | 0.517559 | 1.18971 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4359.54 | 0.239215 | 4304.35ms | 183677 | 160 | 1.47816e+06 | 40180.4 | 0.174846 | 0.567514 | 1(Win) | true |
| Jsonifier | 4200.8 | 0.0731493 | 4283.68ms | 183677 | 2560 | 2.38181e+06 | 41698.8 | 0.239512 | 0.588973 | 2(Loss) | true |
| simdjson (ondemand) | 2948.25 | 0.0814174 | 6222.94ms | 183677 | 1280 | 2.9952e+06 | 59414.3 | 0.429214 | 0.839377 | 3(Loss) | true |
| Glaze | 2329.89 | 0.11476 | 7693.85ms | 183677 | 320 | 2.38215e+06 | 75182.8 | 0.152652 | 1.06224 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19693.3 | 0.135288 | 1035.53ms | 213963 | 4890 | 960875 | 10361.5 | 0.324868 | 0.125387 | 1(Win) | true |
| Glaze | 3709.7 | 0.319879 | 5332.11ms | 213963 | 80 | 2.47664e+06 | 55004.7 | 0.565643 | 0.667036 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21181.4 | 0.169 | 983.623ms | 213963 | 2560 | 678545 | 9633.49 | 0.0301267 | 0.116569 | 1(Win) | true |
| Glaze | 4053.63 | 0.145997 | 5033.96ms | 213963 | 640 | 3.45667e+06 | 50337.9 | 0.302727 | 0.610431 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 912.621 | 0.155774 | 6086.14ms | 1834197 | 30 | 2.67437e+08 | 1.91671e+06 | 1.51405 | 2.71278 | 1(Win) | true |
| Jsonifier (two-stage) | 801.268 | 0.200327 | 6890.07ms | 1834197 | 80 | 1.53006e+09 | 2.18307e+06 | 0.165229 | 3.08978 | 2(Loss) | true |
| Glaze | 666.525 | 0.127611 | 8308.52ms | 1834197 | 80 | 8.97275e+08 | 2.6244e+06 | 0.743118 | 3.71442 | 3(Loss) | true |
| simdjson (ondemand) | 629.66 | 0.256734 | 8588.3ms | 1834197 | 160 | 8.13894e+09 | 2.77805e+06 | 2.06489 | 3.9318 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1010.42 | 0.146585 | 6053.31ms | 1834197 | 80 | 5.15179e+08 | 1.73119e+06 | 0.324292 | 2.45021 | 1(Win) | true |
| Jsonifier (two-stage) | 886.387 | 0.383779 | 6932.04ms | 1834197 | 30 | 1.72079e+09 | 1.97343e+06 | 1.07594 | 2.79307 | 2(Loss) | true |
| Glaze | 732.889 | 0.16484 | 8290.37ms | 1834197 | 30 | 4.64365e+08 | 2.38675e+06 | 0.421373 | 3.37808 | 3(Loss) | true |
| simdjson (ondemand) | 699.908 | 0.322386 | 8434.55ms | 1834197 | 80 | 5.19341e+09 | 2.49922e+06 | 0.0317588 | 3.53724 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1961.55 | 0.116992 | 5916.82ms | 1922245 | 160 | 1.91272e+08 | 934564 | 0.54341 | 1.2621 | 1(Win) | true |
| Glaze | 654.592 | 0.170629 | 8294.39ms | 1833577 | 40 | 8.31048e+08 | 2.67134e+06 | 0.283097 | 3.78214 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1877.14 | 0.0848558 | 5965.79ms | 1922245 | 30 | 2.06019e+07 | 976589 | 0.165102 | 1.31886 | 1(Win) | true |
| Glaze | 655.942 | 0.274861 | 8012.86ms | 1833577 | 160 | 8.59043e+09 | 2.66584e+06 | 0.78379 | 3.77436 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2727.28 | 0.111156 | 8131.47ms | 7351818 | 80 | 6.53257e+08 | 2.57078e+06 | 0.394735 | 0.907745 | 1(Win) | true |
| Jsonifier (two-stage) | 2682.05 | 0.125377 | 8004.99ms | 7351818 | 40 | 4.29684e+08 | 2.61413e+06 | 0.163464 | 0.92305 | 2(Loss) | true |
| simdjson (ondemand) | 2351.06 | 0.180722 | 9477.42ms | 7351818 | 160 | 4.64734e+09 | 2.98216e+06 | 0.054437 | 1.05299 | 3(Loss) | true |
| Glaze | 2112.1 | 0.103903 | 5036.35ms | 7351818 | 40 | 4.75856e+08 | 3.31956e+06 | 0.153544 | 1.17215 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2983.76 | 0.0716412 | 7938.76ms | 7351818 | 160 | 4.53428e+08 | 2.3498e+06 | 0.476849 | 0.829728 | 1(Win) | true |
| Jsonifier | 2969.71 | 0.150984 | 8274.11ms | 7351818 | 30 | 3.8119e+08 | 2.36092e+06 | 0.577457 | 0.833657 | 2(Loss) | true |
| simdjson (ondemand) | 2581.48 | 0.279169 | 9348.43ms | 7351818 | 40 | 2.29958e+09 | 2.71598e+06 | 1.22162 | 0.958991 | 3(Loss) | true |
| Glaze | 2286.66 | 0.132935 | 5098.34ms | 7351818 | 30 | 4.98409e+08 | 3.06615e+06 | 0.436486 | 1.08269 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7562.33 | 0.21915 | 7995.41ms | 10018896 | 320 | 2.45336e+09 | 1.26347e+06 | 0.388986 | 0.327358 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2986.89 | 0.200645 | 9978.93ms | 9930228 | 80 | 3.23763e+09 | 3.1706e+06 | 3.05594 | 0.828794 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7724.01 | 0.1762 | 7765.93ms | 10018896 | 40 | 1.90032e+08 | 1.23702e+06 | 0.865622 | 0.320498 | 1(Win) | true |
| Glaze | 3711.89 | 0.357258 | 7840.78ms | 9930228 | 40 | 3.32315e+09 | 2.55131e+06 | 0.0788964 | 0.666965 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1448.75 | 0.315529 | 5472.01ms | 650573 | 40 | 7.30368e+07 | 428254 | 0.433367 | 1.70878 | 1(Win) | true |
| Jsonifier (two-stage) | 1384.8 | 0.157079 | 5724.17ms | 650573 | 160 | 7.92456e+07 | 448032 | 2.00784 | 1.78768 | 2(Loss) | true |
| Glaze | 1255.22 | 0.311639 | 6099.93ms | 650573 | 30 | 7.1183e+07 | 494282 | 0.62691 | 1.97223 | 3(Loss) | true |
| simdjson (ondemand) | 1131.07 | 0.114463 | 7058.95ms | 650573 | 80 | 3.15378e+07 | 548538 | 0.0650675 | 2.18874 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1543.43 | 0.111861 | 5519.14ms | 650573 | 320 | 6.47027e+07 | 401983 | 0.208497 | 1.60395 | 1(Win) | true |
| Jsonifier (two-stage) | 1466.41 | 0.122175 | 5695.12ms | 650573 | 80 | 2.13764e+07 | 423098 | 0.373416 | 1.6882 | 2(Loss) | true |
| Glaze | 1409.37 | 0.262343 | 5917.05ms | 650573 | 30 | 4.00132e+07 | 440223 | 0.279032 | 1.75655 | 3(Loss) | true |
| simdjson (ondemand) | 1228.89 | 0.219003 | 6789.21ms | 650573 | 80 | 9.78045e+07 | 504874 | 0.0175409 | 2.01451 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1890.72 | 0.244516 | 8812.35ms | 657773 | 40 | 2.63253e+07 | 331779 | 0.00612141 | 1.30933 | 1(Win) | true |
| Glaze | 933.054 | 0.135888 | 8314.08ms | 642692 | 30 | 2.39043e+07 | 656895 | 0.0991564 | 2.65327 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1827.92 | 0.102106 | 8881.34ms | 657773 | 160 | 1.96454e+07 | 343177 | 1.20778 | 1.35432 | 1(Win) | true |
| Glaze | 953.31 | 0.480843 | 7997.26ms | 642692 | 30 | 2.86725e+08 | 642938 | 0.795415 | 2.59689 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2134.4 | 0.0639209 | 6018.42ms | 1066167 | 640 | 5.93425e+07 | 476376 | 0.297999 | 1.15985 | 1(Win) | true |
| Jsonifier | 1952.99 | 0.202473 | 6497.49ms | 1066167 | 40 | 4.44472e+07 | 520625 | 0.0664179 | 1.26761 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1736.63 | 0.223558 | 7437.46ms | 1066167 | 40 | 6.8529e+07 | 585488 | 0.856823 | 1.42553 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1733.05 | 0.14312 | 7511.86ms | 1066167 | 320 | 2.25621e+08 | 586696 | 0.262264 | 1.42839 | 3(Tie) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2269.14 | 0.0991455 | 6057.91ms | 1066167 | 160 | 3.15788e+07 | 448090 | 0.0897766 | 1.09098 | 1(Win) | true |
| Jsonifier | 2075.98 | 0.19981 | 6579.8ms | 1066167 | 30 | 2.87316e+07 | 489780 | 0.167637 | 1.19251 | 2(Loss) | true |
| Glaze | 1894.15 | 0.130499 | 7231.4ms | 1066167 | 640 | 3.1406e+08 | 536798 | 0.313405 | 1.307 | 3(Loss) | true |
| simdjson (ondemand) | 1874.51 | 0.146262 | 7246.1ms | 1066167 | 640 | 4.02826e+08 | 542421 | 0.33217 | 1.32068 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3193.83 | 0.0866438 | 9502.72ms | 1241040 | 640 | 6.59787e+07 | 370573 | 0.24403 | 0.775119 | 1(Win) | true |
| Glaze | 1714.86 | 0.108063 | 8728.12ms | 1225970 | 320 | 1.73701e+08 | 681790 | 0.0466119 | 1.44363 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3193.03 | 0.070423 | 9546.13ms | 1241040 | 1280 | 8.72176e+07 | 370666 | 0.284813 | 0.775311 | 1(Win) | true |
| Glaze | 1780.9 | 0.160724 | 8355.46ms | 1225970 | 80 | 8.90698e+07 | 656509 | 0.0158706 | 1.39012 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1335.66 | 0.347206 | 9287.48ms | 8588350 | 80 | 3.62651e+10 | 6.13214e+06 | 2.50375 | 1.85355 | -(Win) | false |
| Jsonifier (two-stage) | 1149.47 | 0.525218 | 10668.1ms | 8588350 | 30 | 4.20173e+10 | 7.12547e+06 | 0.0905365 | 2.15377 | 2(Loss) | true |
| Glaze | 1064.56 | 0.530296 | 5298.98ms | 8588350 | 30 | 4.99388e+10 | 7.69379e+06 | 0.208733 | 2.32556 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1020.42 | 0.22591 | 5659.16ms | 8588350 | 40 | 1.31519e+10 | 8.02655e+06 | 3.23547 | 2.42616 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2225.33 | 0.348412 | 8310.99ms | 8588350 | 30 | 4.93332e+09 | 3.68058e+06 | 0.365037 | 1.11252 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 1994.17 | 0.550241 | 9995.92ms | 8588350 | 80 | 4.08595e+10 | 4.10722e+06 | 2.63222 | 1.2415 | -(Loss) | false |
| simdjson (ondemand) | 1656.36 | 0.242985 | 5197.48ms | 8588350 | 40 | 5.77468e+09 | 4.94487e+06 | 1.00034 | 1.49465 | 3(Loss) | true |
| Glaze | 1573.09 | 0.201504 | 10541.1ms | 8588350 | 30 | 3.30218e+09 | 5.20663e+06 | 0.0967412 | 1.57381 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9137.01 | 0.31709 | 5687.78ms | 8588566 | 160 | 1.29276e+09 | 896431 | 0.367015 | 0.270918 | 1(Win) | true |
| Glaze | 2876.71 | 0.114568 | 8639.16ms | 8588562 | 160 | 1.70253e+09 | 2.84724e+06 | 1.29155 | 0.860509 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9136.19 | 0.187871 | 5657.83ms | 8588566 | 160 | 4.53889e+08 | 896511 | 0.178113 | 0.270954 | 1(Win) | true |
| Glaze | 4355.19 | 0.379862 | 5977.94ms | 8588562 | 160 | 8.16582e+09 | 1.88068e+06 | 0.33815 | 0.568428 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1497.23 | 0.332709 | 9928.07ms | 10377903 | 80 | 3.86955e+10 | 6.61029e+06 | 3.85759 | 1.6535 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 1360.76 | 0.150239 | 5295.1ms | 10377903 | 30 | 3.58216e+09 | 7.27323e+06 | 5.21377 | 1.81935 | -(Loss) | false |
| simdjson (ondemand) STATISTICAL TIE | 1217.03 | 0.683731 | 5768.01ms | 10377903 | 30 | 9.27485e+10 | 8.13219e+06 | 0.311469 | 2.03418 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1214.91 | 1.11259 | 5815.77ms | 10377903 | 30 | 2.46446e+11 | 8.14639e+06 | 1.84239 | 2.03775 | 3(Tie) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2441.64 | 0.250185 | 8885.65ms | 10377903 | 40 | 4.11375e+09 | 4.05348e+06 | 0.123125 | 1.01396 | 1(Win) | true |
| Jsonifier (two-stage) | 2184.39 | 0.168569 | 10463.1ms | 10377903 | 40 | 2.33332e+09 | 4.53086e+06 | 1.01056 | 1.13335 | 2(Loss) | true |
| simdjson (ondemand) | 1963.69 | 0.864112 | 5165.78ms | 10377903 | 30 | 5.69029e+10 | 5.04007e+06 | 1.12433 | 1.26076 | 3(Loss) | true |
| Glaze | 1680.39 | 0.628594 | 5535.43ms | 10377903 | 30 | 4.11209e+10 | 5.8898e+06 | 1.52757 | 1.47331 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3861.29 | 0.200326 | 8664.04ms | 11078530 | 40 | 1.2018e+09 | 2.73621e+06 | 0.754838 | 0.641124 | 1(Win) | true |
| Glaze | 3188.9 | 0.123425 | 10300.6ms | 11078526 | 160 | 2.6755e+09 | 3.31315e+06 | 2.09273 | 0.776284 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8349.87 | 0.165703 | 8060.32ms | 11078530 | 320 | 1.40675e+09 | 1.26533e+06 | 0.309302 | 0.296467 | 1(Win) | true |
| Glaze | 4268.19 | 0.0911977 | 7824.59ms | 11078526 | 160 | 8.15387e+08 | 2.47536e+06 | 0.930758 | 0.580029 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11535.8 | 0.124794 | 3851.03ms | 466906 | 1280 | 2.97004e+06 | 38599.5 | 0.264492 | 0.214462 | 1(Win) | true |
| Jsonifier (two-stage) | 10923.6 | 0.376931 | 3882ms | 466906 | 80 | 1.88859e+06 | 40762.6 | 0.245464 | 0.226476 | 2(Loss) | true |
| simdjson (ondemand) | 8632.55 | 0.174115 | 5096.92ms | 466906 | 2560 | 2.06488e+07 | 51581.1 | 0.153507 | 0.286634 | 3(Loss) | true |
| Glaze | 3574.67 | 0.552395 | 6487.35ms | 466906 | 80 | 3.78772e+07 | 124564 | 0.781503 | 0.692447 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11891.9 | 0.12283 | 3849.66ms | 466906 | 2560 | 5.4151e+06 | 37443.8 | 0.116936 | 0.208036 | 1(Win) | true |
| Jsonifier (two-stage) | 11517.3 | 0.173452 | 3838.91ms | 466906 | 320 | 1.43902e+06 | 38661.5 | 0.297016 | 0.214802 | 2(Loss) | true |
| simdjson (ondemand) | 9034.87 | 0.29812 | 5132.49ms | 466906 | 160 | 3.45396e+06 | 49284.2 | 0.419623 | 0.273867 | 3(Loss) | true |
| Glaze | 3600.07 | 0.0755521 | 6467.26ms | 466906 | 640 | 5.5887e+06 | 123685 | 0.20677 | 0.687559 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12560.9 | 0.238091 | 4892.04ms | 631514 | 160 | 2.08512e+06 | 47947.1 | 0.0576736 | 0.196951 | 1(Win) | true |
| Jsonifier (two-stage) | 12355.3 | 0.107068 | 4885.29ms | 631514 | 2560 | 6.97307e+06 | 48745.2 | 0.130838 | 0.200214 | 2(Loss) | true |
| simdjson (ondemand) | 9800.16 | 0.226919 | 6148.3ms | 631514 | 320 | 6.22287e+06 | 61454 | 0.00614318 | 0.252468 | 3(Loss) | true |
| Glaze | 4136.01 | 0.362066 | 7492.77ms | 631514 | 30 | 8.33872e+06 | 145614 | 0.301077 | 0.598453 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12814.4 | 0.23593 | 4886ms | 631514 | 320 | 3.93449e+06 | 46998.7 | 0.172499 | 0.193081 | 1(Win) | true |
| Jsonifier (two-stage) | 12636.9 | 0.0532658 | 4865.92ms | 631514 | 4890 | 3.15133e+06 | 47658.9 | 0.819674 | 0.195796 | 2(Loss) | true |
| simdjson (ondemand) | 10251.8 | 0.364212 | 5885.83ms | 631514 | 40 | 1.83119e+06 | 58746.6 | 0.0415232 | 0.241375 | 3(Loss) | true |
| Glaze | 4167.82 | 0.210978 | 7463.29ms | 631514 | 160 | 1.4871e+07 | 144502 | 0.123706 | 0.593913 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1863.71 | 0.353447 | 5898.66ms | 466906 | 160 | 1.14096e+08 | 238919 | 0.430616 | 1.32817 | 1(Win) | true |
| Jsonifier (two-stage) | 1819.61 | 0.382814 | 6096.79ms | 466906 | 40 | 3.51023e+07 | 244709 | 0.286227 | 1.36035 | 2(Loss) | true |
| simdjson (ondemand) | 1689.98 | 0.0769137 | 6707.27ms | 466906 | 1280 | 5.25672e+07 | 263481 | 0.150102 | 1.46472 | 3(Loss) | true |
| Glaze | 1648.12 | 0.133534 | 7008.17ms | 466906 | 320 | 4.16499e+07 | 270172 | 0.0397612 | 1.50194 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2438.17 | 0.185115 | 5457.61ms | 466906 | 1280 | 1.46294e+08 | 182627 | 0.203135 | 1.01524 | 1(Win) | true |
| Jsonifier (two-stage) | 2252.05 | 0.164135 | 5735.46ms | 466906 | 160 | 1.68509e+07 | 197720 | 0.235705 | 1.09893 | 2(Loss) | true |
| simdjson (ondemand) | 2119.91 | 0.350948 | 6100.19ms | 466906 | 80 | 4.34709e+07 | 210045 | 0.170874 | 1.16771 | 3(Loss) | true |
| Glaze | 2003.37 | 0.176273 | 6540.6ms | 466906 | 160 | 2.45599e+07 | 222264 | 0.283132 | 1.23565 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18188.1 | 0.277085 | 2530.83ms | 475954 | 320 | 1.53014e+06 | 24956.2 | 0.037179 | 0.135968 | 1(Win) | true |
| Glaze | 5810.51 | 0.317024 | 8178.59ms | 475954 | 160 | 9.81309e+06 | 78118 | 0.0503178 | 0.425879 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18020.3 | 0.940654 | 2576.9ms | 475954 | 80 | 4.49112e+06 | 25188.5 | 0.173295 | 0.137234 | 1(Win) | true |
| Glaze | 6256.67 | 0.58644 | 7135.74ms | 475954 | 30 | 5.43014e+06 | 72547.4 | 0.129036 | 0.395546 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2497.76 | 0.275328 | 6349.26ms | 631514 | 80 | 3.52578e+07 | 241120 | 1.66162 | 0.991013 | 1(Win) | true |
| Jsonifier | 2420.57 | 0.378181 | 6393.23ms | 631514 | 30 | 2.65613e+07 | 248808 | 0.138723 | 1.02262 | 2(Loss) | true |
| simdjson (ondemand) | 2249.37 | 0.111104 | 6813.15ms | 631514 | 160 | 1.41587e+07 | 267745 | 0.305145 | 1.10049 | 3(Loss) | true |
| Glaze | 1770.51 | 0.272194 | 8206.07ms | 631514 | 40 | 3.42915e+07 | 340162 | 0.0411469 | 1.39816 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3167.04 | 0.457813 | 5815.5ms | 631514 | 30 | 2.27382e+07 | 190165 | 0.382132 | 0.781599 | 1(Win) | true |
| Jsonifier | 3038.27 | 0.094855 | 5822.96ms | 631514 | 1280 | 4.52527e+07 | 198224 | 0.225923 | 0.814723 | 2(Loss) | true |
| simdjson (ondemand) | 2760.71 | 0.0509555 | 6274.27ms | 631514 | 1280 | 1.58167e+07 | 218153 | 0.255354 | 0.896668 | 3(Loss) | true |
| Glaze | 2237.81 | 0.119941 | 7755.96ms | 631514 | 640 | 6.66864e+07 | 269129 | 0.259819 | 1.10622 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9098.57 | 0.0936202 | 7510.61ms | 716365 | 4890 | 2.41641e+07 | 75086.4 | 0.290824 | 0.272002 | 1(Win) | true |
| Glaze | 4629.8 | 0.282082 | 7773.99ms | 716365 | 80 | 1.38607e+07 | 147561 | 0.594895 | 0.534592 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9185.49 | 0.0631969 | 7583.92ms | 716365 | 4890 | 1.08035e+07 | 74375.9 | 0.873717 | 0.269426 | 1(Win) | true |
| Glaze | 5397.18 | 0.0624134 | 6588.87ms | 716365 | 1280 | 7.98915e+06 | 126581 | 0.323745 | 0.458619 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1210.73 | 0.14691 | 5444.2ms | 532959 | 40 | 1.52144e+07 | 419804 | 0.27792 | 2.04465 | 1(Win) | true |
| Jsonifier (two-stage) | 1077.98 | 0.075003 | 6054.88ms | 532959 | 320 | 4.00197e+07 | 471501 | 0.146795 | 2.29648 | 2(Loss) | true |
| simdjson (ondemand) | 948.633 | 0.183329 | 6955.36ms | 532959 | 40 | 3.85936e+07 | 535792 | 0.128088 | 2.60965 | 3(Loss) | true |
| Glaze | 893.149 | 0.0577234 | 7351.27ms | 532959 | 640 | 6.90595e+07 | 569075 | 0.401786 | 2.77175 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1794.01 | 0.167814 | 5194.95ms | 532959 | 80 | 1.80837e+07 | 283315 | 0.22671 | 1.37989 | 1(Win) | true |
| Jsonifier (two-stage) | 1525.52 | 0.370586 | 6020.42ms | 532959 | 30 | 4.57353e+07 | 333177 | 0.368273 | 1.62274 | 2(Loss) | true |
| simdjson (ondemand) | 1363.49 | 0.221285 | 6308.69ms | 532959 | 40 | 2.72174e+07 | 372770 | 0.120994 | 1.8156 | 3(Loss) | true |
| Glaze | 1172.94 | 0.133965 | 7166.87ms | 532959 | 160 | 5.39186e+07 | 433329 | 0.19011 | 2.11059 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13242.2 | 0.0650899 | 4163.04ms | 565748 | 4890 | 3.43922e+06 | 40743.8 | 0.198854 | 0.186774 | 1(Win) | true |
| Glaze | 4010.59 | 0.274344 | 6979.48ms | 565748 | 80 | 1.08971e+07 | 134529 | 0.541669 | 0.617129 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13170.2 | 0.470717 | 4192.02ms | 565748 | 160 | 5.94979e+06 | 40966.6 | 0.392872 | 0.18782 | 1(Win) | true |
| Glaze | 4856.62 | 0.751488 | 5653.88ms | 565748 | 30 | 2.09095e+07 | 111094 | 0.659477 | 0.509605 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1401.23 | 0.0667081 | 6120.44ms | 704785 | 640 | 6.55284e+07 | 479674 | 1.60398 | 1.7667 | 1(Win) | true |
| Jsonifier (two-stage) | 1310.04 | 0.0731058 | 6801.81ms | 704785 | 160 | 2.25095e+07 | 513064 | 0.0928084 | 1.88969 | 2(Loss) | true |
| simdjson (ondemand) | 1147.27 | 0.269792 | 7333.35ms | 704785 | 160 | 3.99723e+08 | 585856 | 0.431444 | 2.15782 | 3(Loss) | true |
| Glaze | 1061.02 | 0.088231 | 8291.5ms | 704785 | 160 | 4.99841e+07 | 633483 | 0.673559 | 2.33324 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2025.73 | 0.100157 | 5807.62ms | 704785 | 160 | 1.767e+07 | 331799 | 0.579299 | 1.22205 | 1(Win) | true |
| Jsonifier (two-stage) | 1778.29 | 0.258947 | 6620.75ms | 704785 | 30 | 2.87375e+07 | 377967 | 0.27213 | 1.39209 | 2(Loss) | true |
| simdjson (ondemand) | 1744.43 | 0.408274 | 6679.06ms | 704785 | 30 | 7.42393e+07 | 385305 | 0.119175 | 1.41913 | 3(Loss) | true |
| Glaze | 1376.35 | 0.151133 | 8116.07ms | 704785 | 30 | 1.63414e+07 | 488345 | 0.289628 | 1.79868 | 4(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5323.73 | 0.253559 | 7455.73ms | 824646 | 320 | 4.48964e+07 | 147724 | 1.71012 | 0.464926 | 1(Win) | true |
| Glaze | 3786.25 | 0.116243 | 5406.85ms | 824646 | 1280 | 7.46211e+07 | 207710 | 0.360737 | 0.653756 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5482.15 | 0.272972 | 7323.11ms | 824646 | 320 | 4.90702e+07 | 143455 | 0.821517 | 0.451507 | 1(Win) | true |
| Glaze | 4122.87 | 0.203667 | 9573.19ms | 824646 | 160 | 2.41488e+07 | 190752 | 0.36507 | 0.600398 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3248.35 | 0.0696897 | 81.0031ms | 2632 | 320 | 92.797 | 772.722 | 0.0789231 | 0.73594 | 1(Win) | true |
| Jsonifier (two-stage) | 2887.41 | 0.141596 | 92.4231ms | 2632 | 640 | 969.704 | 869.317 | 0.647335 | 0.830987 | 2(Loss) | true |
| simdjson (ondemand) | 2096.94 | 0.0830748 | 122.067ms | 2632 | 160 | 158.22 | 1197.02 | 0.104012 | 1.15366 | 3(Loss) | true |
| Glaze | 2083.33 | 0.106192 | 123.672ms | 2632 | 30 | 49.1092 | 1204.83 | 0.135382 | 1.16198 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3726.39 | 0.0677143 | 75.7579ms | 2632 | 320 | 66.5743 | 673.594 | 0.0806586 | 0.638934 | 1(Win) | true |
| Jsonifier (two-stage) | 3346.65 | 0.132227 | 84.6184ms | 2632 | 80 | 78.6829 | 750.025 | 0.0865887 | 0.712585 | 2(Loss) | true |
| Glaze | 2474.76 | 0.109741 | 112.341ms | 2632 | 30 | 37.1678 | 1014.27 | 0.101776 | 0.97267 | 3(Loss) | true |
| simdjson (ondemand) | 2312.03 | 0.118261 | 122.763ms | 2632 | 160 | 263.749 | 1085.66 | 0.0558106 | 1.04284 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11969.8 | 0.339808 | 24.9557ms | 2632 | 160 | 81.2428 | 209.7 | 0.11936 | 0.181822 | 1(Win) | true |
| Glaze | 3928.45 | 0.077139 | 69.8551ms | 2632 | 320 | 77.737 | 638.947 | 0.0719474 | 0.604813 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14168.4 | 0.159581 | 20.2334ms | 2632 | 320 | 25.5764 | 177.159 | 0.234056 | 0.148801 | 1(Win) | true |
| Glaze | 4412.95 | 0.0692369 | 62.2904ms | 2632 | 320 | 49.6295 | 568.797 | 0.318189 | 0.535873 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3242.62 | 0.124087 | 101.311ms | 3370 | 80 | 121.006 | 991.138 | 0.165488 | 0.74257 | 1(Win) | true |
| Jsonifier (two-stage) | 3200.44 | 0.163623 | 104.496ms | 3370 | 30 | 80.9931 | 1004.2 | 0.0331829 | 0.753739 | 2(Loss) | true |
| simdjson (ondemand) | 2689.02 | 0.153753 | 122.549ms | 3370 | 80 | 270.154 | 1195.19 | 0.349489 | 0.900716 | 3(Loss) | true |
| Glaze | 2293.62 | 0.0648585 | 145.587ms | 3370 | 80 | 66.0753 | 1401.22 | 0.130413 | 1.05879 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3705.51 | 0.132902 | 95.6511ms | 3370 | 40 | 53.1481 | 867.325 | 0.116123 | 0.648234 | 1(Win) | true |
| Jsonifier (two-stage) | 3331.02 | 0.20532 | 101.162ms | 3370 | 30 | 117.73 | 964.833 | 0.179974 | 0.722117 | 2(Loss) | true |
| simdjson (ondemand) | 3041.79 | 0.144538 | 116.685ms | 3370 | 80 | 186.577 | 1056.58 | 0.19129 | 0.793375 | 3(Loss) | true |
| Glaze | 2728.17 | 0.0611615 | 129.917ms | 3370 | 80 | 41.5302 | 1178.04 | 0.0371242 | 0.887778 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12359.4 | 0.153901 | 31.6806ms | 3643 | 320 | 59.8897 | 281.1 | 0.0177904 | 0.182191 | 1(Win) | true |
| Glaze | 4608.7 | 0.220676 | 79.9453ms | 3682 | 80 | 226.157 | 761.913 | 0.0967023 | 0.519052 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15422 | 0.132493 | 25.409ms | 3643 | 320 | 28.5086 | 225.278 | 0.0291222 | 0.142444 | 1(Win) | true |
| Glaze | 4960.52 | 0.136402 | 74.4904ms | 3682 | 40 | 37.2917 | 707.875 | 0.024728 | 0.480669 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 949.512 | 0.0435532 | 512.336ms | 4953 | 80 | 375.549 | 4974.71 | 0.0208511 | 2.59322 | 1(Win) | true |
| Jsonifier (two-stage) | 899.272 | 0.0702613 | 528.996ms | 4953 | 80 | 1089.63 | 5252.64 | 0.126525 | 2.73837 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 752.946 | 0.153284 | 641.525ms | 4953 | 40 | 3698.81 | 6273.43 | 0.126486 | 3.27387 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 748.748 | 0.269102 | 640.886ms | 4953 | 640 | 184450 | 6308.59 | 0.119337 | 3.2931 | 3(Tie) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1144.37 | 0.0589385 | 523.464ms | 4953 | 30 | 177.551 | 4127.63 | 0.210409 | 2.14942 | 1(Win) | true |
| Jsonifier | 1124.21 | 0.0691768 | 539.128ms | 4953 | 40 | 337.926 | 4201.65 | 0.150903 | 2.1888 | 2(Loss) | true |
| Glaze | 865.361 | 0.098176 | 679.463ms | 4953 | 40 | 1148.72 | 5458.48 | 0.224679 | 2.84802 | 3(Loss) | true |
| simdjson (ondemand) | 802.203 | 0.0791885 | 693.829ms | 4953 | 40 | 869.666 | 5888.23 | 0.0623738 | 3.07072 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1755.01 | 0.351172 | 257.587ms | 4630 | 640 | 49960 | 2515.95 | 0.153445 | 1.39536 | 1(Win) | true |
| Glaze | 975.34 | 0.0428229 | 456.518ms | 4630 | 40 | 150.336 | 4527.15 | 0.0202523 | 2.52249 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1758.39 | 0.206458 | 254.937ms | 4630 | 2560 | 68807.6 | 2511.11 | 0.277476 | 1.39273 | 1(Win) | true |
| Glaze | 1013.8 | 0.166323 | 438.863ms | 4630 | 4890 | 256612 | 4355.43 | 0.0788618 | 2.42692 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2124.49 | 0.0641547 | 561.371ms | 11902 | 30 | 352.461 | 5342.77 | 0.0805475 | 1.15953 | 1(Win) | true |
| Jsonifier | 2010 | 0.0330824 | 576.998ms | 11902 | 80 | 279.209 | 5647.07 | 0.499197 | 1.22566 | 2(Loss) | true |
| simdjson (ondemand) | 1628.28 | 0.219408 | 702.714ms | 11902 | 4890 | 1.14392e+06 | 6970.92 | 0.167106 | 1.51427 | 3(Loss) | true |
| Glaze | 1435.15 | 0.109149 | 786.95ms | 11902 | 40 | 2980.9 | 7909.02 | 0.123957 | 1.71915 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2415.15 | 0.0362271 | 559.399ms | 11902 | 80 | 231.905 | 4699.76 | 0.0034575 | 1.01963 | 1(Win) | true |
| Jsonifier (two-stage) | 2334.62 | 0.0402176 | 571.832ms | 11902 | 40 | 152.933 | 4861.88 | 0.331928 | 1.05392 | 2(Loss) | true |
| simdjson (ondemand) | 1853.95 | 0.1058 | 713.541ms | 11902 | 4890 | 205175 | 6122.39 | 0.365811 | 1.32938 | 3(Loss) | true |
| Glaze | 1613.42 | 0.0601782 | 788.006ms | 11902 | 30 | 537.706 | 7035.13 | 0.270288 | 1.52872 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4925.61 | 0.0295979 | 293.532ms | 14795 | 320 | 230.029 | 2864.54 | 0.08698 | 0.497983 | 1(Win) | true |
| Glaze | 3111.16 | 0.0718755 | 482.995ms | 14795 | 30 | 318.764 | 4535.17 | 0.0528918 | 0.791148 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5135.32 | 0.039391 | 281.684ms | 14795 | 160 | 187.417 | 2747.56 | 0.00500469 | 0.477434 | 1(Win) | true |
| Glaze | 3538.76 | 0.160491 | 397.026ms | 14795 | 4890 | 200234 | 3987.16 | 0.223393 | 0.69487 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1919.34 | 0.0989224 | 162.378ms | 3223 | 30 | 75.2885 | 1601.43 | 0 | 1.26838 | 1(Win) | true |
| Jsonifier (two-stage) | 1634.91 | 0.175956 | 194.389ms | 3223 | 4890 | 53511.8 | 1880.04 | 0.274285 | 1.49158 | 2(Loss) | true |
| Glaze | 1389.55 | 0.1486 | 240.279ms | 3223 | 30 | 324.138 | 2212 | 0.150921 | 1.76021 | 3(Loss) | true |
| simdjson (ondemand) | 1300.37 | 0.609453 | 239.765ms | 3223 | 1280 | 265631 | 2363.71 | 0.146239 | 1.88182 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2409.73 | 0.228656 | 149.658ms | 3223 | 2560 | 21776.6 | 1275.53 | 0.494455 | 1.00602 | 1(Win) | true |
| Jsonifier (two-stage) | 1956.56 | 1.07049 | 198.901ms | 3223 | 320 | 90500.5 | 1570.97 | 0.323393 | 1.24409 | 2(Loss) | true |
| Glaze | 1542.89 | 0.062575 | 215.126ms | 3223 | 160 | 248.64 | 1992.16 | 0.0822647 | 1.58282 | 3(Loss) | true |
| simdjson (ondemand) | 1528.19 | 0.0956003 | 224.386ms | 3223 | 30 | 110.92 | 2011.33 | 0.0331565 | 1.59565 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9108.25 | 0.121172 | 37.9941ms | 3223 | 160 | 26.7533 | 337.462 | 0.0518307 | 0.249199 | 1(Win) | true |
| Glaze | 2977.46 | 0.126138 | 106.8ms | 3223 | 320 | 542.588 | 1032.32 | 0.149766 | 0.810715 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9777.54 | 0.138936 | 33.8875ms | 3223 | 160 | 30.5219 | 314.363 | 0.0397788 | 0.231291 | 1(Win) | true |
| Glaze | 3066.36 | 0.156406 | 103.502ms | 3223 | 640 | 1573.13 | 1002.39 | 0.150648 | 0.785877 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2801.71 | 0.091705 | 205.268ms | 5839 | 80 | 265.771 | 1987.54 | 0.162625 | 0.872185 | 1(Win) | true |
| Jsonifier (two-stage) | 2781.38 | 0.105968 | 205.227ms | 5839 | 30 | 135.03 | 2002.07 | 0.0964737 | 0.87765 | 2(Loss) | true |
| simdjson (ondemand) | 2359.21 | 0.0879116 | 236.837ms | 5839 | 40 | 172.225 | 2360.32 | 0.32836 | 1.03749 | 3(Loss) | true |
| Glaze | 1781.81 | 0.0479354 | 320.832ms | 5839 | 160 | 359.075 | 3125.19 | 0.0458181 | 1.37716 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3283.66 | 0.0854764 | 189.331ms | 5839 | 40 | 84.0455 | 1695.83 | 0.151089 | 0.742704 | 1(Win) | true |
| Jsonifier | 3243.7 | 0.0816933 | 194.419ms | 5839 | 80 | 157.347 | 1716.71 | 0.063388 | 0.752378 | 2(Loss) | true |
| simdjson (ondemand) | 2738.25 | 0.0963543 | 224.271ms | 5839 | 40 | 153.579 | 2033.6 | 0.0278574 | 0.892118 | 3(Loss) | true |
| Glaze | 2071.31 | 0.109513 | 286.188ms | 5839 | 30 | 260.041 | 2688.4 | 0.108992 | 1.18368 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10106.8 | 0.225536 | 66.757ms | 6938 | 30 | 65.4023 | 654.667 | 0.255232 | 0.234832 | 1(Win) | true |
| Glaze | 3932.36 | 0.14547 | 180.372ms | 6960 | 80 | 482.338 | 1687.94 | 0.335818 | 0.620271 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11861.2 | 0.301697 | 60.2987ms | 6938 | 30 | 84.9713 | 557.833 | 0 | 0.198727 | 1(Win) | true |
| Glaze | 4558.07 | 0.157008 | 153.038ms | 6960 | 40 | 209.102 | 1456.22 | 0.231152 | 0.5338 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2226.01 | 0.276405 | 212.655ms | 4857 | 1280 | 42343.4 | 2080.86 | 0.142129 | 1.09735 | 1(Win) | true |
| Jsonifier (two-stage) | 1960.6 | 0.0824471 | 240.913ms | 4857 | 160 | 607.055 | 2362.54 | 0.130857 | 1.248 | 2(Loss) | true |
| Glaze | 1715.32 | 0.109016 | 279.669ms | 4857 | 40 | 346.651 | 2700.38 | 0.144943 | 1.429 | 3(Loss) | true |
| simdjson (ondemand) | 1486.88 | 0.110565 | 318.139ms | 4857 | 40 | 474.551 | 3115.25 | 0.189213 | 1.65075 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2856.02 | 0.138571 | 186.567ms | 4857 | 30 | 151.523 | 1621.83 | 0.0226133 | 0.852007 | 1(Win) | true |
| Jsonifier (two-stage) | 2429.03 | 0.345469 | 216.032ms | 4857 | 30 | 1302 | 1906.93 | 0.101282 | 1.00423 | 2(Loss) | true |
| Glaze | 2259.12 | 0.0783231 | 237.313ms | 4857 | 40 | 103.156 | 2050.35 | 0.231132 | 1.08251 | 3(Loss) | true |
| simdjson (ondemand) | 1817.96 | 0.0328694 | 300.739ms | 4857 | 320 | 224.439 | 2547.9 | 0.680097 | 1.34805 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10229.7 | 0.229868 | 47.9092ms | 4857 | 80 | 86.6684 | 452.8 | 0.132333 | 0.229136 | 1(Win) | true |
| Glaze | 3761.65 | 0.197744 | 134.341ms | 4857 | 40 | 237.163 | 1231.38 | 0.179661 | 0.644343 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14340.5 | 0.141044 | 35.4164ms | 4857 | 160 | 33.2075 | 323 | 0.146843 | 0.158466 | 1(Win) | true |
| Glaze | 4064.85 | 0.0969493 | 116.025ms | 4857 | 40 | 48.8199 | 1139.53 | 0.138025 | 0.594045 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2703.77 | 0.0845482 | 246.97ms | 6701 | 40 | 159.738 | 2363.57 | 0.310356 | 0.905104 | 1(Win) | true |
| Jsonifier (two-stage) | 2477.41 | 0.14768 | 263.561ms | 6701 | 30 | 435.361 | 2579.53 | 0.118743 | 0.988629 | 2(Loss) | true |
| simdjson (ondemand) | 1907.39 | 0.115983 | 333.342ms | 6701 | 30 | 453.013 | 3350.43 | 0.0298558 | 1.28765 | 3(Loss) | true |
| Glaze | 1891.46 | 0.0669591 | 352.146ms | 6701 | 80 | 409.446 | 3378.65 | 0.014801 | 1.29844 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3325.9 | 0.193555 | 216.853ms | 6701 | 2560 | 35408.8 | 1921.46 | 0.224442 | 0.734419 | 1(Win) | true |
| Jsonifier (two-stage) | 3189.84 | 0.0449586 | 225.059ms | 6701 | 160 | 129.804 | 2003.41 | 0.00623974 | 0.765615 | 2(Loss) | true |
| Glaze | 2430.59 | 0.0807339 | 290.669ms | 6701 | 40 | 180.23 | 2629.22 | 0.0167955 | 1.00887 | 3(Loss) | true |
| simdjson (ondemand) | 2330.43 | 0.0479286 | 306.255ms | 6701 | 320 | 552.771 | 2742.22 | 0.074701 | 1.052 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12810.9 | 0.0717895 | 58.5971ms | 7376 | 320 | 49.7227 | 549.087 | 0.056945 | 0.184135 | 1(Win) | true |
| Glaze | 3435.67 | 0.166525 | 216.23ms | 7376 | 30 | 348.737 | 2047.43 | 0.261169 | 0.711786 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15823.4 | 0.141981 | 47.7244ms | 7376 | 80 | 31.8709 | 444.55 | 0.252426 | 0.147887 | 1(Win) | true |
| Glaze | 3766.27 | 0.0771327 | 191.92ms | 7376 | 80 | 166.03 | 1867.71 | 0.087751 | 0.648136 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2346.8 | 0.12514 | 73.8821ms | 1691 | 80 | 59.1589 | 687.175 | 0.524754 | 1.01604 | 1(Win) | true |
| Jsonifier (two-stage) | 2191.57 | 0.229862 | 79.6865ms | 1691 | 40 | 114.438 | 735.85 | 0.448703 | 1.08625 | 2(Loss) | true |
| Glaze | 1908.14 | 0.11142 | 85.2459ms | 1691 | 80 | 70.9392 | 845.15 | 0.222347 | 1.25874 | 3(Loss) | true |
| simdjson (ondemand) | 1553.73 | 0.216074 | 106.135ms | 1691 | 30 | 150.892 | 1037.93 | 0.160834 | 1.54983 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3118.87 | 0.328095 | 61.8522ms | 1691 | 30 | 86.3402 | 517.067 | 0.0901713 | 0.748275 | 1(Win) | true |
| Jsonifier (two-stage) | 2827.13 | 0.124783 | 65.8288ms | 1691 | 160 | 81.0635 | 570.425 | 0.537563 | 0.831524 | 2(Loss) | true |
| Glaze | 2400.69 | 0.187602 | 76.5148ms | 1691 | 40 | 63.5256 | 671.75 | 0.0124069 | 0.991189 | 3(Loss) | true |
| simdjson (ondemand) | 2140.41 | 0.0751201 | 85.5523ms | 1691 | 160 | 51.2539 | 753.438 | 0.0116121 | 1.11428 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12813.2 | 0.156348 | 18.1766ms | 1996 | 640 | 34.5284 | 148.561 | 0.0452051 | 0.156616 | 1(Win) | true |
| Glaze | 4487.31 | 0.474234 | 46.7165ms | 1996 | 4890 | 19789.9 | 424.204 | 2.00116 | 0.516703 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15203.9 | 0.452986 | 15.7576ms | 1996 | 80 | 25.7316 | 125.2 | 0.421095 | 0.12753 | 1(Win) | true |
| Glaze | 5275.5 | 0.12469 | 39.4296ms | 1996 | 40 | 8.09679 | 360.825 | 0.553514 | 0.435308 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2576.4 | 0.272388 | 81.5033ms | 2158 | 30 | 142.028 | 798.8 | 0.419041 | 0.930074 | 1(Win) | true |
| Jsonifier | 2481.72 | 0.182981 | 84.3933ms | 2158 | 40 | 92.1019 | 829.275 | 0.12577 | 0.967389 | 2(Loss) | true |
| simdjson (ondemand) | 2074.53 | 0.262584 | 102.12ms | 2158 | 4890 | 33182.6 | 992.048 | 0.264672 | 1.16198 | 3(Loss) | true |
| Glaze | 1932.01 | 0.0862212 | 109.936ms | 2158 | 160 | 134.968 | 1065.22 | 0.0258228 | 1.24845 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 3546.29 | 0.217545 | 66.5047ms | 2158 | 30 | 47.8161 | 580.333 | 0.114745 | 0.667006 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 3536.59 | 0.155087 | 66.5448ms | 2158 | 80 | 65.1589 | 581.925 | 0.331897 | 0.669949 | 1(Tie) | true |
| simdjson (ondemand) | 2760.73 | 0.153923 | 86.1238ms | 2158 | 30 | 39.4989 | 745.467 | 0.263123 | 0.865045 | 3(Loss) | true |
| Glaze | 2555.29 | 0.147166 | 90.3015ms | 2158 | 40 | 56.1949 | 805.4 | 0.144646 | 0.938832 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13376.9 | 0.384883 | 23.0679ms | 2866 | 40 | 24.7378 | 204.325 | 0.0285574 | 0.161889 | 1(Win) | true |
| Glaze | 4486.68 | 0.173032 | 63.6272ms | 2866 | 80 | 88.8884 | 609.188 | 0.0799606 | 0.52862 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15568.8 | 0.119992 | 20.3159ms | 2866 | 640 | 28.4004 | 175.558 | 0.26718 | 0.134887 | 1(Win) | true |
| Glaze | 5126.33 | 0.129002 | 56.8347ms | 2866 | 160 | 75.6925 | 533.175 | 0.0983699 | 0.45927 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2403.67 | 0.0735533 | 175.359ms | 4390 | 160 | 262.607 | 1741.77 | 0.209476 | 1.01436 | 1(Win) | true |
| Jsonifier (two-stage) | 2127.65 | 0.123468 | 230.124ms | 4390 | 40 | 236.102 | 1967.72 | 0.485924 | 1.14777 | 2(Loss) | true |
| Glaze | 1643.65 | 0.0764829 | 259.399ms | 4390 | 160 | 607.24 | 2547.16 | 0.133907 | 1.49115 | 3(Loss) | true |
| simdjson (ondemand) | 1398.57 | 0.0756017 | 308.786ms | 4390 | 40 | 204.872 | 2993.5 | 0.0423318 | 1.75379 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2736.42 | 0.102149 | 167.574ms | 4390 | 30 | 73.2747 | 1529.97 | 0.113164 | 0.889947 | 1(Win) | true |
| Jsonifier (two-stage) | 2300.63 | 0.0531867 | 206.534ms | 4390 | 160 | 149.886 | 1819.78 | 0.0419183 | 1.06001 | 2(Loss) | true |
| Glaze | 1827.86 | 0.118735 | 248.254ms | 4390 | 40 | 295.844 | 2290.45 | 0.0444069 | 1.33993 | 3(Loss) | true |
| simdjson (ondemand) | 1468.63 | 0.0689294 | 300.267ms | 4390 | 80 | 308.891 | 2850.71 | 0.0565328 | 1.6694 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11115.5 | 0.0403961 | 40.6266ms | 4390 | 1280 | 29.6321 | 376.649 | 0.104442 | 0.207168 | 1(Win) | true |
| Glaze | 2806.24 | 0.177464 | 153.698ms | 4390 | 80 | 560.775 | 1491.9 | 0.226735 | 0.866515 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12272.1 | 0.0868325 | 37.2298ms | 4390 | 160 | 14.0403 | 341.15 | 0.00366394 | 0.187066 | 1(Win) | true |
| Glaze | 3047.98 | 0.250871 | 141.746ms | 4390 | 40 | 474.969 | 1373.58 | 0.130268 | 0.796708 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3738.26 | 0.17822 | 242.45ms | 9378 | 4890 | 88900.5 | 2392.44 | 0.21816 | 0.654927 | 1(Win) | true |
| Jsonifier (two-stage) | 3441.93 | 0.302887 | 269.134ms | 9378 | 640 | 39642.2 | 2598.42 | 0.172344 | 0.712031 | 2(Loss) | true |
| simdjson (ondemand) | 2747.91 | 0.0925642 | 323.043ms | 9378 | 40 | 363.046 | 3254.68 | 0.146928 | 0.893618 | 3(Loss) | true |
| Glaze | 2553.87 | 0.0526087 | 378.088ms | 9378 | 30 | 101.826 | 3501.97 | 0.0380594 | 0.961666 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4228.97 | 0.0721253 | 239.25ms | 9378 | 30 | 69.7989 | 2114.83 | 0.153122 | 0.578396 | 1(Win) | true |
| Jsonifier (two-stage) | 3723.95 | 0.124379 | 267.502ms | 9378 | 30 | 267.689 | 2401.63 | 0.0805656 | 0.657891 | 2(Loss) | true |
| simdjson (ondemand) | 3085.72 | 0.0875268 | 313.486ms | 9378 | 30 | 193.068 | 2898.37 | 0.22939 | 0.795031 | 3(Loss) | true |
| Glaze | 2768.73 | 0.190932 | 341.435ms | 9378 | 30 | 1141.13 | 3230.2 | 0.309501 | 0.887346 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16121 | 0.238649 | 72.0701ms | 11521 | 80 | 211.643 | 681.55 | 0.0770897 | 0.147888 | 1(Win) | true |
| Glaze | 4735.71 | 0.301972 | 253.376ms | 11521 | 2560 | 125656 | 2320.09 | 0.0817412 | 0.51692 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18697.2 | 0.0716872 | 61.908ms | 11521 | 160 | 28.3943 | 587.644 | 0.00106358 | 0.126796 | 1(Win) | true |
| Glaze | 5795.42 | 0.0401703 | 197.936ms | 11521 | 320 | 185.597 | 1895.86 | 0.0474494 | 0.421254 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2744.25 | 0.0584164 | 162.881ms | 4669 | 320 | 287.489 | 1622.56 | 0.214669 | 0.887118 | 1(Win) | true |
| Jsonifier (two-stage) | 2691.04 | 0.0616877 | 169.834ms | 4669 | 160 | 166.696 | 1654.64 | 0.234018 | 0.905372 | 2(Loss) | true |
| simdjson (ondemand) | 1630.8 | 0.0961853 | 275.041ms | 4669 | 40 | 275.881 | 2730.38 | 0.192345 | 1.50377 | 3(Loss) | true |
| Glaze | 1618.17 | 0.0846115 | 279.561ms | 4669 | 40 | 216.831 | 2751.7 | 0.101652 | 1.51534 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3163.28 | 0.0978477 | 151.724ms | 4669 | 40 | 75.8814 | 1407.62 | 0.434419 | 0.768312 | 1(Win) | true |
| Jsonifier (two-stage) | 2816.89 | 0.0577127 | 161.949ms | 4669 | 160 | 133.159 | 1580.72 | 0.175639 | 0.863545 | 2(Loss) | true |
| simdjson (ondemand) | 1773.58 | 0.0761232 | 255.174ms | 4669 | 40 | 146.097 | 2510.57 | 0.00431527 | 1.3814 | 3(Loss) | true |
| Glaze | 1730.16 | 0.363769 | 258.655ms | 4669 | 1280 | 112186 | 2573.58 | 0.372599 | 1.41615 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16371.4 | 0.176145 | 29.8784ms | 4669 | 160 | 36.7229 | 271.981 | 0.0712873 | 0.137023 | 1(Win) | true |
| Glaze | 3831.16 | 0.223266 | 118.62ms | 4669 | 4890 | 32926.2 | 1162.23 | 0.0990421 | 0.632005 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16830.4 | 0.208861 | 29.2792ms | 4669 | 80 | 24.4264 | 264.562 | 0.0519996 | 0.132162 | 1(Win) | true |
| Glaze | 4263.36 | 0.160014 | 109.213ms | 4669 | 80 | 223.435 | 1044.41 | 0.080253 | 0.566647 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3994.77 | 0.199247 | 195.492ms | 7932 | 4890 | 69610.7 | 1893.61 | 0.0387049 | 0.611336 | 1(Win) | true |
| Jsonifier (two-stage) | 3849.3 | 0.0564479 | 199.842ms | 7932 | 160 | 196.887 | 1965.17 | 0.81824 | 0.634499 | 2(Loss) | true |
| simdjson (ondemand) | 2651.78 | 0.0769582 | 298.912ms | 7932 | 30 | 144.585 | 2852.63 | 0.0222066 | 0.925109 | 3(Loss) | true |
| Glaze | 2007.03 | 0.0571245 | 382.761ms | 7932 | 30 | 139.068 | 3769.03 | 0.239099 | 1.22492 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4128.75 | 0.0721406 | 187.755ms | 7932 | 80 | 139.758 | 1832.16 | 0.00750423 | 0.590657 | 1(Win) | true |
| Jsonifier (two-stage) | 4076.75 | 0.226165 | 207.502ms | 7932 | 2560 | 45084.6 | 1855.53 | 0.1572 | 0.598281 | 2(Loss) | true |
| simdjson (ondemand) | 2828.18 | 0.030286 | 273.69ms | 7932 | 160 | 104.991 | 2674.7 | 0.0415762 | 0.866753 | 3(Loss) | true |
| Glaze | 2102.3 | 0.0725907 | 352.718ms | 7932 | 40 | 272.897 | 3598.22 | 0.0869239 | 1.16887 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16735.7 | 0.144541 | 55.6626ms | 9249 | 80 | 46.4278 | 527.05 | 0.0427087 | 0.140302 | 1(Win) | true |
| Glaze | 4045.51 | 0.0932369 | 224.717ms | 9249 | 40 | 165.302 | 2180.32 | 0.0126112 | 0.605138 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19960.1 | 0.0489828 | 47.0412ms | 9249 | 640 | 29.9868 | 441.908 | 0.290856 | 0.116635 | 1(Win) | true |
| Glaze | 4227.66 | 0.111158 | 212.786ms | 9249 | 80 | 430.291 | 2086.39 | 0.0365331 | 0.578022 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1078.61 | 0.0632588 | 419.893ms | 4604 | 40 | 265.241 | 4070.7 | 0.11231 | 2.28075 | 1(Win) | true |
| Jsonifier (two-stage) | 920.856 | 0.254821 | 487.079ms | 4604 | 1280 | 188959 | 4768.08 | 0.182303 | 2.67022 | 2(Loss) | true |
| Glaze | 653.973 | 0.086802 | 696.236ms | 4604 | 80 | 2717.07 | 6713.91 | 0.119484 | 3.77073 | 3(Loss) | true |
| simdjson (ondemand) | 587.725 | 0.0902491 | 727.658ms | 4604 | 30 | 1363.73 | 7470.7 | 0.147025 | 4.19685 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1292.59 | 0.239926 | 407.37ms | 4604 | 2560 | 170036 | 3396.83 | 0.638418 | 1.90015 | 1(Win) | true |
| Jsonifier (two-stage) | 1131.02 | 0.324905 | 463.725ms | 4604 | 1280 | 203635 | 3882.09 | 0.0418213 | 2.17383 | 2(Loss) | true |
| Glaze | 724.729 | 0.113262 | 696.429ms | 4604 | 40 | 1883.43 | 6058.43 | 0.315568 | 3.40213 | 3(Loss) | true |
| simdjson (ondemand) | 654.601 | 0.131234 | 740.995ms | 4604 | 40 | 3099.33 | 6707.48 | 0.156669 | 3.76669 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2642.3 | 0.134584 | 181.247ms | 4918 | 30 | 171.206 | 1775.03 | 0.245401 | 0.922523 | 1(Win) | true |
| Glaze | 851.665 | 0.408587 | 527.607ms | 4604 | 640 | 283977 | 5155.45 | 0.237291 | 2.89251 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2920 | 0.0825849 | 169.112ms | 4918 | 40 | 70.384 | 1606.22 | 0.153285 | 0.835004 | 1(Win) | true |
| Glaze | 826.412 | 0.435233 | 523.21ms | 4604 | 320 | 171108 | 5312.98 | 0.61732 | 2.98046 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3300.13 | 0.0613269 | 532.442ms | 18245 | 40 | 418.203 | 5272.45 | 0.205994 | 0.746013 | 1(Win) | true |
| Jsonifier | 2874 | 0.0761146 | 619.514ms | 18245 | 40 | 849.395 | 6054.2 | 0.309833 | 0.857691 | 2(Loss) | true |
| simdjson (ondemand) | 2249.5 | 0.111563 | 794.036ms | 18245 | 4890 | 364139 | 7734.94 | 0.0884722 | 1.09688 | 3(Loss) | true |
| Glaze | 1869.08 | 0.316102 | 954.254ms | 18245 | 320 | 277101 | 9309.28 | 0.0992981 | 1.32075 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3779.65 | 0.0822872 | 553.624ms | 18245 | 40 | 573.997 | 4603.55 | 0.0821155 | 0.650993 | 1(Win) | true |
| Jsonifier | 3296.99 | 0.18863 | 599.114ms | 18245 | 4890 | 484599 | 5277.48 | 0.226257 | 0.747225 | 2(Loss) | true |
| simdjson (ondemand) | 2392.78 | 0.597876 | 833.116ms | 18245 | 320 | 604859 | 7271.78 | 0.181195 | 1.03084 | 3(Loss) | true |
| Glaze | 2000.62 | 0.0694234 | 957.507ms | 18245 | 30 | 1093.68 | 8697.2 | 0.0744088 | 1.2338 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9396.88 | 0.0569136 | 263.062ms | 24893 | 40 | 82.6949 | 2526.35 | 0.019128 | 0.260646 | 1(Win) | true |
| Glaze | 3601.22 | 0.0540315 | 652.653ms | 24579 | 80 | 989.494 | 6509 | 0.0130571 | 0.684638 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9412.72 | 0.0682619 | 256.718ms | 24893 | 30 | 88.9207 | 2522.1 | 0.147806 | 0.260277 | 1(Win) | true |
| Glaze | 4152.81 | 0.0627742 | 561.599ms | 24579 | 80 | 1004.38 | 5644.46 | 0.448234 | 0.593284 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1224.76 | 0.164414 | 97.993ms | 1219 | 80 | 194.838 | 949.188 | 0.3449 | 1.96697 | 1(Win) | true |
| Jsonifier (two-stage) | 1196.97 | 0.153273 | 104.832ms | 1219 | 40 | 88.6404 | 971.225 | 0.0248765 | 2.00972 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 878.786 | 0.115157 | 135.141ms | 1219 | 160 | 371.313 | 1322.88 | 0.132936 | 2.7608 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 876.553 | 0.104169 | 136.068ms | 1219 | 40 | 76.3462 | 1326.25 | 0.069165 | 2.76891 | 3(Tie) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1484.11 | 0.0514419 | 86.8266ms | 1219 | 160 | 25.9795 | 783.319 | 0.0375148 | 1.61471 | 1(Win) | true |
| Jsonifier | 1430.75 | 0.203364 | 102.57ms | 1219 | 30 | 81.9126 | 812.533 | 0.741103 | 1.67276 | 2(Loss) | true |
| simdjson (ondemand) | 1149.31 | 0.254547 | 118.698ms | 1219 | 30 | 198.879 | 1011.5 | 0.207182 | 2.09727 | 3(Loss) | true |
| Glaze | 1083.55 | 0.402315 | 120.068ms | 1219 | 1280 | 23848.1 | 1072.89 | 0.14928 | 2.22708 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1824.75 | 0.0609083 | 67.9768ms | 1251 | 160 | 25.3734 | 653.812 | 0.0286862 | 1.30016 | 1(Win) | true |
| Glaze | 761.727 | 0.106096 | 146.95ms | 1181 | 80 | 196.876 | 1478.6 | 0.22942 | 3.18994 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1886.89 | 0.07342 | 67.5906ms | 1251 | 160 | 34.4801 | 632.281 | 0.0938179 | 1.25896 | 1(Win) | true |
| Glaze | 844.437 | 0.0650683 | 143.249ms | 1181 | 40 | 30.1276 | 1333.78 | 0.033125 | 2.87398 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1946.05 | 0.324882 | 110.758ms | 2157 | 40 | 471.741 | 1057.05 | 0.134201 | 1.23822 | 1(Win) | true |
| Jsonifier | 1734.94 | 0.338728 | 123.1ms | 2157 | 2560 | 41292.5 | 1185.67 | 0.0387588 | 1.39171 | 2(Loss) | true |
| simdjson (ondemand) | 1393.21 | 0.11905 | 150.315ms | 2157 | 40 | 123.59 | 1476.5 | 0.0406532 | 1.74237 | 3(Loss) | true |
| Glaze | 1304.92 | 0.113586 | 160.146ms | 2157 | 40 | 128.246 | 1576.4 | 0.107724 | 1.86441 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2417.17 | 0.125199 | 95.0257ms | 2157 | 40 | 45.4096 | 851.025 | 0.0714314 | 0.99351 | 1(Win) | true |
| Jsonifier | 2032.17 | 0.0366855 | 110.814ms | 2157 | 320 | 44.1285 | 1012.26 | 0.107549 | 1.18589 | 2(Loss) | true |
| simdjson (ondemand) | 1889.09 | 0.16661 | 122.915ms | 2157 | 40 | 131.661 | 1088.92 | 0.00688705 | 1.27822 | 3(Loss) | true |
| Glaze | 1755.67 | 0.0643929 | 136.787ms | 2157 | 80 | 45.5386 | 1171.67 | 0.132114 | 1.3789 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3362.59 | 0.142165 | 76.9877ms | 2566 | 80 | 85.6329 | 727.75 | 0.085955 | 0.708973 | 1(Win) | true |
| Glaze | 1498.66 | 0.0968439 | 160.705ms | 2507 | 30 | 71.6092 | 1595.33 | 0.0773686 | 1.62404 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3462.59 | 0.130132 | 75.3885ms | 2566 | 30 | 25.3747 | 706.733 | 0.0424669 | 0.68662 | 1(Win) | true |
| Glaze | 1606.83 | 0.0322539 | 152.811ms | 2507 | 160 | 36.8514 | 1487.94 | 0.0117626 | 1.51263 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3684.1 | 0.31554 | 94.3086ms | 3450 | 160 | 1270.59 | 893.075 | 0.221636 | 0.652741 | 1(Win) | true |
| Jsonifier (two-stage) | 3346.45 | 0.118367 | 103.889ms | 3450 | 320 | 433.392 | 983.184 | 0.338374 | 0.720141 | 2(Loss) | true |
| simdjson (ondemand) | 2254.74 | 0.245381 | 147.209ms | 3450 | 40 | 512.846 | 1459.22 | 0.025692 | 1.07617 | 3(Loss) | true |
| Glaze | 1924.38 | 0.271793 | 174.652ms | 3450 | 4890 | 105595 | 1709.73 | 0.0149638 | 1.26624 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4370.61 | 0.113722 | 88.2692ms | 3450 | 640 | 469.055 | 752.795 | 0.195346 | 0.547196 | 1(Win) | true |
| Jsonifier (two-stage) | 3815.06 | 0.184265 | 98.7857ms | 3450 | 160 | 404.056 | 862.419 | 0.057219 | 0.629784 | 2(Loss) | true |
| simdjson (ondemand) | 2752.51 | 0.154989 | 131.903ms | 3450 | 80 | 274.581 | 1195.34 | 0.00313709 | 0.879076 | 3(Loss) | true |
| Glaze | 2260.98 | 0.100828 | 155.874ms | 3450 | 40 | 86.1128 | 1455.2 | 0.0480802 | 1.07538 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13514.1 | 0.305134 | 29.8718ms | 3450 | 80 | 44.1505 | 243.463 | 0.158909 | 0.164605 | 1(Win) | true |
| Glaze | 5445.68 | 0.331552 | 62.9196ms | 3450 | 2560 | 10272.5 | 604.181 | 0.0260622 | 0.435098 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18050.6 | 0.417627 | 21.0768ms | 3450 | 40 | 23.1788 | 182.275 | 0.00457206 | 0.117913 | 1(Win) | true |
| Glaze | 6246.92 | 0.106034 | 55.6295ms | 3450 | 160 | 49.9017 | 526.688 | 0.307099 | 0.376353 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3621.59 | 0.130262 | 118.019ms | 4321 | 80 | 175.749 | 1137.85 | 0.079034 | 0.667354 | 1(Win) | true |
| Jsonifier | 3499.57 | 0.10551 | 121.129ms | 4321 | 40 | 61.7429 | 1177.53 | 0.218202 | 0.691183 | 2(Loss) | true |
| simdjson (ondemand) | 2645.6 | 0.0892622 | 159.974ms | 4321 | 160 | 309.295 | 1557.61 | 0.000802504 | 0.91825 | 3(Loss) | true |
| Glaze | 2095.82 | 0.0825189 | 202.857ms | 4321 | 80 | 210.6 | 1966.21 | 0.138146 | 1.16556 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4168.85 | 0.27466 | 111.502ms | 4321 | 2560 | 18869.7 | 988.479 | 0.0419898 | 0.578149 | 1(Win) | true |
| Jsonifier (two-stage) | 3831.5 | 0.192614 | 119.562ms | 4321 | 80 | 343.316 | 1075.51 | 0.172874 | 0.627135 | 2(Loss) | true |
| simdjson (ondemand) | 3240.12 | 0.151367 | 140.644ms | 4321 | 80 | 296.483 | 1271.81 | 0.0501505 | 0.747009 | 3(Loss) | true |
| Glaze | 2466.08 | 0.141326 | 186.387ms | 4321 | 40 | 223.077 | 1671 | 0.42872 | 0.987838 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17585.2 | 0.134832 | 27.8354ms | 4654 | 160 | 18.5295 | 252.394 | 0.650516 | 0.126156 | 1(Win) | true |
| Glaze | 4814.96 | 0.0961071 | 105.96ms | 4654 | 160 | 125.574 | 921.794 | 0.0372775 | 0.499692 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18521.6 | 0.202551 | 27.4611ms | 4654 | 30 | 7.06782 | 239.633 | 0.180505 | 0.120069 | 1(Win) | true |
| Glaze | 4955.76 | 0.570726 | 92.4717ms | 4654 | 2560 | 66884.8 | 895.604 | 0.462978 | 0.484374 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8705.62 | 0.126165 | 34.9124ms | 2889 | 160 | 25.5091 | 316.481 | 0.398525 | 0.259999 | 1(Win) | true |
| Jsonifier (two-stage) | 8563.39 | 0.104122 | 36.0773ms | 2889 | 160 | 17.9558 | 321.738 | 0.0349542 | 0.263945 | 2(Loss) | true |
| simdjson (ondemand) | 7671.88 | 0.0610406 | 39.1562ms | 2889 | 1280 | 61.509 | 359.125 | 0.0660893 | 0.298871 | 3(Loss) | true |
| Glaze | 3426.37 | 0.0657598 | 82.6418ms | 2889 | 160 | 44.7371 | 804.106 | 0.169931 | 0.69923 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8999.03 | 0.133025 | 33.9919ms | 2889 | 160 | 26.5395 | 306.163 | 0.224051 | 0.252315 | 1(Win) | true |
| Jsonifier (two-stage) | 8512.63 | 0.114538 | 36.0694ms | 2889 | 160 | 21.988 | 323.656 | 0.0250975 | 0.267123 | 2(Loss) | true |
| simdjson (ondemand) | 7647.93 | 0.108306 | 39.0282ms | 2889 | 320 | 48.7147 | 360.25 | 0.0468205 | 0.299321 | 3(Loss) | true |
| Glaze | 3491.83 | 0.0641356 | 81.5637ms | 2889 | 160 | 40.9739 | 789.031 | 0.523993 | 0.684679 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9989.08 | 0.109416 | 39.0135ms | 3808 | 160 | 25.3176 | 363.556 | 0.211007 | 0.230244 | 1(Win) | true |
| Jsonifier (two-stage) | 9624.89 | 0.105018 | 41.2144ms | 3808 | 160 | 25.1219 | 377.312 | 0.00331279 | 0.238404 | 2(Loss) | true |
| simdjson (ondemand) | 8449.74 | 0.112229 | 45.8667ms | 3808 | 160 | 37.225 | 429.788 | 0.0029085 | 0.274486 | 3(Loss) | true |
| Glaze | 3994.77 | 0.0281304 | 96.9502ms | 3808 | 640 | 41.8546 | 909.087 | 0.0815355 | 0.601782 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9865.78 | 0.194495 | 40.2701ms | 3808 | 40 | 20.5026 | 368.1 | 0.315942 | 0.232451 | 1(Win) | true |
| Jsonifier (two-stage) | 9676.18 | 0.113967 | 41.3392ms | 3808 | 160 | 29.2728 | 375.312 | 0.130061 | 0.236898 | 2(Loss) | true |
| simdjson (ondemand) | 8942.6 | 0.215575 | 43.4068ms | 3808 | 40 | 30.6564 | 406.1 | 0.0328434 | 0.258581 | 3(Loss) | true |
| Glaze | 3983.73 | 0.0470591 | 94.7391ms | 3808 | 320 | 58.8915 | 911.606 | 0.246209 | 0.602761 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2661.22 | 0.147593 | 106.992ms | 2889 | 40 | 93.3949 | 1035.3 | 0.0418733 | 0.906464 | 1(Win) | true |
| Jsonifier (two-stage) | 2324.25 | 0.182265 | 121.098ms | 2889 | 30 | 140.041 | 1185.4 | 0.232852 | 1.04094 | 2(Loss) | true |
| Glaze | 2166.1 | 0.051809 | 131.598ms | 2889 | 160 | 69.4818 | 1271.95 | 0.16287 | 1.11858 | 3(Loss) | true |
| simdjson (ondemand) | 2081.73 | 0.0840467 | 135.05ms | 2889 | 80 | 98.9873 | 1323.5 | 0.0756144 | 1.16584 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2892.71 | 0.106127 | 101.701ms | 2889 | 40 | 40.8692 | 952.45 | 0.533038 | 0.831542 | 1(Win) | true |
| Jsonifier (two-stage) | 2546.95 | 0.0918413 | 114.964ms | 2889 | 160 | 157.925 | 1081.75 | 0.0277252 | 0.947242 | 2(Loss) | true |
| simdjson (ondemand) | 2236.36 | 0.080207 | 133.171ms | 2889 | 80 | 78.1138 | 1231.99 | 0.167133 | 1.08207 | 3(Loss) | true |
| Glaze | 2200.17 | 0.281766 | 134.092ms | 2889 | 2560 | 31871.4 | 1252.25 | 0.48158 | 1.10089 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12075.8 | 0.512247 | 26.363ms | 2963 | 30 | 43.1034 | 234 | 0.014243 | 0.184205 | 1(Win) | true |
| Glaze | 5259.45 | 0.0973503 | 57.6654ms | 2963 | 160 | 43.7701 | 537.269 | 0.166074 | 0.447051 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13172.3 | 0.077341 | 24.4811ms | 2963 | 1280 | 35.2349 | 214.522 | 0.0240418 | 0.164503 | 1(Win) | true |
| Glaze | 5614.42 | 0.169581 | 54.6361ms | 2963 | 40 | 29.1385 | 503.3 | 0.415512 | 0.4196 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3159.79 | 0.0391705 | 123.877ms | 3808 | 320 | 64.855 | 1149.31 | 0.325221 | 0.76572 | 1(Win) | true |
| Jsonifier | 3071.02 | 0.0788436 | 121.542ms | 3808 | 80 | 69.5429 | 1182.54 | 0.0433202 | 0.787566 | 2(Loss) | true |
| simdjson (ondemand) | 2686.01 | 0.096878 | 139.744ms | 3808 | 80 | 137.252 | 1352.04 | 0.366528 | 0.903601 | 3(Loss) | true |
| Glaze | 2235.12 | 0.264799 | 165.318ms | 3808 | 2560 | 47387.5 | 1624.79 | 0.00242815 | 1.08908 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3510.57 | 0.100138 | 111.92ms | 3808 | 80 | 85.8475 | 1034.47 | 0.0096658 | 0.685658 | 1(Win) | true |
| Jsonifier | 3493.34 | 0.134762 | 115.954ms | 3808 | 40 | 78.5071 | 1039.58 | 0.484221 | 0.690763 | 2(Loss) | true |
| simdjson (ondemand) | 2976.62 | 0.0851837 | 129.784ms | 3808 | 320 | 345.629 | 1220.04 | 0.0763879 | 0.813028 | 3(Loss) | true |
| Glaze | 2377.93 | 0.0397942 | 164.318ms | 3808 | 160 | 59.0956 | 1527.21 | 0.22743 | 1.02315 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10462.1 | 0.188002 | 42.248ms | 4300 | 160 | 86.8858 | 391.969 | 0.0271141 | 0.22052 | 1(Win) | true |
| Glaze | 4046.04 | 0.159144 | 105.385ms | 4300 | 30 | 78.0506 | 1013.53 | 0.0296082 | 0.597155 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12979.3 | 0.374315 | 34.5258ms | 4300 | 40 | 55.9462 | 315.95 | 0.0685293 | 0.175465 | 1(Win) | true |
| Glaze | 4686.81 | 0.140616 | 93.4097ms | 4300 | 30 | 45.4126 | 874.967 | 0.0686211 | 0.512705 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4354.28 | 0.131237 | 102.838ms | 4557 | 640 | 1098.04 | 998.073 | 0.337565 | 0.552539 | 1(Win) | true |
| Jsonifier (two-stage) | 3176.23 | 0.152028 | 140.606ms | 4557 | 320 | 1384.63 | 1368.26 | 0.287403 | 0.763235 | 2(Loss) | true |
| simdjson (ondemand) | 2893.86 | 0.100291 | 154.494ms | 4557 | 80 | 181.475 | 1501.76 | 0.130851 | 0.83956 | 3(Loss) | true |
| Glaze | 2516.45 | 0.0543695 | 180.195ms | 4557 | 160 | 141.063 | 1726.99 | 0.123561 | 0.96878 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6013.47 | 0.176031 | 104.063ms | 4557 | 160 | 258.943 | 722.694 | 0.178698 | 0.396577 | 1(Win) | true |
| Jsonifier (two-stage) | 4312.9 | 0.239421 | 114.199ms | 4557 | 80 | 465.623 | 1007.65 | 0.0842836 | 0.558344 | 2(Loss) | true |
| simdjson (ondemand) | 3174.34 | 0.0651608 | 152.013ms | 4557 | 320 | 254.669 | 1369.07 | 0.27994 | 0.764226 | 3(Loss) | true |
| Glaze | 2839.48 | 0.0939276 | 168.213ms | 4557 | 40 | 82.666 | 1530.53 | 0.248208 | 0.856814 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20883.7 | 0.191541 | 24.4621ms | 4743 | 160 | 27.5383 | 216.594 | 0.0028855 | 0.104226 | 1(Win) | true |
| Glaze | 6300.38 | 0.142067 | 74.7363ms | 4743 | 80 | 83.2239 | 717.938 | 0.0784109 | 0.378294 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23279.3 | 0.101145 | 22.1417ms | 4743 | 640 | 24.7192 | 194.305 | 0.0361736 | 0.0914789 | 1(Win) | true |
| Glaze | 7581.48 | 0.0592992 | 63.1222ms | 4743 | 320 | 40.0541 | 596.622 | 0.0455898 | 0.311871 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4032.17 | 0.133664 | 130.68ms | 5312 | 40 | 112.804 | 1256.38 | 0.39047 | 0.600198 | 1(Win) | true |
| Jsonifier (two-stage) | 3386.81 | 0.396683 | 151.94ms | 5312 | 1280 | 45064.3 | 1495.78 | 0.171138 | 0.717112 | 2(Loss) | true |
| simdjson (ondemand) | 3199.69 | 0.323603 | 161.231ms | 5312 | 2560 | 67199.2 | 1583.25 | 0.517053 | 0.760019 | 3(Loss) | true |
| Glaze | 2481.63 | 0.241654 | 210.758ms | 5312 | 4890 | 118998 | 2041.37 | 0.0377403 | 0.984538 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5645.77 | 0.0789882 | 106.955ms | 5312 | 320 | 160.747 | 897.294 | 0.0683074 | 0.425561 | 1(Win) | true |
| Jsonifier (two-stage) | 4644.6 | 0.100208 | 125.154ms | 5312 | 160 | 191.137 | 1090.71 | 0.0286592 | 0.52015 | 2(Loss) | true |
| simdjson (ondemand) | 3602.49 | 0.142281 | 157.184ms | 5312 | 80 | 320.253 | 1406.22 | 0.096094 | 0.673598 | 3(Loss) | true |
| Glaze | 2761.22 | 0.0577506 | 200.927ms | 5312 | 30 | 33.6782 | 1834.67 | 0.0181653 | 0.882649 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 11814.8 | 10.2169 | 41.2057ms | 5865 | 2560 | 5.98903e+06 | 473.414 | 13.1458 | 0.197596 | -(Win) | false |
| Glaze | 5002.57 | 0.259936 | 115.254ms | 5865 | 2560 | 21623.3 | 1118.08 | 0.0164526 | 0.482969 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23637.8 | 0.231641 | 26.523ms | 5865 | 80 | 24.0348 | 236.625 | 0.0105641 | 0.0929561 | 1(Win) | true |
| Glaze | 6403.14 | 0.0980282 | 90.9724ms | 5865 | 160 | 117.32 | 873.525 | 0.110307 | 0.374749 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25714 | 0.0816111 | 1723.32ms | 466906 | 4890 | 976620 | 17316.5 | 0.0490471 | 0.0961156 | 1(Win) | true |
| simdjson (ondemand) | 20269.9 | 0.22842 | 2158.8ms | 466906 | 640 | 1.6114e+06 | 21967.3 | 0.269118 | 0.121977 | 2(Loss) | true |
| Glaze | 2847.1 | 0.0746869 | 8278.13ms | 466906 | 1280 | 1.74644e+07 | 156397 | 0.0274817 | 0.869428 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25492.4 | 0.145229 | 1727.82ms | 466906 | 4890 | 3.14666e+06 | 17467 | 0.660099 | 0.096962 | 1(Win) | true |
| simdjson (ondemand) | 24602.5 | 0.0276812 | 1872.22ms | 466906 | 30 | 752.993 | 18098.8 | 0.32127 | 0.100487 | 2(Loss) | true |
| Glaze | 2873.9 | 0.267915 | 8329.17ms | 466906 | 30 | 5.16929e+06 | 154938 | 0.142842 | 0.861319 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5981.39 | 0.116703 | 5652.24ms | 699405 | 1280 | 2.16784e+07 | 111513 | 0.178068 | 0.413796 | 1(Win) | true |
| Glaze | 3886.11 | 0.534093 | 8884.91ms | 699405 | 40 | 3.36141e+07 | 171638 | 0.6135 | 0.636974 | 2(Loss) | true |
| simdjson (ondemand) | 2663.76 | 0.0683506 | 7109.19ms | 767297 | 1280 | 4.51263e+07 | 274706 | 0.622629 | 0.929274 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6018 | 0.248185 | 5649.56ms | 699405 | 160 | 1.21066e+07 | 110835 | 1.81448 | 0.41128 | 1(Win) | true |
| Glaze | 3932.27 | 0.240799 | 8904.04ms | 699405 | 80 | 1.33466e+07 | 169623 | 0.00346344 | 0.629509 | 2(Loss) | true |
| simdjson (ondemand) | 2707.91 | 0.345903 | 7114.98ms | 767297 | 40 | 3.49482e+07 | 270227 | 0.255461 | 0.914146 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6267.07 | 0.112254 | 9609.13ms | 631514 | 640 | 7.44765e+06 | 96098.9 | 0.439382 | 0.394928 | 1(Win) | true |
| Glaze | 2505.03 | 0.0788821 | 6161.84ms | 631514 | 640 | 2.30186e+07 | 240420 | 0.0508357 | 0.988207 | 2(Loss) | true |
