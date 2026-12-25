# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

Latest results: (Dec 25, 2026)
#### Here are the commits we used:
----
| Jsonifier: [1e2a8f5](https://github.com/nihilai-collective/Jsonifier/commit/1e2a8f5)  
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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2870.94 | 0.360848 | 33.9089ms | 905 | 160 | 188.286 | 300.625 | 0.207469 | 0.785338 | 1(Win) | true |
| Glaze | 2739.92 | 0.634672 | 39.0931ms | 905 | 320 | 1279 | 315 | 0.787402 | 0.830894 | 2(Loss) | true |
| simdjson (ondemand) | 377.713 | 0.250228 | 233.41ms | 905 | 40 | 1307.69 | 2285 | 0.219298 | 6.46765 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 779.887 | 0.418559 | 121.752ms | 905 | 30 | 643.678 | 1106.67 | 0.302115 | 3.08552 | 1(Win) | true |
| Glaze | 83.5832 | 0.84311 | 1158.89ms | 905 | 1280 | 9.70147e+06 | 10325.9 | 0.175838 | 29.5098 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1928.15 | 0.295552 | 56.2735ms | 905 | 2560 | 4480.45 | 447.617 | 0.0786026 | 1.20262 | 1(Win) | true |
| Glaze | 537.532 | 0.138021 | 203.799ms | 905 | 160 | 785.77 | 1605.62 | 0.271739 | 4.5254 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 913.812 | 0.178585 | 193.588ms | 1811 | 80 | 911.392 | 1890 | 0.13245 | 2.66906 | 1(Win) | true |
| Glaze | 502.968 | 0.229504 | 353.584ms | 1811 | 4890 | 303699 | 3433.82 | 0.0194514 | 4.88262 | 2(Loss) | true |
| simdjson (ondemand) | 360.314 | 0.171316 | 488.418ms | 1811 | 30 | 2022.99 | 4793.33 | 0.27894 | 6.83665 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 476.867 | 0.0906925 | 418.836ms | 1997 | 160 | 2099.06 | 3993.75 | 0.062637 | 5.16228 | 1(Win) | true |
| Glaze | 129.33 | 0.402141 | 1348.15ms | 1798 | 4890 | 1.39011e+07 | 13258.4 | 0.75015 | 19.1016 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 848.336 | 0.226951 | 246.4ms | 1997 | 4890 | 126938 | 2244.97 | 0.242822 | 2.88424 | 1(Win) | true |
| Glaze | 372.223 | 0.100551 | 489.688ms | 1798 | 30 | 643.678 | 4606.67 | 0 | 6.61376 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1544.85 | 0.647625 | 85.6864ms | 1313 | 2560 | 70541.3 | 810.547 | 0.317064 | 1.5474 | 1(Win) | true |
| Glaze | 428.277 | 0.163756 | 301.155ms | 1313 | 80 | 1833.86 | 2923.75 | 0.214225 | 5.67795 | 2(Loss) | true |
| simdjson (ondemand) | 301.638 | 0.0954898 | 430.211ms | 1313 | 160 | 2514.15 | 4151.25 | 0.150784 | 8.12893 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 498.999 | 0.182115 | 252.471ms | 1313 | 320 | 6682.99 | 2509.38 | 0.0747757 | 4.90478 | 1(Win) | true |
| Glaze | 120.637 | 0.98998 | 1062.74ms | 1313 | 640 | 6.75774e+06 | 10379.7 | 0.476419 | 20.4629 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1477.49 | 0.943527 | 98.8178ms | 1313 | 40 | 2557.69 | 847.5 | 0.0984252 | 1.63111 | 1(Win) | true |
| Glaze | 718.093 | 0.320076 | 191.195ms | 1313 | 80 | 2492.09 | 1743.75 | 0.214592 | 3.39231 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 756.656 | 0.120331 | 553.526ms | 4215 | 40 | 1634.62 | 5312.5 | 0.265957 | 3.25569 | 1(Win) | true |
| Glaze | 648.778 | 0.280558 | 628.044ms | 4215 | 2560 | 773551 | 6195.86 | 0.00378263 | 3.79906 | 2(Loss) | true |
| simdjson (ondemand) | 498.315 | 0.181585 | 797.344ms | 4215 | 30 | 6436.78 | 8066.67 | 0.165563 | 4.95673 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1710.53 | 0.395096 | 240.347ms | 4215 | 30 | 2586.21 | 2350 | 0 | 1.42656 | 1(Win) | true |
| Glaze | 1177.08 | 0.19755 | 369.757ms | 4215 | 40 | 1820.51 | 3415 | 0.0487805 | 2.08339 | 2(Loss) | true |
| simdjson (ondemand) | 570.378 | 0.094362 | 727.385ms | 4215 | 80 | 3537.97 | 7047.5 | 0.142096 | 4.32553 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1072.87 | 0.461653 | 395.346ms | 4215 | 640 | 191476 | 3746.72 | 0.237144 | 2.29183 | 1(Win) | true |
| Glaze | 284.873 | 1.60004 | 1402.6ms | 4215 | 640 | 3.26238e+07 | 14110.6 | 0.302488 | 8.67433 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5056.27 | 0.244349 | 92.0791ms | 4215 | 160 | 603.774 | 795 | 0.473934 | 0.472596 | 1(Win) | true |
| Glaze | 1837.49 | 0.281759 | 234.131ms | 4215 | 4890 | 185785 | 2187.63 | 0.281617 | 1.32873 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1504.25 | 0.174028 | 81.1046ms | 1213 | 2560 | 4585.21 | 769.023 | 0.620899 | 1.58849 | 1(Win) | true |
| Glaze | 398.405 | 0.714954 | 293.667ms | 1213 | 640 | 275809 | 2903.59 | 0.0376547 | 6.10772 | 2(Loss) | true |
| simdjson (ondemand) | 315.367 | 0.121118 | 376.236ms | 1213 | 320 | 6316.22 | 3668.12 | 0.256235 | 7.78468 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 499.701 | 0.364375 | 247.058ms | 1213 | 40 | 2846.15 | 2315 | 0.21645 | 4.87632 | 1(Win) | true |
| Glaze | 116.849 | 0.472043 | 1070.41ms | 1213 | 30 | 65517.2 | 9900 | 0.270088 | 21.1336 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1547.47 | 0.513964 | 88.2134ms | 1213 | 4890 | 72185.6 | 747.546 | 1.20136 | 1.54185 | 1(Win) | true |
| Glaze | 663.965 | 0.248787 | 198.796ms | 1213 | 4890 | 91874.2 | 1742.27 | 0.770679 | 3.66748 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 804.363 | 0.511502 | 5849.32ms | 94653 | 2560 | 8.43529e+08 | 112223 | 0.384113 | 3.07716 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 715.647 | 0.379475 | 6546.1ms | 94653 | 2560 | 5.86513e+08 | 126135 | 0.565618 | 3.45872 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 708.581 | 1.62266 | 6652.03ms | 94653 | 320 | 1.3674e+09 | 127393 | 0.714338 | 3.49307 | 2(Tie) | true |
| Glaze | 686.484 | 0.899458 | 6862.86ms | 94653 | 640 | 8.95261e+08 | 131493 | 0.0852452 | 3.60555 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1359.24 | 0.147671 | 8648.26ms | 94653 | 2560 | 2.46211e+07 | 66410.9 | 0.697754 | 1.8207 | 1(Win) | true |
| Jsonifier (two-stage) | 1150.03 | 0.349515 | 9527.49ms | 94653 | 2560 | 1.92674e+08 | 78492.2 | 0.811662 | 2.15204 | 2(Loss) | true |
| simdjson (ondemand) | 1123.72 | 0.3683 | 5116.84ms | 94653 | 160 | 1.40049e+07 | 80330 | 0.0606504 | 2.20256 | 3(Loss) | true |
| Glaze | 1054.38 | 0.323647 | 5369.51ms | 94653 | 2560 | 1.96541e+08 | 85612.1 | 0.655131 | 2.34731 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10518.6 | 0.435555 | 886.391ms | 94653 | 2560 | 3.57667e+06 | 8581.76 | 0.13773 | 0.234492 | 1(Win) | true |
| Glaze | 4896.06 | 1.39886 | 1912.78ms | 94653 | 320 | 2.12851e+07 | 18436.9 | 0.27875 | 0.504803 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10740.8 | 0.164894 | 856.305ms | 94653 | 4890 | 939101 | 8404.19 | 0.157032 | 0.229732 | 1(Win) | true |
| Glaze | 5497.53 | 0.148485 | 1689.92ms | 94653 | 4890 | 2.90676e+06 | 16419.8 | 0.0532507 | 0.449579 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1057.08 | 0.385183 | 5900.41ms | 124597 | 1280 | 2.39961e+08 | 112408 | 0.336362 | 2.34155 | 1(Win) | true |
| Jsonifier (two-stage) | 991.262 | 0.356075 | 6207.58ms | 124597 | 1280 | 2.33201e+08 | 119872 | 0.153638 | 2.49696 | 2(Loss) | true |
| simdjson (ondemand) | 940.544 | 0.608468 | 6426.59ms | 124597 | 640 | 3.78192e+08 | 126336 | 0.162653 | 2.63164 | 3(Loss) | true |
| Glaze | 867.442 | 1.16922 | 6822.83ms | 124597 | 160 | 4.1044e+08 | 136983 | 0.299746 | 2.85347 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1613.37 | 0.709585 | 9465.95ms | 124597 | 30 | 8.19362e+06 | 73650 | 0.0135796 | 1.53404 | 1(Win) | true |
| Jsonifier (two-stage) | 1469.49 | 0.325334 | 5210.91ms | 124597 | 160 | 1.10728e+07 | 80861.2 | 0.937199 | 1.68419 | 2(Loss) | true |
| simdjson (ondemand) | 1451.01 | 0.202244 | 5163.77ms | 124597 | 640 | 1.75551e+07 | 81891.1 | 0.106164 | 1.70573 | 3(Loss) | true |
| Glaze | 1356.13 | 0.0807472 | 5590.86ms | 124597 | 2560 | 1.28147e+07 | 87620.6 | 0.130035 | 1.82508 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9732.56 | 0.0891996 | 1341.24ms | 136037 | 30 | 4241.38 | 13330 | 0.199651 | 0.253577 | 1(Win) | true |
| Glaze | 3780.79 | 0.730063 | 3399.04ms | 136076 | 640 | 4.01882e+07 | 34324.1 | 0.651248 | 0.654212 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10164.9 | 0.181564 | 1304.17ms | 136037 | 2560 | 1.3747e+06 | 12763 | 0.00612081 | 0.242989 | 1(Win) | true |
| Glaze | 4192.98 | 0.211789 | 3186.92ms | 136076 | 640 | 2.74983e+06 | 30949.8 | 0.225159 | 0.58988 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 235.884 | 1.18756 | 6410.31ms | 2251027 | 40 | 4.67238e+11 | 9.10088e+06 | 0.501907 | 10.4958 | 1(Win) | true |
| Jsonifier | 226.312 | 0.824822 | 6579.65ms | 2251027 | 30 | 1.8365e+11 | 9.4858e+06 | 0.966364 | 10.9397 | 2(Loss) | true |
| simdjson (ondemand) | 198.634 | 0.438454 | 7707.06ms | 2251027 | 40 | 8.98174e+10 | 1.08075e+07 | 0.524363 | 12.4637 | 3(Loss) | true |
| Glaze | 181.364 | 0.614508 | 8539.14ms | 2251027 | 30 | 1.58722e+11 | 1.18367e+07 | 1.95366 | 13.6509 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | 257.392 | 1.06121 | 6414.7ms | 2251027 | 40 | 3.13353e+11 | 8.34037e+06 | 10.5796 | 9.61882 | -(Win) | false |
| Jsonifier | 247.395 | 1.11488 | 6610.97ms | 2251027 | 30 | 2.80775e+11 | 8.67741e+06 | 0.145339 | 10.0075 | 2(Loss) | true |
| simdjson (ondemand) | 206.57 | 1.05294 | 7724.95ms | 2251027 | 40 | 4.7895e+11 | 1.03923e+07 | 1.88861 | 11.9853 | 3(Loss) | true |
| Glaze | 188.57 | 0.661251 | 8270.13ms | 2251027 | 40 | 2.26679e+11 | 1.13844e+07 | 2.42928 | 13.1294 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1045.33 | 0.508074 | 6090.16ms | 2090326 | 40 | 3.75523e+09 | 1.90704e+06 | 0.186415 | 2.36831 | 1(Win) | true |
| Glaze | 678.636 | 0.140002 | 9078.53ms | 2090234 | 30 | 5.07347e+08 | 2.93737e+06 | 0.352231 | 3.6481 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1334.41 | 0.15525 | 9576.43ms | 2090326 | 30 | 1.61373e+08 | 1.49391e+06 | 0.796423 | 1.85532 | 1(Win) | true |
| Glaze | 901.255 | 0.111431 | 6951.41ms | 2090234 | 40 | 2.42977e+08 | 2.21181e+06 | 0.292962 | 2.74707 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 594.589 | 0.413938 | 6275.19ms | 5373214 | 30 | 3.81791e+10 | 8.61821e+06 | 0.548214 | 4.16394 | 1(Win) | true |
| Jsonifier | 551.352 | 0.536328 | 6692.79ms | 5373214 | 30 | 7.45404e+10 | 9.29405e+06 | 1.01423 | 4.49047 | 2(Loss) | true |
| simdjson (ondemand) | 468.177 | 0.986255 | 7847.55ms | 5373214 | 40 | 4.66108e+11 | 1.09452e+07 | 1.37074 | 5.28825 | 3(Loss) | true |
| Glaze | 415.299 | 2.09966 | 8530.71ms | 5373214 | 40 | 2.68474e+12 | 1.23388e+07 | 0.251249 | 5.96157 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 624.267 | 0.618148 | 6288.11ms | 5373214 | 40 | 1.02985e+11 | 8.2085e+06 | 1.839 | 3.96599 | 1(Win) | true |
| Jsonifier | 567.845 | 0.893413 | 6784.86ms | 5373214 | 40 | 2.6e+11 | 9.02411e+06 | 1.67066 | 4.36004 | 2(Loss) | true |
| simdjson (ondemand) | 487.831 | 1.01117 | 7631.3ms | 5373214 | 40 | 4.51272e+11 | 1.05042e+07 | 1.02375 | 5.0752 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 448.036 | 1.15222 | 8555.49ms | 5373214 | 30 | 5.20999e+11 | 1.14372e+07 | 2.97727 | 5.52597 | -(Loss) | false |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 2320.32 | 0.119379 | 8987.53ms | 6661989 | 40 | 4.27398e+08 | 2.73815e+06 | 2.58176 | 1.06697 | -(Win) | false |
| Glaze | 1263.73 | 0.110578 | 7706.09ms | 6661897 | 30 | 9.27127e+08 | 5.02738e+06 | 0.0861204 | 1.95909 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3760.43 | 0.0863424 | 5221.78ms | 6661989 | 160 | 3.40488e+08 | 1.68953e+06 | 0.0985339 | 0.65838 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2637.08 | 0.167103 | 7769.46ms | 6661897 | 30 | 4.86226e+08 | 2.40921e+06 | 2.9275 | 0.938841 | -(Loss) | false |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1257.58 | 0.128796 | 10008ms | 500299 | 320 | 7.64086e+07 | 379397 | 0.346469 | 1.96856 | 1(Win) | true |
| Jsonifier (two-stage) | 1004.78 | 0.187908 | 6312.83ms | 500299 | 160 | 1.27388e+08 | 474854 | 0.84154 | 2.4638 | 2(Loss) | true |
| Glaze | 723.505 | 0.331836 | 8442.09ms | 500299 | 30 | 1.43663e+08 | 659460 | 0.0753709 | 3.42182 | 3(Loss) | true |
| simdjson (ondemand) | 634.564 | 0.868283 | 9967.91ms | 500299 | 40 | 1.70487e+09 | 751890 | 0.231954 | 3.90146 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1501.37 | 0.183757 | 9555.44ms | 500299 | 320 | 1.09125e+08 | 317791 | 0.198341 | 1.64886 | 1(Win) | true |
| Jsonifier (two-stage) | 1127.92 | 0.240155 | 5936.07ms | 500299 | 320 | 3.30247e+08 | 423012 | 0.209356 | 2.19484 | 2(Loss) | true |
| Glaze | 789.947 | 0.203148 | 8419.27ms | 500299 | 160 | 2.40884e+08 | 603992 | 1.07646 | 3.13406 | 3(Loss) | true |
| simdjson (ondemand) | 617.618 | 0.245973 | 5123.48ms | 500299 | 40 | 1.44429e+08 | 772520 | 0.237616 | 4.00849 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8087.12 | 0.316683 | 6001.04ms | 500299 | 320 | 1.11704e+07 | 58997.8 | 0.0641325 | 0.305944 | 1(Win) | true |
| Glaze | 3070.94 | 0.208704 | 8168.87ms | 500299 | 160 | 1.68227e+07 | 155367 | 0.101073 | 0.806019 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8406.19 | 0.277197 | 5882.69ms | 500299 | 320 | 7.92112e+06 | 56758.4 | 0.0931345 | 0.294388 | 1(Win) | true |
| Glaze | 3312.64 | 0.132577 | 7404.52ms | 500299 | 640 | 2.33359e+07 | 144031 | 0.0644808 | 0.747214 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2349.26 | 0.225774 | 6111.4ms | 1151920 | 80 | 8.91698e+07 | 467618 | 0.534956 | 1.05378 | 1(Win) | true |
| Jsonifier (two-stage) | 2245.33 | 0.169375 | 6274.56ms | 1151920 | 320 | 2.19752e+08 | 489262 | 0.619667 | 1.10258 | 2(Loss) | true |
| simdjson (ondemand) | 1364.2 | 0.145326 | 5107.36ms | 1151920 | 320 | 4.38251e+08 | 805274 | 1.40107 | 1.81478 | 3(Loss) | true |
| Glaze | 1184.05 | 0.33406 | 5514.18ms | 1151920 | 40 | 3.84249e+08 | 927795 | 0.468705 | 2.09088 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2675.39 | 0.242526 | 5892.97ms | 1151920 | 160 | 1.58674e+08 | 410615 | 0.348556 | 0.925338 | 1(Win) | true |
| Jsonifier (two-stage) | 2483.42 | 0.290642 | 6273.06ms | 1151920 | 30 | 4.95887e+07 | 442357 | 0.191784 | 0.99686 | 2(Loss) | true |
| simdjson (ondemand) | 1393.5 | 0.164524 | 5305.82ms | 1151920 | 160 | 2.69162e+08 | 788345 | 0.731751 | 1.77663 | 3(Loss) | true |
| Glaze | 1368.16 | 0.414553 | 5303.18ms | 1151920 | 320 | 3.54552e+09 | 802943 | 1.71623 | 1.80954 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3515.28 | 0.294486 | 9687.41ms | 1439562 | 640 | 8.46547e+08 | 390545 | 0.350162 | 0.704082 | 1(Win) | true |
| Glaze | 2091.78 | 0.241384 | 8569.09ms | 1439584 | 80 | 2.00792e+08 | 656328 | 0.0601472 | 1.18337 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11082.3 | 0.618085 | 6146.52ms | 1439562 | 40 | 2.34509e+07 | 123880 | 0.107747 | 0.223339 | 1(Win) | true |
| Glaze | 5821.79 | 0.523701 | 5815.06ms | 1439584 | 30 | 4.57561e+07 | 235820 | 0.0579874 | 0.425186 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1296.28 | 0.343431 | 4254.29ms | 56369 | 160 | 3.24548e+06 | 41470.6 | 0.0920171 | 1.90882 | 1(Win) | true |
| Jsonifier (two-stage) | 1032.98 | 0.304721 | 5390.8ms | 56369 | 80 | 2.01182e+06 | 52041.2 | 0.0696078 | 2.39609 | 2(Loss) | true |
| Glaze | 960.194 | 0.506726 | 5827.27ms | 56369 | 160 | 1.28774e+07 | 55986.2 | 1.35668 | 2.57714 | 3(Loss) | true |
| simdjson (ondemand) | 789.806 | 0.33608 | 6890.94ms | 56369 | 320 | 1.67446e+07 | 68064.4 | 0.0863899 | 3.13327 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1815.35 | 0.156878 | 3578.32ms | 56369 | 1280 | 2.76245e+06 | 29612.9 | 0.927097 | 1.36264 | 1(Win) | true |
| Jsonifier (two-stage) | 1333.19 | 0.126693 | 4592.69ms | 56369 | 2560 | 6.68108e+06 | 40322.7 | 0.504734 | 1.85568 | 2(Loss) | true |
| Glaze | 1290.86 | 0.37513 | 4883.23ms | 56369 | 320 | 7.80969e+06 | 41644.7 | 0.369807 | 1.91668 | 3(Loss) | true |
| simdjson (ondemand) | 1008.55 | 0.296938 | 5878.12ms | 56369 | 320 | 8.01626e+06 | 53302.2 | 0.00644949 | 2.45341 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10403 | 0.145138 | 535.468ms | 56369 | 40 | 2250 | 5167.5 | 0.0483559 | 0.236469 | 1(Win) | true |
| Glaze | 2922.41 | 0.276748 | 1850.53ms | 56369 | 640 | 1.65863e+06 | 18395 | 0.35461 | 0.845525 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10990.7 | 0.283057 | 496.487ms | 56369 | 2560 | 490704 | 4891.21 | 0.671892 | 0.223978 | 1(Win) | true |
| Glaze | 3171.44 | 0.184767 | 1753.37ms | 56369 | 1280 | 1.25553e+06 | 16950.5 | 0.1367 | 0.779399 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1547.71 | 0.0873383 | 5247.1ms | 83958 | 4890 | 9.98299e+06 | 51733.4 | 0.358274 | 1.59876 | 1(Win) | true |
| Jsonifier (two-stage) | 1422.49 | 0.303064 | 5497.38ms | 83958 | 320 | 9.31211e+06 | 56287.8 | 0.0948461 | 1.73964 | 2(Loss) | true |
| Glaze | 1315.11 | 0.197992 | 6236.06ms | 83958 | 640 | 9.29982e+06 | 60883.4 | 0.225321 | 1.8817 | 3(Loss) | true |
| simdjson (ondemand) | 1162.35 | 0.422784 | 6981.72ms | 83958 | 160 | 1.35708e+07 | 68885 | 0.0127039 | 2.12921 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2037.42 | 0.385379 | 4502.46ms | 83958 | 320 | 7.33991e+06 | 39299.1 | 0.000795178 | 1.21434 | 1(Win) | true |
| Jsonifier (two-stage) | 1795.72 | 0.185379 | 4871.99ms | 83958 | 640 | 4.37269e+06 | 44588.6 | 0.145914 | 1.37774 | 2(Loss) | true |
| Glaze | 1768.41 | 0.106538 | 5134.58ms | 83958 | 2560 | 5.95666e+06 | 45277.1 | 0.326576 | 1.39916 | 3(Loss) | true |
| simdjson (ondemand) | 1550.05 | 0.0827324 | 5747.09ms | 83958 | 4890 | 8.9308e+06 | 51655.3 | 0.0539919 | 1.59642 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10529.2 | 0.0689477 | 884.57ms | 94370 | 80 | 2778.48 | 8547.5 | 0.0584624 | 0.234531 | 1(Win) | true |
| Glaze | 3037.27 | 0.445217 | 2997.17ms | 94370 | 80 | 1.3923e+06 | 29631.2 | 0.0464253 | 0.814577 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11138.4 | 0.200353 | 857.225ms | 94370 | 30 | 7862.07 | 8080 | 0.777732 | 0.221776 | 1(Win) | true |
| Glaze | 3277.02 | 0.340634 | 2742.34ms | 94370 | 320 | 2.80051e+06 | 27463.4 | 0.0284388 | 0.754653 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1122.78 | 0.295121 | 4487.76ms | 53331 | 2560 | 4.57519e+07 | 45298.5 | 0.183856 | 2.20357 | 1(Win) | true |
| Glaze | 1025.5 | 0.156406 | 5088.83ms | 53331 | 2560 | 1.54041e+07 | 49595.6 | 0.115489 | 2.41265 | 2(Loss) | true |
| Jsonifier (two-stage) | 1004.23 | 0.364399 | 5073.5ms | 53331 | 320 | 1.08992e+07 | 50645.9 | 0.986669 | 2.46373 | 3(Loss) | true |
| simdjson (ondemand) | 648.631 | 0.33208 | 8000.51ms | 53331 | 160 | 1.08485e+07 | 78411.9 | 0.176464 | 3.81527 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1764.95 | 0.100841 | 3652.75ms | 53331 | 4890 | 4.12933e+06 | 28816.9 | 0.603988 | 1.40138 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1445.94 | 0.156965 | 4298.35ms | 53331 | 1280 | 3.90188e+06 | 35174.7 | 0.0635626 | 1.71104 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1441.92 | 0.238399 | 4302.59ms | 53331 | 1280 | 9.05108e+06 | 35272.8 | 0.516048 | 1.71561 | 2(Tie) | true |
| simdjson (ondemand) | 802.563 | 0.211818 | 7083.97ms | 53331 | 640 | 1.15321e+07 | 63372.5 | 0.0384483 | 3.08371 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10771.5 | 0.510199 | 518.278ms | 58581 | 640 | 448145 | 5186.56 | 0.606171 | 0.22839 | 1(Win) | true |
| Glaze | 4954.99 | 0.153505 | 1154.23ms | 58581 | 4890 | 1.46481e+06 | 11274.9 | 0.0764499 | 0.498289 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11286.3 | 0.204594 | 489.071ms | 58581 | 40 | 4102.56 | 4950 | 0.0672948 | 0.218074 | 1(Win) | true |
| Glaze | 5606.78 | 0.255093 | 1026.18ms | 58581 | 1280 | 826975 | 9964.22 | 0.208995 | 0.440168 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1224.52 | 1.49102 | 5029.26ms | 65103 | 30 | 1.71459e+07 | 50703.3 | 0.0459982 | 2.02 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1161.5 | 0.429125 | 5546.85ms | 65103 | 1280 | 6.73504e+07 | 53454.1 | 0.624967 | 2.13025 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1151.05 | 0.462509 | 5410.43ms | 65103 | 160 | 9.958e+06 | 53939.4 | 0.652699 | 2.14963 | 2(Tie) | true |
| simdjson (ondemand) | 787.395 | 0.214821 | 7844.11ms | 65103 | 640 | 1.83633e+07 | 78851.2 | 0.152744 | 3.143 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1888.87 | 0.195782 | 4142.35ms | 65103 | 30 | 124241 | 32870 | 0.152346 | 1.30971 | 1(Win) | true |
| Jsonifier (two-stage) | 1697.61 | 0.50151 | 4571.41ms | 65103 | 160 | 5.38273e+06 | 36573.1 | 0.0188015 | 1.45735 | 2(Loss) | true |
| Glaze | 1556.67 | 0.148498 | 4833.73ms | 65103 | 1280 | 4.49017e+06 | 39884.6 | 0.0280183 | 1.58941 | 3(Loss) | true |
| simdjson (ondemand) | 966.618 | 0.235354 | 7154.45ms | 65103 | 320 | 7.31281e+06 | 64231.2 | 0.219426 | 2.56003 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9601.09 | 0.118883 | 816.687ms | 78778 | 40 | 3461.54 | 7825 | 0.063857 | 0.256771 | 1(Win) | true |
| Glaze | 4576.17 | 0.322369 | 1703.13ms | 78778 | 640 | 1.79264e+06 | 16417.3 | 0.939963 | 0.540096 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9889.67 | 0.133639 | 779.517ms | 78778 | 30 | 3091.95 | 7596.67 | 0.131464 | 0.248927 | 1(Win) | true |
| Glaze | 5020.34 | 0.285138 | 1519.56ms | 78778 | 640 | 1.16529e+06 | 14964.8 | 0.544848 | 0.492208 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1462.96 | 0.186804 | 819.03ms | 11812 | 30 | 6206.9 | 7700 | 0.172861 | 1.68535 | 1(Win) | true |
| Jsonifier (two-stage) | 1208.18 | 0.0977415 | 959.027ms | 11812 | 80 | 6643.99 | 9323.75 | 0.0669882 | 2.04376 | 2(Loss) | true |
| Glaze | 776.59 | 0.22664 | 1490.45ms | 11812 | 1280 | 1.38339e+06 | 14505.5 | 0.254862 | 3.18161 | 3(Loss) | true |
| simdjson (ondemand) | 664.721 | 0.216827 | 1754.1ms | 11812 | 30 | 40505.7 | 16946.7 | 0.0984446 | 3.7195 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1657.49 | 0.162788 | 793.362ms | 11812 | 4890 | 598544 | 6796.3 | 0.0168108 | 1.48791 | 1(Win) | true |
| Jsonifier (two-stage) | 1340.05 | 0.222016 | 960.807ms | 11812 | 2560 | 891692 | 8406.25 | 0.180899 | 1.84135 | 2(Loss) | true |
| Glaze | 876.382 | 0.408411 | 1396.78ms | 11812 | 640 | 1.76374e+06 | 12853.8 | 0.428478 | 2.8191 | 3(Loss) | true |
| simdjson (ondemand) | 742.571 | 0.403827 | 1710.16ms | 11812 | 320 | 1.20092e+06 | 15170 | 0.764545 | 3.32833 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8582.71 | 0.481759 | 141.019ms | 11812 | 2560 | 102352 | 1312.5 | 0.154523 | 0.281914 | 1(Win) | true |
| Glaze | 2770.03 | 0.27228 | 408.412ms | 11812 | 30 | 3678.16 | 4066.67 | 0.0820345 | 0.888602 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9747.8 | 0.240709 | 119.913ms | 11812 | 320 | 2476.1 | 1155.62 | 0.10805 | 0.248184 | 1(Win) | true |
| Glaze | 3041.62 | 0.322562 | 370.214ms | 11812 | 2560 | 365345 | 3703.55 | 0.210333 | 0.80677 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2477.03 | 0.166268 | 1017.47ms | 25388 | 4890 | 1.29157e+06 | 9774.56 | 0.522873 | 0.99665 | 1(Win) | true |
| Jsonifier (two-stage) | 2146.44 | 0.101472 | 1181.96ms | 25388 | 80 | 10481 | 11280 | 0.355872 | 1.14996 | 2(Loss) | true |
| Glaze | 1514.9 | 0.128476 | 1667.76ms | 25388 | 40 | 16865.4 | 15982.5 | 0.171768 | 1.63191 | 3(Loss) | true |
| simdjson (ondemand) | 1329.81 | 0.166318 | 1926.76ms | 25388 | 2560 | 2.34746e+06 | 18207.1 | 0.0919555 | 1.85878 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2705.24 | 0.10374 | 1004.18ms | 25388 | 30 | 2586.21 | 8950 | 0.222965 | 0.912678 | 1(Win) | true |
| Jsonifier (two-stage) | 2337.88 | 0.273091 | 1144.3ms | 25388 | 1280 | 1.02385e+06 | 10356.3 | 0.00528087 | 1.05605 | 2(Loss) | true |
| Glaze | 1674.79 | 0.131343 | 1600.64ms | 25388 | 30 | 10816.1 | 14456.7 | 0.25299 | 1.47611 | 3(Loss) | true |
| simdjson (ondemand) | 1456.32 | 0.432333 | 1776.72ms | 25388 | 4890 | 2.52631e+07 | 16625.4 | 0.0446998 | 1.69727 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11049.9 | 0.356646 | 273.363ms | 31235 | 2560 | 236637 | 2695.78 | 0.0986308 | 0.221492 | 1(Win) | true |
| Glaze | 3898.32 | 0.0549028 | 810.326ms | 31235 | 160 | 2816.04 | 7641.25 | 0.0163613 | 0.632685 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11690.2 | 0.198777 | 270.514ms | 31235 | 320 | 8209.64 | 2548.12 | 0.0736377 | 0.209707 | 1(Win) | true |
| Glaze | 4298.42 | 0.115941 | 709.538ms | 31235 | 80 | 5164.56 | 6930 | 0.108108 | 0.573335 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1564.77 | 0.19306 | 6759.89ms | 108313 | 640 | 1.0395e+07 | 66013 | 0.471396 | 1.5815 | 1(Win) | true |
| Jsonifier (two-stage) | 1155.28 | 0.07275 | 9239.49ms | 108313 | 4890 | 2.06899e+07 | 89411.2 | 0.670724 | 2.14237 | 2(Loss) | true |
| Glaze | 948.534 | 0.594282 | 5619.87ms | 108313 | 40 | 1.67533e+07 | 108900 | 0.566107 | 2.60955 | 3(Loss) | true |
| simdjson (ondemand) | 845.358 | 0.395368 | 6437.23ms | 108313 | 160 | 3.73424e+07 | 122191 | 0.113681 | 2.92805 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1845.8 | 0.249971 | 6067.9ms | 108313 | 320 | 6.26216e+06 | 55962.5 | 0.0267965 | 1.34068 | 1(Win) | true |
| Jsonifier (two-stage) | 1277.83 | 0.247858 | 8523.07ms | 108313 | 320 | 1.28461e+07 | 80836.6 | 0.314504 | 1.93674 | 2(Loss) | true |
| Glaze | 1082.66 | 0.472061 | 5112.28ms | 108313 | 80 | 1.62279e+07 | 95408.8 | 0.236577 | 2.2861 | 3(Loss) | true |
| simdjson (ondemand) | 931.428 | 0.407885 | 5907.71ms | 108313 | 40 | 8.18462e+06 | 110900 | 0.171032 | 2.65762 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14558.9 | 0.11228 | 728.89ms | 108313 | 40 | 2538.46 | 7095 | 0.117316 | 0.169189 | 1(Win) | true |
| Glaze | 2952.35 | 0.426575 | 3475.85ms | 108313 | 160 | 3.56399e+06 | 34987.5 | 0.293823 | 0.837675 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15168.2 | 0.128864 | 700.129ms | 108313 | 30 | 2310.34 | 6810 | 0 | 0.162405 | 1(Win) | true |
| Glaze | 3119.13 | 0.141176 | 3376.39ms | 108313 | 30 | 65574.7 | 33116.7 | 0.500751 | 0.793341 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1980.04 | 0.104244 | 8939.64ms | 183677 | 1280 | 1.08862e+07 | 88467 | 0.340886 | 1.24993 | 1(Win) | true |
| Jsonifier (two-stage) | 1822.95 | 0.117607 | 9734.81ms | 183677 | 1280 | 1.63468e+07 | 96090.2 | 0.0996964 | 1.35766 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1368.38 | 0.136648 | 6558.7ms | 183677 | 640 | 1.95832e+07 | 128011 | 0.207923 | 1.80892 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1368.23 | 0.266927 | 6571.27ms | 183677 | 160 | 1.86853e+07 | 128026 | 0.324562 | 1.80912 | 3(Tie) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2268.28 | 0.121374 | 8401.46ms | 183677 | 1280 | 1.12455e+07 | 77225.2 | 0.0273221 | 1.09111 | 1(Win) | true |
| Jsonifier (two-stage) | 2002.61 | 0.117887 | 9063.67ms | 183677 | 1280 | 1.36102e+07 | 87470.1 | 0.179759 | 1.23587 | 2(Loss) | true |
| simdjson (ondemand) | 1532.97 | 0.0766021 | 6124.33ms | 183677 | 2560 | 1.96139e+07 | 114267 | 0.0331145 | 1.61468 | 3(Loss) | true |
| Glaze | 1529.54 | 0.0759699 | 6160.63ms | 183677 | 2560 | 1.93782e+07 | 114523 | 0.748734 | 1.6183 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12785.2 | 0.466561 | 1622.7ms | 213963 | 320 | 1.77432e+06 | 15960 | 0.117619 | 0.193268 | 1(Win) | true |
| Glaze | 3502.36 | 0.122807 | 5903.44ms | 213963 | 2560 | 1.31053e+07 | 58261.1 | 0.444953 | 0.706541 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13040.5 | 0.624565 | 1631.51ms | 213963 | 320 | 3.05629e+06 | 15647.5 | 0.606791 | 0.189514 | 1(Win) | true |
| Glaze | 3697.87 | 0.203542 | 5559.61ms | 213963 | 320 | 4.03674e+06 | 55180.6 | 0.65554 | 0.669178 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 642.21 | 0.102244 | 8773.29ms | 1834197 | 40 | 3.1022e+08 | 2.72376e+06 | 0.773197 | 3.85513 | 1(Win) | true |
| Jsonifier (two-stage) | 583.67 | 0.0707644 | 9484.5ms | 1834197 | 30 | 1.3493e+08 | 2.99695e+06 | 0.270321 | 4.24178 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 224.748 | 0.0934772 | 5712.11ms | 1834197 | 30 | 1.58794e+09 | 7.78307e+06 | 6.13718 | 11.0161 | -(Loss) | false |
| Glaze | 191.08 | 1.31393 | 6475.23ms | 1834197 | 40 | 5.78715e+11 | 9.15441e+06 | 0.118164 | 12.9571 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 717.13 | 0.868911 | 8538.3ms | 1834197 | 30 | 1.34762e+10 | 2.4392e+06 | 0.291104 | 3.45237 | 1(Win) | true |
| Jsonifier (two-stage) | 643.183 | 0.24586 | 9468.53ms | 1834197 | 160 | 7.15349e+09 | 2.71964e+06 | 0.310723 | 3.8493 | 2(Loss) | true |
| simdjson (ondemand) | 235.114 | 0.162065 | 5583.83ms | 1834197 | 40 | 5.81533e+09 | 7.43992e+06 | 1.4047 | 10.5304 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 204.049 | 0.286488 | 6326.78ms | 1834197 | 40 | 2.41265e+10 | 8.57258e+06 | 2.83722 | 12.1335 | -(Loss) | false |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1191.58 | 0.100071 | 9924.17ms | 1922245 | 80 | 1.89616e+08 | 1.53845e+06 | 0.13437 | 2.0776 | 1(Win) | true |
| Glaze | 472.894 | 0.165691 | 5603.88ms | 1833577 | 40 | 1.50151e+09 | 3.69773e+06 | 0.0217298 | 5.23536 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1676.96 | 0.181672 | 6917.53ms | 1922245 | 40 | 1.57765e+08 | 1.09317e+06 | 0.252274 | 1.47635 | 1(Win) | true |
| Glaze | 575.133 | 0.0762478 | 9575.64ms | 1833577 | 30 | 1.61227e+08 | 3.0404e+06 | 0.0372619 | 4.30477 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2096.1 | 0.436327 | 5011.12ms | 7351818 | 80 | 1.70404e+10 | 3.34489e+06 | 0.537608 | 1.18114 | 1(Win) | true |
| Jsonifier | 1740.36 | 0.621273 | 6127.29ms | 7351818 | 40 | 2.50574e+10 | 4.02861e+06 | 0.299155 | 1.42258 | 2(Loss) | true |
| simdjson (ondemand) | 844.458 | 0.42757 | 5886.7ms | 7351818 | 40 | 5.04089e+10 | 8.30265e+06 | 0.206165 | 2.93186 | 3(Loss) | true |
| Glaze | 712.942 | 0.501485 | 7033.11ms | 7351818 | 40 | 9.72877e+10 | 9.83424e+06 | 1.3512 | 3.4727 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2347.9 | 0.461933 | 5194.32ms | 7351818 | 80 | 1.52222e+10 | 2.98617e+06 | 0.383476 | 1.05447 | 1(Win) | true |
| Jsonifier | 1902.72 | 0.449146 | 6154.38ms | 7351818 | 40 | 1.09566e+10 | 3.68484e+06 | 0.952038 | 1.3012 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 889.628 | 0.240047 | 5800.08ms | 7351818 | 40 | 1.43161e+10 | 7.88109e+06 | 3.40171 | 2.78299 | -(Loss) | false |
| Glaze | 729.662 | 1.61871 | 6820.12ms | 7351818 | 30 | 7.2578e+11 | 9.60889e+06 | 0.469708 | 3.39311 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2616.5 | 0.926371 | 5461.82ms | 10018896 | 80 | 9.155e+10 | 3.65174e+06 | 0.209188 | 0.946208 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1116.89 | 0.140324 | 6096.25ms | 9930228 | 40 | 5.66267e+09 | 8.4791e+06 | 4.08133 | 2.21668 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6147.56 | 0.0479627 | 9894.36ms | 10018896 | 320 | 1.77824e+08 | 1.55424e+06 | 0.158267 | 0.402726 | 1(Win) | true |
| Glaze | 2697.48 | 0.0594314 | 5339.85ms | 9930228 | 80 | 3.48278e+08 | 3.51076e+06 | 0.958113 | 0.917827 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1101.26 | 0.102108 | 7288.09ms | 650573 | 640 | 2.1179e+08 | 563384 | 0.69055 | 2.24804 | 1(Win) | true |
| Jsonifier (two-stage) | 1053.46 | 0.296808 | 7482.54ms | 650573 | 80 | 2.44454e+08 | 588950 | 0.00976218 | 2.35007 | 2(Loss) | true |
| simdjson (ondemand) | 553.632 | 0.471922 | 7119.96ms | 650573 | 80 | 2.23759e+09 | 1.12066e+06 | 0.645973 | 4.47185 | 3(Loss) | true |
| Glaze | 459.784 | 0.217764 | 8655.96ms | 650573 | 320 | 2.76316e+09 | 1.34941e+06 | 0.0614013 | 5.38466 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1198.95 | 0.328019 | 7228.66ms | 650573 | 30 | 8.64382e+07 | 517480 | 0.116727 | 2.06489 | 1(Win) | true |
| Jsonifier (two-stage) | 1142.75 | 0.385644 | 7493.5ms | 650573 | 30 | 1.31517e+08 | 542930 | 0.0607444 | 2.16638 | 2(Loss) | true |
| simdjson (ondemand) | 596.054 | 0.200787 | 6779.67ms | 650573 | 30 | 1.31043e+08 | 1.0409e+06 | 0.832763 | 4.15364 | 3(Loss) | true |
| Glaze | 487.626 | 0.249851 | 8300.05ms | 650573 | 40 | 4.0424e+08 | 1.27236e+06 | 0.0300533 | 5.07723 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1197.12 | 0.134812 | 6973.43ms | 657773 | 320 | 1.59694e+08 | 524009 | 0.179709 | 2.06783 | 1(Win) | true |
| Glaze | 729.141 | 0.226938 | 5360.44ms | 642692 | 320 | 1.16452e+09 | 840604 | 1.06994 | 3.39516 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1476.64 | 0.324873 | 5367ms | 657773 | 30 | 5.71414e+07 | 424817 | 0.0950331 | 1.67652 | 1(Win) | true |
| Glaze | 857.789 | 0.173924 | 8994.29ms | 642692 | 80 | 1.23553e+08 | 714534 | 0.503726 | 2.88618 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1632.47 | 0.256202 | 7939.08ms | 1066167 | 30 | 7.63915e+07 | 622843 | 1.38304 | 1.51653 | 1(Win) | true |
| Jsonifier | 1338.76 | 0.151506 | 9873.06ms | 1066167 | 80 | 1.05924e+08 | 759489 | 0.287034 | 1.84928 | 2(Loss) | true |
| simdjson (ondemand) | 888.267 | 0.190869 | 7199.95ms | 1066167 | 30 | 1.43204e+08 | 1.14467e+06 | 0.17269 | 2.78719 | 3(Loss) | true |
| Glaze | 713.342 | 0.209717 | 9188.73ms | 1066167 | 80 | 7.14843e+08 | 1.42537e+06 | 0.0295625 | 3.47066 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1856.35 | 0.128238 | 7877.09ms | 1066167 | 160 | 7.89381e+07 | 547729 | 0.15165 | 1.33363 | 1(Win) | true |
| Jsonifier | 1408.98 | 0.220427 | 9882.47ms | 1066167 | 40 | 1.01211e+08 | 721638 | 0.286372 | 1.75709 | 2(Loss) | true |
| simdjson (ondemand) | 1009.28 | 0.201761 | 7109.71ms | 1066167 | 30 | 1.23943e+08 | 1.00743e+06 | 0.145134 | 2.45302 | 3(Loss) | true |
| Glaze | 732.53 | 0.0938502 | 9117.37ms | 1066167 | 40 | 6.78781e+07 | 1.38803e+06 | 0.180565 | 3.37979 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1629.59 | 0.280215 | 9366.18ms | 1241040 | 30 | 1.24256e+08 | 726287 | 0.046376 | 1.5191 | 1(Win) | true |
| Glaze | 1239.36 | 0.120215 | 6103.35ms | 1225970 | 160 | 2.05779e+08 | 943369 | 0.161451 | 1.99748 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2401.22 | 0.265029 | 6489.62ms | 1241040 | 40 | 6.82584e+07 | 492895 | 0.604633 | 1.03101 | 1(Win) | true |
| Glaze | 1584.31 | 0.226702 | 9516.39ms | 1225970 | 30 | 8.3967e+07 | 737970 | 0.475615 | 1.56267 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 709.811 | 1.48112 | 8417.07ms | 8588350 | 40 | 1.16835e+12 | 1.1539e+07 | 7.9957 | 3.48787 | -(Win) | false |
| Jsonifier (two-stage) | 633.404 | 0.599042 | 9235.02ms | 8588350 | 40 | 2.40012e+11 | 1.29309e+07 | 0.655705 | 3.9086 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 604.789 | 1.24992 | 10099.1ms | 8588350 | 40 | 1.14613e+12 | 1.35427e+07 | 5.44679 | 4.0936 | -(Loss) | false |
| simdjson (ondemand) | 587.994 | 0.465796 | 10341.6ms | 8588350 | 30 | 1.26295e+11 | 1.39295e+07 | 1.12409 | 4.21047 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1339.79 | 0.269792 | 6256.62ms | 8588350 | 30 | 8.16068e+09 | 6.11326e+06 | 13.1897 | 1.8479 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 1142.59 | 2.0876 | 6841.9ms | 8588350 | 30 | 6.71818e+11 | 7.16834e+06 | 2.82266 | 2.1668 | -(Loss) | false |
| Glaze | 1001.68 | 0.69786 | 7588.68ms | 8588350 | 40 | 1.30243e+11 | 8.17671e+06 | 0.822347 | 2.47162 | 3(Loss) | true |
| simdjson (ondemand) | 903.788 | 0.397556 | 7932.77ms | 8588350 | 30 | 3.89407e+10 | 9.0624e+06 | 1.27227 | 2.73928 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3759.69 | 0.383579 | 7105.23ms | 8588566 | 30 | 2.09493e+09 | 2.17856e+06 | 1.60487 | 0.658476 | 1(Win) | true |
| Glaze | 1422.94 | 0.432071 | 8625.21ms | 8588562 | 80 | 4.94841e+10 | 5.75616e+06 | 2.11679 | 1.73987 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6323.66 | 0.748109 | 7754.01ms | 8588566 | 80 | 7.51145e+09 | 1.29524e+06 | 1.30736 | 0.391483 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3755.75 | 0.224385 | 7209.95ms | 8588562 | 160 | 3.83138e+09 | 2.18084e+06 | 10.8612 | 0.659182 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 753.868 | 2.10544 | 9367.61ms | 10377903 | 30 | 2.29212e+12 | 1.31285e+07 | 6.49027 | 3.28404 | -(Tie) | false |
| Glaze STATISTICAL TIE | 731.292 | 0.34347 | 9893.96ms | 10377903 | 40 | 8.64323e+10 | 1.35338e+07 | 1.85244 | 3.38546 | 1(Tie) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 706.232 | 0.513857 | 10942.4ms | 10377903 | 40 | 2.07429e+11 | 1.4014e+07 | 5.06359 | 3.50556 | -(Loss) | false |
| simdjson (ondemand) DID NOT CONVERGE | 613.732 | 2.65735 | 10460.3ms | 10377903 | 40 | 7.34549e+12 | 1.61262e+07 | 7.40119 | 4.03391 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1298.56 | 0.475904 | 7888.38ms | 10377903 | 40 | 5.26254e+10 | 7.62164e+06 | 1.87136 | 1.90654 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 1281.94 | 0.258314 | 7646.73ms | 10377903 | 40 | 1.59088e+10 | 7.72042e+06 | 5.71466 | 1.93125 | -(Loss) | false |
| simdjson (ondemand) STATISTICAL TIE | 1137.88 | 0.748661 | 8251.58ms | 10377903 | 40 | 1.69613e+11 | 8.69789e+06 | 1.20819 | 2.17575 | 3(Tie) | true |
| Glaze STATISTICAL TIE DID NOT CONVERGE | 1053.3 | 4.41125 | 8023.4ms | 10377903 | 30 | 5.15416e+12 | 9.39629e+06 | 3.26861 | 2.3505 | -(Tie) | false |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2200.01 | 0.144604 | 7582.88ms | 11078530 | 80 | 3.85802e+09 | 4.80239e+06 | 2.17469 | 1.12535 | 1(Win) | true |
| Glaze | 1332.11 | 0.951515 | 5523.12ms | 11078526 | 30 | 1.70858e+11 | 7.93124e+06 | 1.64087 | 1.8585 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6184.9 | 0.868025 | 5516.16ms | 11078530 | 30 | 6.59607e+09 | 1.70824e+06 | 1.48425 | 0.400277 | 1(Win) | true |
| Glaze | 3353.25 | 1.07885 | 9964.79ms | 11078526 | 40 | 4.62181e+10 | 3.15077e+06 | 1.42489 | 0.738304 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9219.45 | 0.74761 | 4806.38ms | 466906 | 80 | 1.04301e+07 | 48297.5 | 0.243877 | 0.268339 | 1(Win) | true |
| Jsonifier (two-stage) | 9072.75 | 0.168306 | 4908.34ms | 466906 | 1280 | 8.73359e+06 | 49078.4 | 0.139251 | 0.272683 | 2(Loss) | true |
| simdjson (ondemand) | 5735.04 | 0.162132 | 7848.24ms | 466906 | 640 | 1.01415e+07 | 77641.4 | 0.17939 | 0.431514 | 3(Loss) | true |
| Glaze | 2851.23 | 0.124956 | 8145ms | 466906 | 640 | 2.4372e+07 | 156170 | 0.70634 | 0.868135 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10100 | 0.153975 | 4681.17ms | 466906 | 1280 | 5.89831e+06 | 44086.9 | 0.00921391 | 0.24497 | 1(Win) | true |
| Jsonifier (two-stage) | 9773.37 | 0.158874 | 4787.13ms | 466906 | 1280 | 6.70634e+06 | 45560.2 | 0.232375 | 0.253161 | 2(Loss) | true |
| simdjson (ondemand) | 5925.96 | 0.851026 | 7713.94ms | 466906 | 30 | 1.22673e+07 | 75140 | 0.0886446 | 0.41761 | 3(Loss) | true |
| Glaze | 2902.84 | 0.486436 | 7939.95ms | 466906 | 160 | 8.90806e+07 | 153393 | 0.0558518 | 0.852736 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9674.77 | 0.0943869 | 6334.32ms | 631514 | 4890 | 1.68817e+07 | 62250.4 | 0.114115 | 0.25576 | 1(Win) | true |
| Jsonifier (two-stage) | 9458.08 | 0.182483 | 6441.91ms | 631514 | 1280 | 1.72829e+07 | 63676.6 | 0.20248 | 0.261621 | 2(Loss) | true |
| simdjson (ondemand) | 6667.72 | 0.108732 | 9315.06ms | 631514 | 1280 | 1.23464e+07 | 90324.5 | 0.222829 | 0.371146 | 3(Loss) | true |
| Glaze | 3503.51 | 0.151091 | 9048.03ms | 631514 | 320 | 2.15868e+07 | 171902 | 0.245107 | 0.706533 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10185 | 0.160017 | 6282.96ms | 631514 | 1280 | 1.14601e+07 | 59132 | 0.217943 | 0.242957 | 1(Win) | true |
| Jsonifier (two-stage) | 10012.8 | 0.112436 | 6311.17ms | 631514 | 2560 | 1.17086e+07 | 60148.6 | 0.0973202 | 0.24713 | 2(Loss) | true |
| simdjson (ondemand) | 6803.74 | 0.0713437 | 9020.11ms | 631514 | 4890 | 1.95025e+07 | 88518.7 | 0.000461503 | 0.363743 | 3(Loss) | true |
| Glaze | 3611.46 | 0.23595 | 8906.64ms | 631514 | 160 | 2.47719e+07 | 166763 | 0.415401 | 0.685414 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1336.98 | 0.159497 | 8619.96ms | 466906 | 1280 | 3.61178e+08 | 333046 | 0.0769066 | 1.85158 | 1(Win) | true |
| Jsonifier (two-stage) | 1080.14 | 0.175579 | 5217.89ms | 466906 | 320 | 1.67647e+08 | 412240 | 0.621347 | 2.29191 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1049.85 | 0.105413 | 5537.8ms | 466906 | 640 | 1.2793e+08 | 424134 | 0.644167 | 2.35806 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1046.7 | 0.172962 | 5677.5ms | 466906 | 160 | 8.66235e+07 | 425411 | 0.198677 | 2.36509 | 3(Tie) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1816.46 | 0.144095 | 7381.49ms | 466906 | 1280 | 1.59703e+08 | 245133 | 0.0895722 | 1.36283 | 1(Win) | true |
| Jsonifier (two-stage) | 1427.69 | 0.16294 | 9040.25ms | 466906 | 320 | 8.26406e+07 | 311886 | 0.421448 | 1.73401 | 2(Loss) | true |
| simdjson (ondemand) | 1387.39 | 0.189762 | 9431.67ms | 466906 | 160 | 5.93474e+07 | 320946 | 0.507122 | 1.7843 | 3(Loss) | true |
| Glaze | 1331.44 | 0.11903 | 9664.14ms | 466906 | 640 | 1.01417e+08 | 334433 | 0.477467 | 1.85931 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12488.6 | 0.465922 | 3825.15ms | 475954 | 160 | 4.58828e+06 | 36345.6 | 0.0120387 | 0.198092 | 1(Win) | true |
| Glaze | 4918.01 | 0.264119 | 5209.68ms | 475954 | 160 | 9.50758e+06 | 92294.4 | 0.266842 | 0.50322 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12603.6 | 0.118797 | 3946.95ms | 475954 | 4890 | 8.9508e+06 | 36013.9 | 0.290872 | 0.196281 | 1(Win) | true |
| Glaze | 5305.42 | 0.92436 | 9193.6ms | 475954 | 40 | 2.50169e+07 | 85555 | 0.277799 | 0.466461 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1482.4 | 0.362866 | 5576.57ms | 631514 | 80 | 1.73867e+08 | 406272 | 0.360522 | 1.67 | 1(Win) | true |
| simdjson (ondemand) | 1428.56 | 0.335538 | 5488.09ms | 631514 | 30 | 6.00304e+07 | 421583 | 0.215388 | 1.73294 | 2(Loss) | true |
| Jsonifier (two-stage) | 1408.88 | 0.135747 | 5572.53ms | 631514 | 320 | 1.07753e+08 | 427474 | 0.0487365 | 1.75712 | 3(Loss) | true |
| Glaze | 1219.78 | 1.05397 | 6269.75ms | 631514 | 320 | 8.66572e+09 | 493742 | 1.63009 | 2.02954 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1917.29 | 0.494103 | 9526.03ms | 631514 | 40 | 9.63575e+07 | 314120 | 2.81943 | 1.29113 | -(Win) | false |
| simdjson (ondemand) | 1814.83 | 0.498782 | 9572.59ms | 631514 | 30 | 8.21929e+07 | 331853 | 0.562632 | 1.36404 | 2(Loss) | true |
| Jsonifier (two-stage) | 1788.31 | 0.127964 | 9695.96ms | 631514 | 640 | 1.18861e+08 | 336776 | 0.233382 | 1.38429 | 3(Loss) | true |
| Glaze | 1582.07 | 0.458422 | 5702.73ms | 631514 | 40 | 1.21816e+08 | 380678 | 0.578708 | 1.56362 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5447.75 | 0.184633 | 6677.42ms | 716365 | 640 | 3.43109e+07 | 125406 | 0.386615 | 0.454346 | 1(Win) | true |
| Glaze | 2612.64 | 0.597658 | 7053.37ms | 716365 | 40 | 9.76958e+07 | 261490 | 0.493198 | 0.947245 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5441.38 | 0.0804632 | 6470.05ms | 716365 | 2560 | 2.61267e+07 | 125552 | 0.103026 | 0.454884 | 1(Win) | true |
| Glaze | 5007.43 | 0.252244 | 7086.57ms | 716365 | 160 | 1.89497e+07 | 136433 | 0.406145 | 0.494304 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 704.931 | 0.284633 | 9519.9ms | 532959 | 30 | 1.26353e+08 | 721020 | 0.0457895 | 3.51202 | 1(Win) | true |
| Jsonifier | 693.396 | 0.511139 | 9317.92ms | 532959 | 160 | 2.24608e+09 | 733015 | 0.643425 | 3.56987 | 2(Loss) | true |
| Jsonifier (two-stage) | 646.189 | 0.473046 | 10041.2ms | 532959 | 80 | 1.10756e+09 | 786565 | 0.188756 | 3.83124 | 3(Loss) | true |
| simdjson (ondemand) | 587.123 | 0.110855 | 5472.68ms | 532959 | 320 | 2.94708e+08 | 865694 | 1.68557 | 4.21665 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 902.367 | 0.260694 | 8985.93ms | 532959 | 40 | 8.6247e+07 | 563262 | 0.761269 | 2.74352 | 1(Win) | true |
| Jsonifier | 888.447 | 0.165163 | 9243.91ms | 532959 | 160 | 1.42847e+08 | 572088 | 0.812589 | 2.78648 | 2(Loss) | true |
| Jsonifier (two-stage) | 804.487 | 0.331714 | 10074.9ms | 532959 | 30 | 1.31765e+08 | 631793 | 0.323405 | 3.07729 | 3(Loss) | true |
| simdjson (ondemand) | 749.627 | 0.717704 | 5197.13ms | 532959 | 40 | 9.47214e+08 | 678030 | 0.0280145 | 3.30262 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3194.12 | 0.294013 | 8909.24ms | 565748 | 320 | 7.89271e+07 | 168916 | 0.348805 | 0.774591 | 1(Win) | true |
| Glaze | 2061.91 | 0.318836 | 6761.9ms | 565748 | 160 | 1.11369e+08 | 261670 | 0.193571 | 1.20021 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9590.76 | 0.236448 | 5691.94ms | 565748 | 2560 | 4.52951e+07 | 56256.2 | 0.331056 | 0.257999 | 1(Win) | true |
| Glaze | 3784.33 | 0.223914 | 7266.59ms | 565748 | 320 | 3.26122e+07 | 142572 | 0.515101 | 0.654035 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 842.407 | 0.214423 | 5342.68ms | 704785 | 80 | 2.34155e+08 | 797875 | 1.09377 | 2.93882 | 1(Win) | true |
| Jsonifier | 814.441 | 0.173064 | 5317.59ms | 704785 | 80 | 1.63192e+08 | 825272 | 0.796074 | 3.03977 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 801.826 | 0.20846 | 5325.55ms | 704785 | 160 | 4.88562e+08 | 838256 | 0.673331 | 3.08759 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 801.398 | 0.316678 | 5399.25ms | 704785 | 160 | 1.12868e+09 | 838704 | 0.619345 | 3.08922 | 3(Tie) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1065.98 | 0.357508 | 10031.4ms | 704785 | 40 | 2.03259e+08 | 630535 | 0.921663 | 2.32248 | 1(Win) | true |
| simdjson (ondemand) | 1010.67 | 0.26225 | 5236.66ms | 704785 | 30 | 9.12521e+07 | 665037 | 0.243004 | 2.44953 | 2(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 989.628 | 0.212048 | 5255.29ms | 704785 | 160 | 3.31862e+08 | 679180 | 0.297009 | 2.50163 | 3(Tie) | true |
| Jsonifier STATISTICAL TIE | 977.079 | 0.658976 | 5323.64ms | 704785 | 40 | 8.21965e+08 | 687902 | 0.257846 | 2.53373 | 3(Tie) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4207.26 | 0.137177 | 9849.92ms | 824646 | 2560 | 1.68322e+08 | 186925 | 0.103717 | 0.588352 | 1(Win) | true |
| Glaze | 2192.44 | 0.302539 | 9384.22ms | 824646 | 80 | 9.42179e+07 | 358708 | 0.276054 | 1.12895 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4138.01 | 0.263345 | 9764.51ms | 824646 | 320 | 8.01594e+07 | 190054 | 0.552042 | 0.598215 | 1(Win) | true |
| Glaze | 3832.57 | 0.400635 | 5181.04ms | 824646 | 80 | 5.40684e+07 | 205200 | 0.0768133 | 0.645827 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1227.17 | 0.229462 | 209.12ms | 2632 | 4890 | 107720 | 2045.42 | 0.284851 | 1.98785 | 1(Win) | true |
| Jsonifier (two-stage) | 1114.19 | 0.128651 | 231.294ms | 2632 | 320 | 2687.99 | 2252.81 | 0.318031 | 2.19332 | 2(Loss) | true |
| Glaze | 904.653 | 0.261222 | 281.714ms | 2632 | 4890 | 256883 | 2774.62 | 0.23611 | 2.70839 | 3(Loss) | true |
| simdjson (ondemand) | 791.645 | 0.375844 | 320.771ms | 2632 | 1280 | 181776 | 3170.7 | 0.321741 | 3.09818 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1474.58 | 0.347891 | 200.412ms | 2632 | 2560 | 89776.2 | 1702.23 | 0.103372 | 1.6505 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 1469.23 | 0.285858 | 207.317ms | 2632 | 4890 | 116628 | 1708.43 | 0.102285 | 1.65811 | 1(Tie) | true |
| simdjson (ondemand) | 1276.31 | 0.445107 | 229.41ms | 2632 | 30 | 2298.85 | 1966.67 | 0.337838 | 1.90912 | 3(Loss) | true |
| Jsonifier DID NOT CONVERGE | 943.248 | 11.3133 | 265.603ms | 2632 | 640 | 5.80067e+07 | 2661.09 | 6.79181 | 2.53237 | -(Loss) | false |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9096.52 | 0.612826 | 31.4123ms | 2632 | 640 | 1830.11 | 275.938 | 0.563063 | 0.246705 | 1(Win) | true |
| Glaze | 3383.41 | 0.748369 | 77.3103ms | 2632 | 2560 | 78910.1 | 741.875 | 0.137087 | 0.697495 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10450.1 | 0.403511 | 27.5344ms | 2632 | 2560 | 2404.81 | 240.195 | 0.21097 | 0.210081 | 1(Win) | true |
| Glaze | 4066.95 | 0.220858 | 65.8085ms | 2632 | 1280 | 2378.32 | 617.188 | 0.17753 | 0.579423 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1407.54 | 0.36872 | 234.851ms | 3370 | 30 | 2126.44 | 2283.33 | 0.291121 | 1.75288 | 1(Win) | true |
| Jsonifier (two-stage) | 1308.23 | 0.374567 | 252.985ms | 3370 | 30 | 2540.23 | 2456.67 | 0 | 1.86578 | 2(Loss) | true |
| Glaze | 1122.26 | 0.188862 | 305.337ms | 3370 | 80 | 2340.19 | 2863.75 | 0.04363 | 2.17913 | 3(Loss) | true |
| simdjson (ondemand) | 993.337 | 0.43955 | 326.981ms | 3370 | 4890 | 988989 | 3235.44 | 0.210828 | 2.47073 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1902.41 | 0.162591 | 201.926ms | 3370 | 160 | 1207.15 | 1689.38 | 0.110865 | 1.28078 | 1(Win) | true |
| Glaze | 1795.78 | 0.110048 | 211.869ms | 3370 | 320 | 1241.28 | 1789.69 | 0.052356 | 1.35621 | 2(Loss) | true |
| Jsonifier (two-stage) | 1700.47 | 0.456252 | 219.624ms | 3370 | 40 | 2974.36 | 1890 | 0 | 1.43228 | 3(Loss) | true |
| simdjson (ondemand) | 1604.94 | 0.217147 | 231.367ms | 3370 | 80 | 1512.66 | 2002.5 | 0.124688 | 1.52091 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9299.5 | 0.410064 | 41.3921ms | 3643 | 2560 | 6008.18 | 373.594 | 1.078 | 0.249586 | 1(Win) | true |
| Glaze | 3250.4 | 0.377891 | 111.491ms | 3682 | 4890 | 81495.9 | 1080.31 | 0.231418 | 0.74151 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9988.82 | 0.804106 | 38.8438ms | 3643 | 320 | 2503.04 | 347.812 | 0.0897666 | 0.228958 | 1(Win) | true |
| Glaze | 3775.73 | 0.554387 | 108.952ms | 3682 | 80 | 2126.58 | 930 | 0 | 0.635433 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 241.459 | 0.0957013 | 1976.21ms | 4953 | 4890 | 1.71394e+06 | 19562.6 | 0.0776238 | 10.2366 | 1(Win) | true |
| Jsonifier | 233.673 | 0.285321 | 2079.75ms | 4953 | 640 | 2.12896e+06 | 20214.4 | 0.178099 | 10.5795 | 2(Loss) | true |
| simdjson (ondemand) | 180.479 | 0.208915 | 2709.53ms | 4953 | 1280 | 3.82676e+06 | 26172.3 | 0.243284 | 13.7038 | 3(Loss) | true |
| Glaze | 172.137 | 0.312095 | 2782.06ms | 4953 | 320 | 2.347e+06 | 27440.6 | 0.0068334 | 14.3664 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 268.345 | 0.0556605 | 1921.52ms | 4953 | 40 | 3839.74 | 17602.5 | 0.0804163 | 9.21245 | 1(Win) | true |
| Jsonifier | 261.21 | 0.070566 | 2026.84ms | 4953 | 30 | 4885.06 | 18083.3 | 0.129199 | 9.46418 | 2(Loss) | true |
| simdjson (ondemand) | 194.847 | 0.126446 | 2652.25ms | 4953 | 2560 | 2.40549e+06 | 24242.4 | 0.0842016 | 12.6923 | 3(Loss) | true |
| Glaze | 184.038 | 0.137522 | 2769.02ms | 4953 | 2560 | 3.18937e+06 | 25666.1 | 0.0422923 | 13.4379 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1409.58 | 0.118578 | 316.397ms | 4630 | 160 | 2207.55 | 3132.5 | 0.119856 | 1.74207 | 1(Win) | true |
| Glaze | 885.76 | 0.221967 | 532.993ms | 4630 | 40 | 4897.44 | 4985 | 0.166889 | 2.78222 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1469.39 | 0.0815997 | 305.87ms | 4630 | 80 | 481.013 | 3005 | 0.166667 | 1.67097 | 1(Win) | true |
| Glaze | 956.256 | 0.0925818 | 484.035ms | 4630 | 80 | 1462.03 | 4617.5 | 0.216099 | 2.57459 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 597.795 | 0.0710294 | 2058.5ms | 11902 | 40 | 7275.64 | 18987.5 | 0.397797 | 4.13571 | 1(Win) | true |
| Jsonifier | 568.424 | 0.182393 | 2041.85ms | 11902 | 1280 | 1.69793e+06 | 19968.6 | 0.280127 | 4.34927 | 2(Loss) | true |
| simdjson (ondemand) | 429.35 | 0.133036 | 2688.86ms | 11902 | 2560 | 3.1666e+06 | 26436.8 | 0.0903619 | 5.76003 | 3(Loss) | true |
| Glaze | 397.014 | 0.066033 | 2928.9ms | 11902 | 40 | 14256.4 | 28590 | 0.105042 | 6.22742 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 637.542 | 0.556821 | 1972.75ms | 11902 | 160 | 1.57244e+06 | 17803.8 | 0.224168 | 3.87873 | 1(Win) | true |
| Jsonifier | 599.323 | 0.127258 | 2027.41ms | 11902 | 2560 | 1.48706e+06 | 18939.1 | 0.107754 | 4.12513 | 2(Loss) | true |
| simdjson (ondemand) | 461.971 | 0.577616 | 2700.07ms | 11902 | 30 | 604241 | 24570 | 0.0135648 | 5.35226 | 3(Loss) | true |
| Glaze | 420.532 | 0.159631 | 2880.25ms | 11902 | 1280 | 2.3762e+06 | 26991.1 | 0.157789 | 5.88167 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4110.59 | 0.2185 | 356.712ms | 14795 | 40 | 2250 | 3432.5 | 0.0728863 | 0.597742 | 1(Win) | true |
| Glaze | 2498.75 | 0.220332 | 578.545ms | 14795 | 30 | 4643.68 | 5646.67 | 0.0589971 | 0.988451 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4174.44 | 0.219758 | 355.038ms | 14795 | 30 | 1655.17 | 3380 | 0.0985222 | 0.587415 | 1(Win) | true |
| Glaze | 2703.64 | 0.837637 | 543.76ms | 14795 | 320 | 611497 | 5218.75 | 0.760637 | 0.911391 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 669.346 | 0.199786 | 475.591ms | 3223 | 4890 | 411586 | 4592.09 | 0.112752 | 3.66088 | 1(Win) | true |
| Jsonifier (two-stage) | 561.635 | 0.211831 | 606.949ms | 3223 | 4890 | 657204 | 5472.76 | 0.0504705 | 4.36777 | 2(Loss) | true |
| Glaze | 488.472 | 0.225275 | 638.123ms | 3223 | 2560 | 514406 | 6292.46 | 0.162287 | 5.02961 | 3(Loss) | true |
| simdjson (ondemand) | 465.172 | 0.160691 | 671.813ms | 3223 | 4890 | 551298 | 6607.65 | 0.348104 | 5.2982 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 871.66 | 0.149174 | 421.932ms | 3223 | 80 | 2213.61 | 3526.25 | 0.106232 | 2.8182 | 1(Win) | true |
| Jsonifier (two-stage) | 724.63 | 0.176126 | 497.69ms | 3223 | 4890 | 272925 | 4241.74 | 0.0418847 | 3.39444 | 2(Loss) | true |
| Glaze | 619.637 | 0.353025 | 582.903ms | 3223 | 1280 | 392525 | 4960.47 | 0.0629584 | 3.97397 | 3(Loss) | true |
| simdjson (ondemand) | 543.055 | 0.200462 | 657.552ms | 3223 | 30 | 3862.07 | 5660 | 0.592417 | 4.54009 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7775.35 | 0.338671 | 43.2426ms | 3223 | 320 | 573.57 | 395.312 | 0.716561 | 0.296579 | 1(Win) | true |
| Glaze | 2527.84 | 0.168541 | 133.964ms | 3223 | 320 | 1343.95 | 1215.94 | 0.283505 | 0.957721 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8410.27 | 0.514662 | 40.1199ms | 3223 | 640 | 2264.26 | 365.469 | 0.29838 | 0.271495 | 1(Win) | true |
| Glaze | 3066.03 | 0.175216 | 137.914ms | 3223 | 80 | 246.835 | 1002.5 | 0 | 0.78693 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1031.2 | 0.175432 | 558.973ms | 5839 | 40 | 3589.74 | 5400 | 0.184843 | 2.37636 | 1(Win) | true |
| Jsonifier (two-stage) | 995.264 | 0.201866 | 574.769ms | 5839 | 40 | 5102.56 | 5595 | 0.0297796 | 2.46407 | 2(Loss) | true |
| simdjson (ondemand) | 830.578 | 0.0665825 | 687.842ms | 5839 | 160 | 3188.29 | 6704.38 | 0.620715 | 2.96752 | 3(Loss) | true |
| Glaze | 747.725 | 0.212056 | 747.329ms | 5839 | 2560 | 638461 | 7447.27 | 0.16652 | 3.28821 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1293.78 | 0.274126 | 507.186ms | 5839 | 640 | 89091.5 | 4304.06 | 0.0725531 | 1.90118 | 1(Win) | true |
| Jsonifier (two-stage) | 1237.45 | 0.137816 | 524.251ms | 5839 | 40 | 1538.46 | 4500 | 0.074129 | 1.98661 | 2(Loss) | true |
| simdjson (ondemand) | 986.449 | 0.141121 | 662.485ms | 5839 | 40 | 2538.46 | 5645 | 0.382353 | 2.49368 | 3(Loss) | true |
| Glaze | 934.803 | 0.321635 | 697.302ms | 5839 | 1280 | 469867 | 5956.88 | 0.146674 | 2.63616 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7269.73 | 0.575565 | 94.9083ms | 6938 | 2560 | 70252.4 | 910.156 | 0.171969 | 0.330126 | 1(Win) | true |
| Glaze | 3632.05 | 0.138927 | 185.67ms | 6960 | 320 | 2062.7 | 1827.5 | 0.136612 | 0.671333 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7924.06 | 0.914686 | 97.9119ms | 6938 | 40 | 2333.33 | 835 | 0.199203 | 0.302212 | 1(Win) | true |
| Glaze | 4404.51 | 0.279492 | 154.212ms | 6960 | 4890 | 86750 | 1506.99 | 0.0620601 | 0.551523 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1174.14 | 0.211024 | 403.836ms | 4857 | 80 | 5544.3 | 3945 | 0.0633312 | 2.09507 | 1(Win) | true |
| Jsonifier (two-stage) | 965.502 | 0.146636 | 496.448ms | 4857 | 160 | 7918.24 | 4797.5 | 0.233949 | 2.54674 | 2(Loss) | true |
| Glaze | 919.047 | 0.185258 | 520.623ms | 4857 | 40 | 3487.18 | 5040 | 0.198807 | 2.67588 | 3(Loss) | true |
| simdjson (ondemand) | 723.71 | 0.228466 | 645.448ms | 4857 | 2560 | 547382 | 6400.35 | 0.285422 | 3.40514 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1680.92 | 0.156798 | 319.701ms | 4857 | 160 | 2987.03 | 2755.62 | 0.022686 | 1.45669 | 1(Win) | true |
| Glaze | 1413 | 0.418439 | 386.102ms | 4857 | 320 | 60209.6 | 3278.12 | 0.549867 | 1.73924 | 2(Loss) | true |
| Jsonifier (two-stage) | 1294.81 | 0.373815 | 413.442ms | 4857 | 1280 | 228900 | 3577.34 | 0.637965 | 1.89649 | 3(Loss) | true |
| simdjson (ondemand) | 988.3 | 0.203612 | 514.603ms | 4857 | 4890 | 445320 | 4686.83 | 0.0034547 | 2.49042 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6617.14 | 0.684948 | 61.9129ms | 4857 | 30 | 689.655 | 700 | 0.473934 | 0.358809 | 1(Win) | true |
| Glaze | 2672.31 | 0.505025 | 164.287ms | 4857 | 30 | 2298.85 | 1733.33 | 0 | 0.913767 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9727.49 | 0.287654 | 51.1516ms | 4857 | 4890 | 9174.57 | 476.176 | 0.124043 | 0.239705 | 1(Win) | true |
| Glaze | 2226.92 | 0.27581 | 148.688ms | 4857 | 80 | 2632.91 | 2080 | 0.361882 | 1.09375 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1371.08 | 0.323494 | 480.167ms | 6701 | 2560 | 582005 | 4660.98 | 0.557054 | 1.79392 | 1(Win) | true |
| Jsonifier (two-stage) | 1253.05 | 0.297865 | 529.647ms | 6701 | 40 | 9230.77 | 5100 | 0.327869 | 1.9659 | 2(Loss) | true |
| Glaze | 1176.36 | 0.212426 | 558.392ms | 6701 | 40 | 5326.92 | 5432.5 | 0.169023 | 2.09026 | 3(Loss) | true |
| simdjson (ondemand) | 1021.5 | 0.528503 | 650.294ms | 6701 | 640 | 699650 | 6256.09 | 0.403731 | 2.41349 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1860.26 | 0.0778956 | 389.546ms | 6701 | 320 | 2291.44 | 3435.31 | 0.226901 | 1.32012 | 1(Win) | true |
| Glaze | 1763.22 | 0.0939449 | 409.754ms | 6701 | 160 | 1854.95 | 3624.38 | 0.120565 | 1.39291 | 2(Loss) | true |
| Jsonifier (two-stage) | 1567.49 | 0.26025 | 452.55ms | 6701 | 2560 | 288199 | 4076.95 | 0.109108 | 1.56585 | 3(Loss) | true |
| simdjson (ondemand) | 1355.01 | 0.257053 | 526.009ms | 6701 | 80 | 11757.9 | 4716.25 | 0.132696 | 1.81781 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7441.24 | 0.214785 | 99.9667ms | 7376 | 640 | 2638.4 | 945.312 | 0.132406 | 0.322943 | 1(Win) | true |
| Glaze | 2893.29 | 0.226632 | 240.88ms | 7376 | 80 | 2428.8 | 2431.25 | 0.0513875 | 0.84669 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7634.63 | 0.420727 | 104.563ms | 7376 | 2560 | 38468.6 | 921.367 | 0.0127205 | 0.313867 | 1(Win) | true |
| Glaze | 3473.73 | 0.342408 | 209.334ms | 7376 | 40 | 1923.08 | 2025 | 0.0823723 | 0.706311 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1181.52 | 0.342203 | 140.512ms | 1691 | 4890 | 106680 | 1364.91 | 0.0753713 | 2.05186 | 1(Win) | true |
| Glaze | 1062.22 | 0.530323 | 168.368ms | 1691 | 1280 | 82975.7 | 1518.2 | 0.139132 | 2.28496 | 2(Loss) | true |
| Jsonifier (two-stage) | 1010.02 | 0.473215 | 164.995ms | 1691 | 30 | 1712.64 | 1596.67 | 0.4158 | 2.39854 | 3(Loss) | true |
| simdjson (ondemand) | 641.537 | 0.196929 | 265.807ms | 1691 | 80 | 1960.44 | 2513.75 | 0.349301 | 3.81251 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1589.56 | 0.144166 | 127.38ms | 1691 | 640 | 1369.11 | 1014.53 | 0.107692 | 1.51668 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1341.09 | 0.232586 | 146.92ms | 1691 | 160 | 1251.57 | 1202.5 | 0.208333 | 1.80254 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1340.16 | 0.485276 | 162.255ms | 1691 | 30 | 1022.99 | 1203.33 | 0 | 1.81171 | 2(Tie) | true |
| simdjson (ondemand) | 756.508 | 0.387958 | 248.848ms | 1691 | 1280 | 87546.7 | 2131.72 | 0.160995 | 3.22892 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9730.52 | 0.443439 | 23.7281ms | 1996 | 640 | 481.612 | 195.625 | 0.476948 | 0.219316 | 1(Win) | true |
| Glaze | 3377.22 | 0.569204 | 59.4538ms | 1996 | 4890 | 50332.4 | 563.64 | 0.24445 | 0.688241 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9517.67 | 0 | 20.3717ms | 1996 | 40 | 0 | 200 | 0 | 0.180724 | 1(Win) | true |
| Glaze | 4394.88 | 0.608417 | 47.4232ms | 1996 | 320 | 2222.18 | 433.125 | 0 | 0.524209 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1278.78 | 0.172442 | 172.393ms | 2158 | 160 | 1232.31 | 1609.38 | 0.03885 | 1.90011 | 1(Win) | true |
| Jsonifier | 1263.36 | 0.265014 | 168.745ms | 2158 | 4890 | 91137.7 | 1629.02 | 1.16398 | 1.92488 | 2(Loss) | true |
| Jsonifier (two-stage) | 1202.21 | 0.209572 | 178.59ms | 2158 | 160 | 2059.36 | 1711.88 | 0.182882 | 2.02119 | 3(Loss) | true |
| simdjson (ondemand) | 808.16 | 0.224493 | 262.293ms | 2158 | 320 | 10458.4 | 2546.56 | 0.134804 | 3.02415 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1663.89 | 0.309344 | 149.97ms | 2158 | 160 | 2342.37 | 1236.88 | 0.253293 | 1.45493 | 1(Win) | true |
| Glaze | 1579.05 | 0.255754 | 164.587ms | 2158 | 30 | 333.333 | 1303.33 | 0 | 1.5333 | 2(Loss) | true |
| Jsonifier (two-stage) | 1455.72 | 0.246817 | 168.174ms | 2158 | 160 | 1948.11 | 1413.75 | 0.440141 | 1.66781 | 3(Loss) | true |
| simdjson (ondemand) | 924.438 | 0.114173 | 262.222ms | 2158 | 320 | 2067.4 | 2226.25 | 0.168161 | 2.63803 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8361.7 | 1.07554 | 36.5173ms | 2866 | 160 | 1977.59 | 326.875 | 0.191571 | 0.270525 | 1(Win) | true |
| Glaze | 3119.65 | 0.397486 | 91.5697ms | 2866 | 4890 | 59305.6 | 876.135 | 0.124437 | 0.765806 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10454.3 | 1.44504 | 29.6029ms | 2866 | 2560 | 36539.5 | 261.445 | 0.253353 | 0.20811 | 1(Win) | true |
| Glaze | 4072.33 | 0.188709 | 71.3445ms | 2866 | 1280 | 2053.36 | 671.172 | 0.934041 | 0.578928 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1270.6 | 0.186642 | 338.342ms | 4390 | 40 | 1512.82 | 3295 | 0.151976 | 1.92466 | 1(Win) | true |
| Jsonifier (two-stage) | 1060.24 | 0.142417 | 412.512ms | 4390 | 80 | 2530.06 | 3948.75 | 0.095057 | 2.31445 | 2(Loss) | true |
| Glaze | 795.559 | 0.14731 | 555.071ms | 4390 | 40 | 2403.85 | 5262.5 | 0.142315 | 3.09275 | 3(Loss) | true |
| simdjson (ondemand) | 627.093 | 0.0932355 | 677.047ms | 4390 | 80 | 3099.68 | 6676.25 | 0.205531 | 3.93419 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1483.96 | 0.174898 | 336.482ms | 4390 | 80 | 1947.78 | 2821.25 | 0.044287 | 1.64927 | 1(Win) | true |
| Jsonifier (two-stage) | 1190.84 | 0.225586 | 405.136ms | 4390 | 4890 | 307578 | 3515.69 | 0.206575 | 2.06182 | 2(Loss) | true |
| Glaze | 918.372 | 0.13344 | 520.113ms | 4390 | 80 | 2960.44 | 4558.75 | 0.247389 | 2.67949 | 3(Loss) | true |
| simdjson (ondemand) | 659.106 | 0.202685 | 710.412ms | 4390 | 4890 | 810531 | 6351.98 | 0.0425491 | 3.73881 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8598.98 | 0.398816 | 52.5891ms | 4390 | 320 | 1206.5 | 486.875 | 0 | 0.272032 | 1(Win) | true |
| Glaze | 2656.73 | 0.53004 | 164.251ms | 4390 | 2560 | 178604 | 1575.86 | 0.340909 | 0.913891 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9187.19 | 0.304796 | 49.4669ms | 4390 | 1280 | 2469.4 | 455.703 | 0.39276 | 0.253614 | 1(Win) | true |
| Glaze | 3079.47 | 0.142821 | 140.21ms | 4390 | 640 | 2412.93 | 1359.53 | 0.288151 | 0.784867 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2249.95 | 0.174434 | 417.804ms | 9378 | 40 | 1923.08 | 3975 | 0.125628 | 1.09039 | 1(Win) | true |
| Jsonifier (two-stage) | 2040.36 | 0.192071 | 453.48ms | 9378 | 30 | 2126.44 | 4383.33 | 0.0761035 | 1.20453 | 2(Loss) | true |
| Glaze | 1395.52 | 0.0841646 | 654.289ms | 9378 | 80 | 2327.53 | 6408.75 | 0.0584795 | 1.76234 | 3(Loss) | true |
| simdjson (ondemand) | 1288.7 | 0.177229 | 704.776ms | 9378 | 40 | 6051.28 | 6940 | 0.774443 | 1.91319 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2532.69 | 0.339625 | 396.478ms | 9378 | 1280 | 184105 | 3531.25 | 0.0619086 | 0.970096 | 1(Win) | true |
| Jsonifier (two-stage) | 2301.89 | 0.431871 | 447.561ms | 9378 | 320 | 90097.1 | 3885.31 | 0.185334 | 1.06804 | 2(Loss) | true |
| Glaze | 1693.05 | 0.164467 | 589.615ms | 9378 | 40 | 3019.23 | 5282.5 | 0.11055 | 1.45428 | 3(Loss) | true |
| simdjson (ondemand) | 1386.06 | 0.765941 | 723.222ms | 9378 | 160 | 390811 | 6452.5 | 0.174048 | 1.77827 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10915.8 | 0.392547 | 103.578ms | 11521 | 4890 | 76340.9 | 1006.54 | 0.0445108 | 0.220597 | 1(Win) | true |
| Glaze | 3659.51 | 0.204491 | 318.585ms | 11521 | 4890 | 184328 | 3002.39 | 0.707603 | 0.670378 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12521.1 | 0.133064 | 93.0572ms | 11521 | 1280 | 1745.11 | 877.5 | 0.0533903 | 0.191424 | 1(Win) | true |
| Glaze | 4348.53 | 0.376346 | 265.345ms | 11521 | 30 | 2712.64 | 2526.67 | 0.26455 | 0.56178 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1441.91 | 0.238615 | 312.066ms | 4669 | 4890 | 265507 | 3088.06 | 0.120652 | 1.70127 | 1(Win) | true |
| Jsonifier (two-stage) | 1068.89 | 0.21201 | 423.301ms | 4669 | 4890 | 381419 | 4165.73 | 0.140847 | 2.30036 | 2(Loss) | true |
| Glaze | 881.142 | 0.183327 | 512.261ms | 4669 | 30 | 2574.71 | 5053.33 | 0.459619 | 2.79249 | 3(Loss) | true |
| simdjson (ondemand) | 791.065 | 0.0904661 | 581.35ms | 4669 | 80 | 2074.37 | 5628.75 | 0.0666667 | 3.11356 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1634.02 | 0.25445 | 301.087ms | 4669 | 40 | 1923.08 | 2725 | 0.183824 | 1.50185 | 1(Win) | true |
| Jsonifier (two-stage) | 1143.67 | 0.118974 | 411.561ms | 4669 | 30 | 643.678 | 3893.33 | 0.0856898 | 2.14891 | 2(Loss) | true |
| Glaze | 983.208 | 0.0792564 | 486.715ms | 4669 | 160 | 2061.32 | 4528.75 | 0.412314 | 2.50313 | 3(Loss) | true |
| simdjson (ondemand) | 891.879 | 0.132 | 527.737ms | 4669 | 40 | 1737.18 | 4992.5 | 0.0833889 | 2.75827 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12531.8 | 0.553533 | 39.2102ms | 4669 | 640 | 2475.65 | 355.312 | 0.619469 | 0.181542 | 1(Win) | true |
| Glaze | 2719.21 | 0.382162 | 170.339ms | 4669 | 80 | 3132.91 | 1637.5 | 0 | 0.897665 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14614 | 0.274436 | 34.0491ms | 4669 | 640 | 447.477 | 304.688 | 0.102459 | 0.154433 | 1(Win) | true |
| Glaze | 3181.92 | 0.10012 | 144.994ms | 4669 | 160 | 314.072 | 1399.38 | 0.222816 | 0.761756 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1854.06 | 0.182054 | 425.551ms | 7932 | 30 | 1655.17 | 4080 | 0.244499 | 1.3249 | 1(Win) | true |
| Jsonifier (two-stage) | 1731.26 | 0.088446 | 451.151ms | 7932 | 160 | 2389.54 | 4369.38 | 0.0143062 | 1.42002 | 2(Loss) | true |
| Glaze | 1235.86 | 0.171972 | 623.313ms | 7932 | 4890 | 541821 | 6120.9 | 0.968207 | 1.99395 | 3(Loss) | true |
| simdjson (ondemand) | 769.537 | 0.139245 | 606.078ms | 7932 | 30 | 5620.69 | 9830 | 0.169837 | 3.20551 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2013.52 | 0.104544 | 399.424ms | 7932 | 160 | 2468.16 | 3756.88 | 0.215803 | 1.22136 | 1(Win) | true |
| Jsonifier (two-stage) | 1843.51 | 0.142311 | 446.444ms | 7932 | 30 | 1022.99 | 4103.33 | 0.404531 | 1.332 | 2(Loss) | true |
| simdjson (ondemand) | 1438.13 | 0.149138 | 538.655ms | 7932 | 40 | 2461.54 | 5260 | 0.252845 | 1.71129 | 3(Loss) | true |
| Glaze | 1381.65 | 0.126644 | 582.694ms | 7932 | 40 | 1923.08 | 5475 | 0.0912409 | 1.78077 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9800.59 | 0.107105 | 96.1506ms | 9249 | 640 | 594.679 | 900 | 0 | 0.24454 | 1(Win) | true |
| Glaze | 3254.81 | 0.409226 | 271.437ms | 9249 | 30 | 3689.66 | 2710 | 0.367647 | 0.751879 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10906.4 | 0.277082 | 84.9014ms | 9249 | 160 | 803.459 | 808.75 | 0.154321 | 0.220453 | 1(Win) | true |
| Glaze | 3755.54 | 0.24365 | 240.21ms | 9249 | 4890 | 160134 | 2348.67 | 0.209952 | 0.651322 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 230.703 | 0.156597 | 1975.51ms | 4604 | 2560 | 2.27389e+06 | 19031.9 | 0.579931 | 10.7148 | 1(Win) | true |
| Jsonifier (two-stage) | 223.257 | 0.117764 | 2040.02ms | 4604 | 30 | 16092 | 19666.7 | 0.35467 | 11.0767 | 2(Loss) | true |
| simdjson (ondemand) | 182.794 | 0.103197 | 2495.68ms | 4604 | 4890 | 3.00464e+06 | 24020.1 | 0.23014 | 13.5269 | 3(Loss) | true |
| Glaze | 151.517 | 0.332878 | 3061.57ms | 4604 | 320 | 2.97762e+06 | 28978.4 | 0.179767 | 16.3206 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 260.925 | 0.110539 | 1901.15ms | 4604 | 40 | 13839.7 | 16827.5 | 0.133531 | 9.47113 | 1(Win) | true |
| Jsonifier (two-stage) | 239.246 | 0.138392 | 2002.98ms | 4604 | 2560 | 1.65137e+06 | 18352.3 | 0.649762 | 10.3323 | 2(Loss) | true |
| simdjson (ondemand) | 201.102 | 0.144559 | 2392.25ms | 4604 | 30 | 29885.1 | 21833.3 | 0.471053 | 12.2926 | 3(Loss) | true |
| Glaze | 167.729 | 0.483976 | 2921.27ms | 4604 | 160 | 2.56817e+06 | 26177.5 | 0.423185 | 14.746 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1412.7 | 0.717011 | 229.46ms | 4918 | 40 | 22666.7 | 3320 | 0 | 1.73812 | 1(Win) | true |
| Glaze | 703.359 | 0.144676 | 638.449ms | 4604 | 80 | 6525.32 | 6242.5 | 0.0400641 | 3.50632 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2339.24 | 0.0871952 | 216.113ms | 4918 | 320 | 978.056 | 2005 | 0.0934288 | 1.04302 | 1(Win) | true |
| Glaze | 753.448 | 0.0862064 | 597.155ms | 4604 | 80 | 2018.99 | 5827.5 | 0.0428816 | 3.27217 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 837.17 | 0.185105 | 2141.82ms | 18245 | 1280 | 1.89455e+06 | 20784.1 | 0.161371 | 2.95285 | 1(Win) | true |
| Jsonifier | 778.566 | 0.165674 | 2246.12ms | 18245 | 2560 | 3.5095e+06 | 22348.5 | 0.0318013 | 3.17603 | 2(Loss) | true |
| simdjson (ondemand) | 711.939 | 0.140922 | 2551.79ms | 18245 | 30 | 35586.2 | 24440 | 0.0681477 | 3.47303 | 3(Loss) | true |
| Glaze | 545.213 | 0.170996 | 3249.3ms | 18245 | 1280 | 3.81188e+06 | 31913.8 | 0.901577 | 4.53689 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 935.913 | 0.520401 | 2056.21ms | 18245 | 160 | 1.49766e+06 | 18591.2 | 0.140996 | 2.64119 | 1(Win) | true |
| Jsonifier | 843.562 | 0.381321 | 2204.17ms | 18245 | 320 | 1.97964e+06 | 20626.6 | 0.441944 | 2.93092 | 2(Loss) | true |
| simdjson (ondemand) | 745.542 | 0.204831 | 2474.11ms | 18245 | 4890 | 1.11749e+07 | 23338.4 | 0.103412 | 3.31684 | 3(Loss) | true |
| Glaze | 602.186 | 0.461205 | 3149.8ms | 18245 | 160 | 2.84141e+06 | 28894.4 | 0.192142 | 4.10801 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6684.92 | 0.114381 | 365.079ms | 24893 | 160 | 2639.94 | 3551.25 | 0.210748 | 0.367375 | 1(Win) | true |
| Glaze | 2791.63 | 0.145394 | 854.624ms | 24579 | 30 | 4471.26 | 8396.67 | 0.316581 | 0.884118 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7089.16 | 0.167934 | 349.413ms | 24893 | 80 | 2530.06 | 3348.75 | 0.261976 | 0.346498 | 1(Win) | true |
| Glaze | 3190.28 | 0.285736 | 738.865ms | 24579 | 1280 | 564168 | 7347.42 | 0.0351012 | 0.772985 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 283.112 | 0.329122 | 422.608ms | 1219 | 1280 | 233784 | 4106.25 | 0.0342583 | 8.68088 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 280.566 | 0.343325 | 429.767ms | 1219 | 1280 | 259035 | 4143.52 | 0.332619 | 8.768 | 1(Tie) | true |
| simdjson (ondemand) | 195.712 | 0.12916 | 617.717ms | 1219 | 80 | 4708.86 | 5940 | 0.084246 | 12.5803 | 3(Loss) | true |
| Glaze | 174.641 | 0.199652 | 687.575ms | 1219 | 30 | 5298.85 | 6656.67 | 0.0500501 | 14.1225 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 356.262 | 0.109567 | 393.13ms | 1219 | 320 | 4090.52 | 3263.12 | 0.115053 | 6.89322 | 1(Win) | true |
| Jsonifier (two-stage) | 349.108 | 0.22036 | 366.565ms | 1219 | 40 | 2153.85 | 3330 | 0 | 7.02459 | 2(Loss) | true |
| simdjson (ondemand) | 301.369 | 0.144181 | 426.918ms | 1219 | 80 | 2474.68 | 3857.5 | 0.194805 | 8.14574 | 3(Loss) | true |
| Glaze | 269.728 | 0.12104 | 480.128ms | 1219 | 80 | 2177.22 | 4310 | 0.290867 | 9.11452 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1462.46 | 0.124959 | 103.563ms | 1251 | 1280 | 1330.12 | 815.781 | 0.115053 | 1.63482 | 1(Win) | true |
| Glaze | 709.846 | 0.397842 | 164.314ms | 1181 | 30 | 1195.4 | 1586.67 | 0.210526 | 3.41089 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1491.31 | 0.247829 | 83.624ms | 1251 | 160 | 628.931 | 800 | 0.470958 | 1.59695 | 1(Win) | true |
| Glaze | 761.167 | 0.152234 | 153.259ms | 1181 | 320 | 1623.73 | 1479.69 | 0.0211149 | 3.19077 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 479.878 | 0.184919 | 444.426ms | 2157 | 30 | 1885.06 | 4286.67 | 0.0777001 | 5.1108 | 1(Win) | true |
| Jsonifier | 456.452 | 0.147929 | 461.684ms | 2157 | 30 | 1333.33 | 4506.67 | 0.0740192 | 5.38039 | 2(Loss) | true |
| simdjson (ondemand) | 332.818 | 0.489021 | 665.836ms | 2157 | 640 | 584685 | 6180.78 | 0.395327 | 7.40426 | 3(Loss) | true |
| Glaze | 294.555 | 0.28719 | 752.056ms | 2157 | 2560 | 1.02978e+06 | 6983.67 | 0.0761282 | 8.3699 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 614.052 | 0.277157 | 362.987ms | 2157 | 30 | 2586.21 | 3350 | 0.0996016 | 3.99376 | 1(Win) | true |
| Jsonifier | 547.823 | 0.156408 | 401.511ms | 2157 | 80 | 2759.49 | 3755 | 0.132979 | 4.47903 | 2(Loss) | true |
| simdjson (ondemand) | 531.544 | 0.189612 | 415.706ms | 2157 | 40 | 2153.85 | 3870 | 0.259067 | 4.6205 | 3(Loss) | true |
| Glaze | 446.584 | 0.0804899 | 509.266ms | 2157 | 80 | 1099.68 | 4606.25 | 0.0813449 | 5.50267 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2493.09 | 0.221199 | 112.71ms | 2566 | 320 | 1508.52 | 981.562 | 0.0318269 | 0.965338 | 1(Win) | true |
| Glaze | 1318.7 | 0.404099 | 184.195ms | 2507 | 2560 | 137415 | 1813.05 | 0.00861883 | 1.84779 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2591.83 | 0.411974 | 96.9476ms | 2566 | 4890 | 73986.3 | 944.172 | 0.0571161 | 0.927353 | 1(Win) | true |
| Glaze | 1466.79 | 0.209388 | 167.234ms | 2507 | 4890 | 56962.4 | 1630 | 0.0815465 | 1.6578 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1561.52 | 0.346414 | 216.297ms | 3450 | 2560 | 136387 | 2107.03 | 0.129942 | 1.56262 | 1(Win) | true |
| Jsonifier (two-stage) | 1341.56 | 0.261277 | 253.514ms | 3450 | 80 | 3284.81 | 2452.5 | 0.101833 | 1.81359 | 2(Loss) | true |
| Glaze | 1056.24 | 0.355219 | 316.386ms | 3450 | 40 | 4897.44 | 3115 | 0.26824 | 2.31437 | 3(Loss) | true |
| simdjson (ondemand) | 1023.38 | 0.237562 | 328.337ms | 3450 | 40 | 2333.33 | 3215 | 0.0518135 | 2.39895 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1882.04 | 0.478842 | 212.922ms | 3450 | 4890 | 342669 | 1748.2 | 0.0247281 | 1.2942 | 1(Win) | true |
| Jsonifier (two-stage) | 1608.89 | 0.273704 | 245.118ms | 3450 | 80 | 2506.33 | 2045 | 0.122399 | 1.51911 | 2(Loss) | true |
| Glaze | 1338.15 | 0.1121 | 290.887ms | 3450 | 320 | 2431.03 | 2458.75 | 0 | 1.82856 | 3(Loss) | true |
| simdjson (ondemand) | 1205.19 | 0.357781 | 320.866ms | 3450 | 30 | 2862.07 | 2730 | 0.121951 | 2.02775 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7764.43 | 1.12987 | 32.1699ms | 3450 | 80 | 1833.86 | 423.75 | 2.10843 | 0.300308 | 1(Win) | true |
| Glaze | 3665.93 | 0.32677 | 91.1516ms | 3450 | 320 | 2752.35 | 897.5 | 0.77193 | 0.651389 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14895.8 | 0.263171 | 25.2691ms | 3450 | 4890 | 1652.33 | 220.879 | 0.37859 | 0.145198 | 1(Win) | true |
| Glaze | 4394.23 | 0.529418 | 72.4929ms | 3450 | 160 | 2514.15 | 748.75 | 0.503356 | 0.539877 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1609.31 | 0.176891 | 260.532ms | 4321 | 160 | 3282.63 | 2560.62 | 0.073278 | 1.52276 | 1(Win) | true |
| Jsonifier (two-stage) | 1492.72 | 0.114722 | 283.615ms | 4321 | 320 | 3209.64 | 2760.62 | 0.204174 | 1.64043 | 2(Loss) | true |
| simdjson (ondemand) | 1258.01 | 0.358138 | 343.482ms | 4321 | 2560 | 352323 | 3275.66 | 0.343425 | 1.94758 | 3(Loss) | true |
| Glaze | 1235.01 | 0.336484 | 342.996ms | 4321 | 30 | 3781.61 | 3336.67 | 0 | 1.98465 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1912.22 | 0.196461 | 256.384ms | 4321 | 160 | 2867.92 | 2155 | 0.0580383 | 1.27687 | 1(Win) | true |
| Jsonifier (two-stage) | 1771.57 | 0.958035 | 301.29ms | 4321 | 640 | 317831 | 2326.09 | 0.37082 | 1.3809 | 2(Loss) | true |
| Glaze | 1539.06 | 0.283286 | 308.812ms | 4321 | 40 | 2301.28 | 2677.5 | 0.217391 | 1.5906 | 3(Loss) | true |
| simdjson (ondemand) | 1491.7 | 0.207419 | 336.956ms | 4321 | 80 | 2626.58 | 2762.5 | 0 | 1.64425 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7233.87 | 0.441804 | 64.3328ms | 4654 | 4890 | 35931.9 | 613.558 | 0.0579184 | 0.326317 | 1(Win) | true |
| Glaze | 3564.98 | 0.639861 | 119.333ms | 4654 | 40 | 2538.46 | 1245 | 1.45119 | 0.677374 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11603.7 | 1.11764 | 41.5571ms | 4654 | 80 | 1462.03 | 382.5 | 0 | 0.19649 | 1(Win) | true |
| Glaze | 4978.23 | 0.188141 | 94.8967ms | 4654 | 320 | 900.372 | 891.562 | 0.105263 | 0.479591 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6204.07 | 0.196008 | 48.327ms | 2889 | 4890 | 3705.09 | 444.09 | 0.0817061 | 0.372504 | 1(Win) | true |
| Jsonifier | 6115.64 | 0.469382 | 54.2471ms | 2889 | 4890 | 21866.2 | 450.511 | 0.261566 | 0.378487 | 2(Loss) | true |
| simdjson (ondemand) | 4679.69 | 0.344322 | 63.4204ms | 2889 | 320 | 1315.05 | 588.75 | 0.422833 | 0.504152 | 3(Loss) | true |
| Glaze | 2706.12 | 0.300065 | 105.219ms | 2889 | 160 | 1493.32 | 1018.12 | 0.183824 | 0.889544 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 6931.23 | 0.628931 | 45.7653ms | 2889 | 40 | 250 | 397.5 | 0.210084 | 0.334528 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6912.21 | 0.210804 | 45.1441ms | 2889 | 640 | 451.853 | 398.594 | 0.117739 | 0.332878 | 1(Tie) | true |
| simdjson (ondemand) | 4950.13 | 0.707437 | 61.2358ms | 2889 | 4890 | 75813.7 | 556.585 | 0.526122 | 0.475257 | 3(Loss) | true |
| Glaze | 2874.86 | 0.426342 | 100.922ms | 2889 | 4890 | 81636.9 | 958.364 | 0.158228 | 0.836315 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7155.85 | 0.583918 | 55.6459ms | 3808 | 80 | 702.532 | 507.5 | 0 | 0.329491 | 1(Win) | true |
| Jsonifier | 6917.32 | 0.927957 | 56.5006ms | 3808 | 80 | 1898.73 | 525 | 0.478469 | 0.342033 | 2(Loss) | true |
| simdjson (ondemand) | 5375.16 | 0.503965 | 71.9608ms | 3808 | 160 | 1854.95 | 675.625 | 0.0924214 | 0.438575 | 3(Loss) | true |
| Glaze | 3291.47 | 0.302115 | 112.212ms | 3808 | 30 | 333.333 | 1103.33 | 0.301205 | 0.733745 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 7788.94 | 1.14103 | 51.6698ms | 3808 | 80 | 2264.24 | 466.25 | 0.26738 | 0.299616 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7625.39 | 0.708628 | 52.2002ms | 3808 | 160 | 1822.33 | 476.25 | 0.26178 | 0.30471 | 1(Tie) | true |
| simdjson (ondemand) | 5667.79 | 0.216278 | 80.68ms | 3808 | 2560 | 4916.21 | 640.742 | 0.373271 | 0.418076 | 3(Loss) | true |
| Glaze | 3498.22 | 0.261949 | 146.773ms | 3808 | 320 | 2366.38 | 1038.12 | 0.060241 | 0.688561 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1414.72 | 0.376343 | 200.7ms | 2889 | 80 | 4297.47 | 1947.5 | 0.128535 | 1.71935 | 1(Win) | true |
| simdjson (ondemand) | 1300.37 | 0.279651 | 222.635ms | 2889 | 80 | 2808.54 | 2118.75 | 0.176678 | 1.88124 | 2(Loss) | true |
| Glaze | 1171.16 | 0.430158 | 249.258ms | 2889 | 40 | 4096.15 | 2352.5 | 0.317797 | 2.08364 | 3(Loss) | true |
| Jsonifier (two-stage) | 1119.95 | 0.519167 | 251.392ms | 2889 | 1280 | 208796 | 2460.08 | 0.334565 | 2.18431 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1918.13 | 0.269308 | 162.034ms | 2889 | 4890 | 73172 | 1436.38 | 0.186381 | 1.26509 | 1(Win) | true |
| simdjson (ondemand) | 1623.44 | 0.329989 | 186.462ms | 2889 | 4890 | 153367 | 1697.12 | 0.327642 | 1.50093 | 2(Loss) | true |
| Glaze | 1492.81 | 0.214022 | 203.372ms | 2889 | 160 | 2496.46 | 1845.62 | 0.305707 | 1.63252 | 3(Loss) | true |
| Jsonifier (two-stage) | 1440.61 | 0.131943 | 210.708ms | 2889 | 320 | 2037.62 | 1912.5 | 0 | 1.69145 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7867.2 | 0.270943 | 39.7821ms | 2963 | 2560 | 2424.49 | 359.18 | 0.0761863 | 0.290693 | 1(Win) | true |
| Glaze | 3917.83 | 0.466298 | 87.8965ms | 2963 | 160 | 1809.75 | 721.25 | 0.345423 | 0.606227 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9479.61 | 0.139983 | 33.217ms | 2963 | 2560 | 445.729 | 298.086 | 0.223273 | 0.237382 | 1(Win) | true |
| Glaze | 4776.73 | 0.361651 | 63.4885ms | 2963 | 320 | 1464.64 | 591.562 | 0.158228 | 0.496926 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1626.09 | 0.334846 | 225.631ms | 3808 | 4890 | 273468 | 2233.33 | 0.408025 | 1.502 | 1(Win) | true |
| Jsonifier | 1563.24 | 0.183922 | 242.908ms | 3808 | 160 | 2920.99 | 2323.12 | 0.508565 | 1.56545 | 2(Loss) | true |
| Glaze | 1508.29 | 0.232636 | 244.77ms | 3808 | 4890 | 153421 | 2407.75 | 0.0233888 | 1.62059 | 3(Loss) | true |
| Jsonifier (two-stage) | 1451.91 | 0.187535 | 259.127ms | 3808 | 160 | 3520.44 | 2501.25 | 0.199501 | 1.68487 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1945.93 | 0.300581 | 206.059ms | 3808 | 80 | 2517.41 | 1866.25 | 0.201342 | 1.25415 | 1(Win) | true |
| Jsonifier (two-stage) | 1796.71 | 0.27402 | 224.176ms | 3808 | 80 | 2454.11 | 2021.25 | 0.185185 | 1.35461 | 2(Loss) | true |
| Glaze | 1721.64 | 0.124671 | 235.894ms | 3808 | 160 | 1106.53 | 2109.38 | 0.0888099 | 1.4202 | 3(Loss) | true |
| simdjson (ondemand) | 1135.76 | 0.209122 | 203.397ms | 3808 | 40 | 1788.46 | 3197.5 | 0.13048 | 2.16078 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6319.56 | 0.215402 | 69.7008ms | 4300 | 1280 | 2500.76 | 648.906 | 0.703201 | 0.374728 | 1(Win) | true |
| Glaze | 3333.67 | 0.246366 | 137.412ms | 4300 | 2560 | 23512.3 | 1230.12 | 0.130027 | 0.72596 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6776.46 | 0.537936 | 63.7146ms | 4300 | 4890 | 51820.4 | 605.153 | 0.200028 | 0.348491 | 1(Win) | true |
| Glaze | 4349.87 | 0.373208 | 97.7679ms | 4300 | 4890 | 60533.3 | 942.74 | 0.0904482 | 0.551385 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1490.87 | 0.231435 | 312.128ms | 4557 | 40 | 1820.51 | 2915 | 0.171821 | 1.64346 | 1(Win) | true |
| Jsonifier (two-stage) | 1331.05 | 0.173155 | 335.747ms | 4557 | 80 | 2556.96 | 3265 | 0 | 1.84165 | 2(Loss) | true |
| Glaze | 1314.7 | 0.165883 | 350.173ms | 4557 | 160 | 4810.93 | 3305.62 | 0.6574 | 1.86572 | 3(Loss) | true |
| simdjson (ondemand) | 1190.25 | 0.161543 | 369.473ms | 4557 | 80 | 2783.23 | 3651.25 | 0.239071 | 2.05987 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1936.35 | 0.123941 | 324.054ms | 4557 | 320 | 2476.1 | 2244.38 | 3.02457 | 1.26262 | -(Win) | false |
| Glaze | 1684.87 | 0.272355 | 317.339ms | 4557 | 4890 | 241327 | 2579.37 | 0.0245716 | 1.45298 | 2(Loss) | true |
| Jsonifier (two-stage) | 1650.86 | 0.2849 | 309.36ms | 4557 | 40 | 2250 | 2632.5 | 0.158028 | 1.481 | 3(Loss) | true |
| simdjson (ondemand) | 1270.73 | 0.258505 | 403.011ms | 4557 | 30 | 2344.83 | 3420 | 0.965251 | 1.93757 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9471.11 | 0.423463 | 50.8588ms | 4743 | 4890 | 20000.7 | 477.587 | 0.826529 | 0.246355 | 1(Win) | true |
| Glaze | 4487.87 | 0.820829 | 102.877ms | 4743 | 1280 | 87607.7 | 1007.89 | 0.0698107 | 0.534982 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17587.5 | 0.537961 | 29.1712ms | 4743 | 1280 | 2450.25 | 257.188 | 0.181928 | 0.125602 | 1(Win) | true |
| Glaze | 6648.82 | 0.363997 | 71.7227ms | 4743 | 320 | 1962.28 | 680.312 | 0.415129 | 0.354717 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1467.85 | 0.24173 | 366.85ms | 5312 | 80 | 5568.04 | 3451.25 | 0.254176 | 1.67253 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1461.37 | 0.276278 | 351.667ms | 5312 | 4890 | 448535 | 3466.54 | 0.0185607 | 1.68011 | 1(Tie) | true |
| Jsonifier (two-stage) | 1455.2 | 0.1702 | 356.23ms | 5312 | 80 | 2808.54 | 3481.25 | 0.107836 | 1.68709 | 3(Loss) | true |
| simdjson (ondemand) | 1397.01 | 0.105133 | 383.178ms | 5312 | 160 | 2325.47 | 3626.25 | 0.137694 | 1.75876 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1832.57 | 0.14108 | 320.88ms | 5312 | 160 | 2433.57 | 2764.38 | 0.293057 | 1.33706 | 1(Win) | true |
| Glaze | 1815.79 | 0.320793 | 328.789ms | 5312 | 2560 | 205057 | 2789.92 | 0.0952995 | 1.35046 | 2(Loss) | true |
| Jsonifier (two-stage) | 1788.5 | 0.264784 | 328.095ms | 5312 | 40 | 2250 | 2832.5 | 0.264085 | 1.37011 | 3(Loss) | true |
| simdjson (ondemand) | 1475.33 | 0.163366 | 399.938ms | 5312 | 80 | 2517.41 | 3433.75 | 0.328707 | 1.66371 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8233.01 | 0.16968 | 75.3144ms | 5865 | 1280 | 1700.94 | 679.375 | 0.229463 | 0.288983 | 1(Win) | true |
| Glaze | 4213.41 | 0.538603 | 137.669ms | 5865 | 40 | 2044.87 | 1327.5 | 0.0628141 | 0.580166 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11404 | 0.179132 | 52.9484ms | 5865 | 1280 | 988.052 | 490.469 | 0.0954806 | 0.204822 | 1(Win) | true |
| Glaze | 6038.65 | 0.187917 | 96.7727ms | 5865 | 640 | 1938.97 | 926.25 | 0.406504 | 0.39705 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22755.5 | 0.44776 | 1942.7ms | 466906 | 320 | 2.45655e+06 | 19567.8 | 0.231032 | 0.108639 | 1(Win) | true |
| simdjson (ondemand) | 22462.8 | 0.294725 | 2206.25ms | 466906 | 640 | 2.18446e+06 | 19822.8 | 0.00315283 | 0.110042 | 2(Loss) | true |
| Glaze | 1827.52 | 0.402555 | 6281.72ms | 466906 | 30 | 2.88605e+07 | 243650 | 0.0944869 | 1.35465 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24014 | 0.128614 | 1880.59ms | 466906 | 4890 | 2.78108e+06 | 18542.4 | 0.685775 | 0.102905 | 1(Win) | true |
| simdjson (ondemand) | 23073 | 0.14175 | 1967.65ms | 466906 | 4890 | 3.65935e+06 | 19298.5 | 0.134751 | 0.107132 | 2(Loss) | true |
| Glaze | 1787.47 | 0.323345 | 6352.55ms | 466906 | 40 | 2.59522e+07 | 249110 | 0.20918 | 1.38506 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3067.05 | 0.184016 | 5594.14ms | 699405 | 160 | 2.56239e+07 | 217474 | 0.160333 | 0.807107 | 1(Win) | true |
| Jsonifier | 2556.01 | 0.13511 | 6781.16ms | 699405 | 640 | 7.95583e+07 | 260955 | 0.444571 | 0.96829 | 2(Loss) | true |
| simdjson (ondemand) | 1776.4 | 0.0966635 | 5326.55ms | 767297 | 640 | 1.01473e+08 | 411930 | 0.871395 | 1.39349 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4370.26 | 0.206533 | 7929.47ms | 699405 | 1280 | 1.27184e+08 | 152624 | 0.415043 | 0.566399 | 1(Win) | true |
| Glaze | 3133.94 | 0.43593 | 5645.31ms | 699405 | 80 | 6.88653e+07 | 212832 | 0.0281991 | 0.789927 | 2(Loss) | true |
| simdjson (ondemand) | 1761.19 | 0.346243 | 5320.44ms | 767297 | 80 | 1.65563e+08 | 415486 | 0.763023 | 1.40499 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4339.17 | 0.102238 | 7220.2ms | 631514 | 1280 | 2.57745e+07 | 138796 | 0.375599 | 0.570437 | 1(Win) | true |
| Glaze | 2401.85 | 0.260529 | 6633.22ms | 631514 | 160 | 6.82821e+07 | 250748 | 0.826371 | 1.03065 | 2(Loss) | true |
