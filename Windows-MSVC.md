# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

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

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3087.58 | 0.570997 | 45.3257ms | 905 | 640 | 1630.45 | 279.531 | 0.280269 | 0.730489 | 1(Win) | true |
| Glaze | 2734.5 | 0.644095 | 34.1117ms | 905 | 320 | 1322.49 | 315.625 | 0 | 0.828684 | 2(Loss) | true |
| simdjson (ondemand) | 411.969 | 0.101926 | 264.073ms | 905 | 160 | 729.56 | 2095 | 0.178678 | 5.93841 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 815.183 | 0.260332 | 111.188ms | 905 | 320 | 2431.03 | 1058.75 | 0.0589971 | 2.97691 | 1(Win) | true |
| Glaze | 91.741 | 0.453442 | 1073.74ms | 905 | 2560 | 4.65857e+06 | 9407.73 | 0.350868 | 26.9083 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2082.84 | 0.47404 | 52.6715ms | 905 | 320 | 1234.72 | 414.375 | 0.151057 | 1.11219 | 1(Win) | true |
| Glaze | 594.2 | 0.550526 | 170.37ms | 905 | 40 | 2557.69 | 1452.5 | 0.403226 | 4.09964 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 986.564 | 0.226488 | 180.221ms | 1811 | 160 | 2515.33 | 1750.62 | 0.0357143 | 2.47239 | 1(Win) | true |
| Glaze | 542.156 | 0.0873396 | 325.463ms | 1811 | 160 | 1238.6 | 3185.62 | 0.0980008 | 4.52741 | 2(Loss) | true |
| simdjson (ondemand) | 384.929 | 0.162413 | 464.328ms | 1811 | 4890 | 259673 | 4486.81 | 0.0264136 | 6.39436 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 477.764 | 0.115889 | 395.412ms | 1997 | 80 | 1707.28 | 3986.25 | 0.34375 | 5.15665 | 1(Win) | true |
| Glaze | 139.012 | 0.387648 | 1253.51ms | 1798 | 2560 | 5.85311e+06 | 12334.9 | 0.156686 | 17.7683 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 899.669 | 0.152303 | 231.462ms | 1997 | 160 | 1663.13 | 2116.88 | 0.147842 | 2.71448 | 1(Win) | true |
| Glaze | 390.122 | 0.364818 | 450.636ms | 1798 | 1280 | 329110 | 4395.31 | 0.18163 | 6.30722 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1665.03 | 0.487306 | 78.2415ms | 1313 | 4890 | 65674.9 | 752.045 | 0.24134 | 1.43525 | 1(Win) | true |
| Glaze | 453.481 | 0.0987843 | 284.358ms | 1313 | 320 | 2380.88 | 2761.25 | 0.272356 | 5.36463 | 2(Loss) | true |
| simdjson (ondemand) | 328.655 | 0.192914 | 387.607ms | 1313 | 30 | 1620.69 | 3810 | 0.439367 | 7.4441 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 536.407 | 0.431529 | 246.705ms | 1313 | 1280 | 129889 | 2334.38 | 0.0334784 | 4.56355 | 1(Win) | true |
| Glaze | 130.844 | 0.133967 | 983.746ms | 1313 | 30 | 4931.03 | 9570 | 0 | 18.8494 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1459.2 | 0.321894 | 97.4279ms | 1313 | 320 | 2441.61 | 858.125 | 0.0728863 | 1.64538 | 1(Win) | true |
| Glaze | 751.305 | 0.525226 | 178ms | 1313 | 30 | 2298.85 | 1666.67 | 0 | 3.23889 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 781.661 | 0.207348 | 523.541ms | 4215 | 4890 | 555990 | 5142.56 | 0.00944998 | 3.15059 | 1(Win) | true |
| Glaze | 696.76 | 0.177176 | 588.186ms | 4215 | 4890 | 510915 | 5769.18 | 0.109171 | 3.53758 | 2(Loss) | true |
| simdjson (ondemand) | 531.049 | 0.170638 | 764.972ms | 4215 | 4890 | 815807 | 7569.43 | 0.191483 | 4.64579 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1817.86 | 0.160771 | 226.69ms | 4215 | 80 | 1011.08 | 2211.25 | 0.0564972 | 1.343 | 1(Win) | true |
| Glaze | 1240.03 | 0.359529 | 336.58ms | 4215 | 1280 | 173863 | 3241.64 | 0.0987143 | 1.98135 | 2(Loss) | true |
| simdjson (ondemand) | 604.245 | 0.131701 | 706.324ms | 4215 | 40 | 3070.51 | 6652.5 | 0.238574 | 4.07839 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1097.26 | 0.515047 | 361.246ms | 4215 | 320 | 113925 | 3663.44 | 0.00852951 | 2.24111 | 1(Win) | true |
| Glaze | 404.502 | 0.0999006 | 1033ms | 4215 | 40 | 3942.31 | 9937.5 | 0.210084 | 6.10012 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5424.06 | 0.26263 | 84.5504ms | 4215 | 640 | 2424.47 | 741.094 | 0.147368 | 0.439837 | 1(Win) | true |
| Glaze | 1972.88 | 0.380475 | 218.903ms | 4215 | 40 | 2403.85 | 2037.5 | 0.285481 | 1.23644 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1573.72 | 0.351641 | 77.1623ms | 1213 | 2560 | 17104.3 | 735.078 | 0.17034 | 1.51864 | 1(Win) | true |
| Glaze | 428.645 | 0.0463177 | 277.398ms | 1213 | 80 | 125 | 2698.75 | 0.0463392 | 5.67259 | 2(Loss) | true |
| simdjson (ondemand) | 328.755 | 0.124799 | 362.14ms | 1213 | 80 | 1542.72 | 3518.75 | 0.249288 | 7.48268 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 521.084 | 0.142892 | 235.337ms | 1213 | 160 | 1610.06 | 2220 | 0.280741 | 4.69715 | 1(Win) | true |
| Glaze | 120.639 | 0.259182 | 973.065ms | 1213 | 4890 | 3.0204e+06 | 9589 | 0.0568575 | 20.4629 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1589.43 | 0.344696 | 87.1336ms | 1213 | 320 | 2014.01 | 727.812 | 0.301464 | 1.49865 | 1(Win) | true |
| Glaze | 716.844 | 0.12562 | 181.676ms | 1213 | 320 | 1315.05 | 1613.75 | 0.0773994 | 3.39579 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 903.88 | 0.412901 | 5189.11ms | 94653 | 2560 | 4.35292e+08 | 99867.4 | 1.5517 | 2.73834 | 1(Win) | true |
| Jsonifier (two-stage) | 826.315 | 0.585751 | 5647.27ms | 94653 | 1280 | 5.241e+08 | 109242 | 0.177259 | 2.99538 | 2(Loss) | true |
| simdjson (ondemand) | 785.911 | 0.300305 | 5976.55ms | 94653 | 2560 | 3.0457e+08 | 114858 | 0.313766 | 3.14928 | 3(Loss) | true |
| Glaze | 756.339 | 0.644846 | 6203.45ms | 94653 | 640 | 3.79077e+08 | 119349 | 0.878256 | 3.27259 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1462.14 | 0.359675 | 8116.48ms | 94653 | 320 | 1.57785e+07 | 61737.2 | 0.37139 | 1.69232 | 1(Win) | true |
| Jsonifier (two-stage) | 1310.29 | 0.177646 | 8772.99ms | 94653 | 1280 | 1.91715e+07 | 68892 | 0.073091 | 1.88876 | 2(Loss) | true |
| simdjson (ondemand) | 1209.4 | 0.227837 | 9272.93ms | 94653 | 640 | 1.85078e+07 | 74638.6 | 0.0647286 | 2.04642 | 3(Loss) | true |
| Glaze | 1121.67 | 0.136592 | 5126.92ms | 94653 | 1280 | 1.54668e+07 | 80476.4 | 0.0186355 | 2.20654 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11292.9 | 0.0834028 | 815.943ms | 94653 | 30 | 1333.33 | 7993.33 | 0.629459 | 0.217909 | 1(Win) | true |
| Glaze | 5224.99 | 0.342633 | 1745.4ms | 94653 | 4890 | 1.71343e+07 | 17276.2 | 0.256988 | 0.472999 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11528.5 | 0.0831662 | 792.014ms | 94653 | 80 | 3392.41 | 7830 | 0.0958773 | 0.214049 | 1(Win) | true |
| Glaze | 5875.38 | 0.169266 | 1596.62ms | 94653 | 2560 | 1.73131e+06 | 15363.8 | 0.0911927 | 0.42068 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1130.66 | 0.48914 | 5361.79ms | 124597 | 30 | 7.92754e+06 | 105093 | 0.152014 | 2.18906 | 1(Win) | true |
| Jsonifier (two-stage) | 1059.94 | 0.389847 | 5808.79ms | 124597 | 1280 | 2.44484e+08 | 112105 | 0.270355 | 2.33519 | 2(Loss) | true |
| simdjson (ondemand) | 1030.67 | 0.264595 | 5932.85ms | 124597 | 2560 | 2.3822e+08 | 115289 | 0.8807 | 2.40149 | 3(Loss) | true |
| Glaze | 964.307 | 0.651594 | 6384.65ms | 124597 | 320 | 2.06295e+08 | 123223 | 0.939474 | 2.56679 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1702.42 | 0.233559 | 8900.99ms | 124597 | 320 | 8.5041e+06 | 69797.8 | 0.0219336 | 1.45381 | 1(Win) | true |
| Jsonifier (two-stage) | 1581.85 | 0.229752 | 9475ms | 124597 | 320 | 9.53131e+06 | 75117.8 | 0.117037 | 1.5646 | 2(Loss) | true |
| simdjson (ondemand) | 1568.96 | 0.261072 | 9448.23ms | 124597 | 320 | 1.25101e+07 | 75734.7 | 0.189859 | 1.57745 | 3(Loss) | true |
| Glaze | 1365.38 | 0.273577 | 5404.35ms | 124597 | 160 | 9.06952e+06 | 87026.9 | 0.115492 | 1.81267 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9786.73 | 0.224295 | 1340.16ms | 136037 | 4890 | 4.32304e+06 | 13256.2 | 0.236932 | 0.252417 | 1(Win) | true |
| Glaze | 3893.63 | 0.245463 | 3329.63ms | 136076 | 4890 | 3.27291e+07 | 33329.3 | 0.0837196 | 0.63524 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10088.3 | 0.244369 | 1306.7ms | 136037 | 1280 | 1.26411e+06 | 12860 | 0.166734 | 0.244885 | 1(Win) | true |
| Glaze | 4154.5 | 0.426682 | 3133.72ms | 136076 | 320 | 5.6844e+06 | 31236.6 | 0.0570571 | 0.595384 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) DID NOT CONVERGE | 244.477 | 0.918297 | 6172.96ms | 2251027 | 40 | 2.60082e+11 | 8.78096e+06 | 4.17703 | 10.1266 | -(Win) | false |
| Jsonifier DID NOT CONVERGE | 236.45 | 0.77244 | 6477.07ms | 2251027 | 30 | 1.47548e+11 | 9.07908e+06 | 3.35304 | 10.4704 | -(Loss) | false |
| simdjson (ondemand) | 192.283 | 0.749086 | 7861.84ms | 2251027 | 30 | 2.0983e+11 | 1.11645e+07 | 0.923155 | 12.8753 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 181.768 | 0.615089 | 8017ms | 2251027 | 30 | 1.58315e+11 | 1.18103e+07 | 3.86214 | 13.6205 | -(Loss) | false |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 271.386 | 0.656211 | 6173.41ms | 2251027 | 30 | 8.08339e+10 | 7.9103e+06 | 0.167996 | 9.12254 | 1(Win) | true |
| Jsonifier | 251.484 | 0.880077 | 6517.25ms | 2251027 | 30 | 1.69318e+11 | 8.53631e+06 | 0.324334 | 9.84445 | 2(Loss) | true |
| simdjson (ondemand) | 215.08 | 0.773678 | 7581.24ms | 2251027 | 40 | 2.3853e+11 | 9.98116e+06 | 0.350154 | 11.5109 | 3(Loss) | true |
| Glaze | 198.867 | 0.662296 | 8151.86ms | 2251027 | 40 | 2.04455e+11 | 1.07949e+07 | 2.24495 | 12.449 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1080.88 | 0.16524 | 5741.95ms | 2090326 | 30 | 2.7863e+08 | 1.84432e+06 | 0.0247545 | 2.29041 | 1(Win) | true |
| Glaze | 688.727 | 0.85994 | 8943.45ms | 2090234 | 80 | 4.9559e+10 | 2.89433e+06 | 1.4707 | 3.59461 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1398.79 | 0.114139 | 9254.34ms | 2090326 | 30 | 7.93798e+07 | 1.42515e+06 | 0.261741 | 1.76992 | 1(Win) | true |
| Glaze | 955.15 | 0.177309 | 6532.77ms | 2090234 | 80 | 1.09547e+09 | 2.087e+06 | 0.0286377 | 2.59201 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 577.837 | 0.444029 | 6285.09ms | 5373214 | 40 | 6.20214e+10 | 8.86807e+06 | 2.68443 | 4.28456 | -(Tie) | false |
| Jsonifier STATISTICAL TIE | 574.348 | 0.417988 | 6391.57ms | 5373214 | 30 | 4.17221e+10 | 8.92193e+06 | 2.46628 | 4.31063 | 1(Tie) | true |
| simdjson (ondemand) DID NOT CONVERGE | 471.687 | 0.568468 | 7690.78ms | 5373214 | 40 | 1.52558e+11 | 1.08638e+07 | 5.52354 | 5.24874 | -(Loss) | false |
| Glaze | 427.429 | 1.10624 | 8337.48ms | 5373214 | 40 | 7.03551e+11 | 1.19886e+07 | 2.47286 | 5.79226 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 635.136 | 0.607721 | 6150.54ms | 5373214 | 40 | 9.6162e+10 | 8.06804e+06 | 0.802361 | 3.89802 | 1(Win) | true |
| Jsonifier | 579.557 | 0.515307 | 6514.96ms | 5373214 | 40 | 8.30363e+10 | 8.84175e+06 | 0.323471 | 4.27185 | 2(Loss) | true |
| simdjson (ondemand) | 505.248 | 0.640867 | 7569.33ms | 5373214 | 30 | 1.26741e+11 | 1.01421e+07 | 0.458306 | 4.90015 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 475.677 | 0.348869 | 8124.34ms | 5373214 | 40 | 5.64976e+10 | 1.07726e+07 | 3.29385 | 5.20479 | -(Loss) | false |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2364.3 | 0.0883427 | 8407.93ms | 6661989 | 80 | 4.50853e+08 | 2.68721e+06 | 0.391335 | 1.04712 | 1(Win) | true |
| Glaze | 1180.78 | 0.27718 | 7964.27ms | 6661897 | 80 | 1.7794e+10 | 5.3806e+06 | 0.511797 | 2.0966 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3818.8 | 0.256677 | 5102.73ms | 6661989 | 30 | 5.47081e+08 | 1.66371e+06 | 2.24059 | 0.648318 | 1(Win) | true |
| Glaze | 2651.32 | 0.297393 | 7467.23ms | 6661897 | 160 | 8.12555e+09 | 2.39627e+06 | 0.111783 | 0.933783 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1318.7 | 0.341041 | 9391.95ms | 500299 | 30 | 4.56777e+07 | 361813 | 0.495944 | 1.87737 | 1(Win) | true |
| Jsonifier (two-stage) | 1062.07 | 0.131294 | 5771.6ms | 500299 | 640 | 2.22651e+08 | 449239 | 0.320554 | 2.33091 | 2(Loss) | true |
| Glaze | 762.537 | 0.18053 | 8013.2ms | 500299 | 80 | 1.02077e+08 | 625704 | 0.307703 | 3.24661 | 3(Loss) | true |
| simdjson (ondemand) | 642.609 | 0.151781 | 9616.68ms | 500299 | 320 | 4.06395e+08 | 742477 | 0.113432 | 3.85254 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1544.67 | 0.675953 | 9064.1ms | 500299 | 80 | 3.48749e+08 | 308884 | 0.503929 | 1.60262 | 1(Win) | true |
| Jsonifier (two-stage) | 1208.99 | 0.205636 | 5626.92ms | 500299 | 80 | 5.26873e+07 | 394646 | 0.22911 | 2.04767 | 2(Loss) | true |
| Glaze | 834.548 | 0.103075 | 7843.49ms | 500299 | 320 | 1.11125e+08 | 571714 | 0.0650034 | 2.96652 | 3(Loss) | true |
| simdjson (ondemand) | 628.421 | 0.390191 | 10088.5ms | 500299 | 640 | 5.61683e+09 | 759239 | 0.399988 | 3.93947 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8570.57 | 0.104995 | 5620.84ms | 500299 | 4890 | 1.67066e+07 | 55669.8 | 0.0722052 | 0.288696 | 1(Win) | true |
| Glaze | 3178.86 | 0.299747 | 7630.34ms | 500299 | 80 | 1.61926e+07 | 150092 | 0.171267 | 0.778658 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8738.25 | 0.299471 | 5545.89ms | 500299 | 320 | 8.55595e+06 | 54601.6 | 0.0406518 | 0.283151 | 1(Win) | true |
| Glaze | 3504.17 | 0.102158 | 7056.09ms | 500299 | 1280 | 2.47655e+07 | 136158 | 0.00941088 | 0.706383 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 2323.67 | 0.208429 | 5933.11ms | 1151920 | 640 | 6.21427e+08 | 472767 | 3.23673 | 1.06538 | -(Tie) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 2320.89 | 0.275493 | 6111.45ms | 1151920 | 30 | 5.10126e+07 | 473333 | 0.153988 | 1.06665 | 1(Tie) | true |
| Glaze | 1468.53 | 0.32471 | 9682.46ms | 1151920 | 40 | 2.36011e+08 | 748068 | 0.143352 | 1.68583 | 3(Loss) | true |
| simdjson (ondemand) | 1426.57 | 0.188487 | 9893.95ms | 1151920 | 80 | 1.68543e+08 | 770069 | 0.0839916 | 1.73542 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2703.27 | 0.163316 | 5855.1ms | 1151920 | 320 | 1.40953e+08 | 406380 | 0.0344624 | 0.915775 | 1(Win) | true |
| Jsonifier (two-stage) | 2618.14 | 0.308637 | 5934.44ms | 1151920 | 40 | 6.70836e+07 | 419595 | 0.036159 | 0.945575 | 2(Loss) | true |
| Glaze | 1549.53 | 0.130684 | 9605.89ms | 1151920 | 80 | 6.86722e+07 | 708962 | 0.131006 | 1.59771 | 3(Loss) | true |
| simdjson (ondemand) | 1410.23 | 0.239683 | 5192.83ms | 1151920 | 30 | 1.04583e+08 | 778990 | 0.0556585 | 1.75553 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3762.19 | 0.280498 | 9520.3ms | 1439562 | 160 | 1.67634e+08 | 364914 | 0.0249997 | 0.657878 | 1(Win) | true |
| Glaze | 2165 | 0.327521 | 8079.89ms | 1439584 | 40 | 1.72542e+08 | 634130 | 0.091021 | 1.14334 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11836.6 | 0.499381 | 6004.46ms | 1439562 | 40 | 1.34193e+07 | 115985 | 0.121993 | 0.209108 | 1(Win) | true |
| Glaze | 6379.97 | 0.213197 | 5543.53ms | 1439584 | 160 | 3.36759e+07 | 215188 | 0.107639 | 0.387993 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1337.49 | 0.241781 | 4097.16ms | 56369 | 640 | 6.04395e+06 | 40192.8 | 0.496164 | 1.84976 | 1(Win) | true |
| Jsonifier (two-stage) | 1099.06 | 0.287255 | 5036.72ms | 56369 | 320 | 6.31721e+06 | 48912.5 | 0.353969 | 2.25119 | 2(Loss) | true |
| Glaze | 981.967 | 0.0918783 | 5540.69ms | 56369 | 4890 | 1.23715e+07 | 54744.9 | 0.915945 | 2.52 | 3(Loss) | true |
| simdjson (ondemand) | 800.807 | 0.29066 | 6658.06ms | 56369 | 2560 | 9.74621e+07 | 67129.4 | 0.273189 | 3.09038 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1914.18 | 0.293118 | 3376.67ms | 56369 | 640 | 4.33691e+06 | 28083.9 | 0.00834483 | 1.29216 | 1(Win) | true |
| Jsonifier (two-stage) | 1375.8 | 0.285294 | 4331.88ms | 56369 | 320 | 3.97655e+06 | 39073.8 | 0.139354 | 1.79818 | 2(Loss) | true |
| Glaze | 1315.51 | 0.101816 | 4555.31ms | 56369 | 4890 | 8.46512e+06 | 40864.4 | 0.910841 | 1.88079 | 3(Loss) | true |
| simdjson (ondemand) | 1097.86 | 0.0747791 | 5568.73ms | 56369 | 4890 | 6.55624e+06 | 48965.8 | 0.410056 | 2.25393 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10985.9 | 0.0946605 | 508.675ms | 56369 | 30 | 643.678 | 4893.33 | 0.136426 | 0.223702 | 1(Win) | true |
| Glaze | 3147.82 | 0.125283 | 1720.39ms | 56369 | 4890 | 2.23848e+06 | 17077.8 | 0.0727755 | 0.785171 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11840.9 | 0.189938 | 472.72ms | 56369 | 40 | 2974.36 | 4540 | 0.0733676 | 0.207604 | 1(Win) | true |
| Glaze | 3406.17 | 0.130366 | 1594.67ms | 56369 | 2560 | 1.08372e+06 | 15782.5 | 0.15988 | 0.725629 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1633.47 | 0.116885 | 4977.36ms | 83958 | 2560 | 8.4035e+06 | 49017.6 | 0.0562136 | 1.51483 | 1(Win) | true |
| Jsonifier (two-stage) | 1507.98 | 0.0736068 | 5425.27ms | 83958 | 4890 | 7.46929e+06 | 53096.7 | 0.367177 | 1.64099 | 2(Loss) | true |
| Glaze | 1385.83 | 0.0943265 | 5887.91ms | 83958 | 2560 | 7.6035e+06 | 57776.7 | 0.0858023 | 1.78565 | 3(Loss) | true |
| simdjson (ondemand) | 1210.94 | 0.186768 | 6677.2ms | 83958 | 640 | 9.76029e+06 | 66121.1 | 0.272194 | 2.04359 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2160.61 | 0.11205 | 4216.8ms | 83958 | 2560 | 4.41403e+06 | 37058.2 | 0.0226679 | 1.14504 | 1(Win) | true |
| Jsonifier (two-stage) | 1931.82 | 0.0748168 | 4657.03ms | 83958 | 4890 | 4.70217e+06 | 41447.3 | 0.472402 | 1.28069 | 2(Loss) | true |
| Glaze | 1882.04 | 0.139997 | 4778.38ms | 83958 | 1280 | 4.5406e+06 | 42543.4 | 0.0514445 | 1.31467 | 3(Loss) | true |
| simdjson (ondemand) | 1577.18 | 0.0769928 | 5608.78ms | 83958 | 4890 | 7.47091e+06 | 50767.1 | 0.0531672 | 1.56898 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10887.2 | 0.149973 | 846.548ms | 94370 | 4890 | 751581 | 8266.46 | 0.0446676 | 0.226598 | 1(Win) | true |
| Glaze | 3224.01 | 0.120017 | 2841.77ms | 94370 | 40 | 44897.4 | 27915 | 0.245391 | 0.766953 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11406.6 | 0.0759372 | 799.735ms | 94370 | 40 | 1435.9 | 7890 | 0 | 0.216158 | 1(Win) | true |
| Glaze | 3477.51 | 0.0776536 | 2616.37ms | 94370 | 4890 | 1.97498e+06 | 25880.1 | 0.0783326 | 0.711203 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1173.46 | 0.328054 | 4348.74ms | 53331 | 2560 | 5.17551e+07 | 43342.3 | 0.0967983 | 2.10828 | 1(Win) | true |
| Jsonifier (two-stage) | 1040.68 | 0.235609 | 4910.54ms | 53331 | 2560 | 3.3943e+07 | 48872.4 | 0.132135 | 2.37746 | 2(Loss) | true |
| Glaze | 1019.89 | 0.292094 | 4997.09ms | 53331 | 2560 | 5.43167e+07 | 49868.3 | 0.360444 | 2.42605 | 3(Loss) | true |
| simdjson (ondemand) | 687.28 | 0.113571 | 7459.91ms | 53331 | 4890 | 3.45411e+07 | 74002.4 | 0.106676 | 3.60086 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1816.12 | 0.381299 | 3532.52ms | 53331 | 320 | 3.64882e+06 | 28005 | 0.210225 | 1.36183 | 1(Win) | true |
| Jsonifier (two-stage) | 1508.97 | 0.181906 | 4102.96ms | 53331 | 1280 | 4.81176e+06 | 33705.5 | 0.00139074 | 1.63921 | 2(Loss) | true |
| Glaze | 1429.44 | 0.254321 | 4259.39ms | 53331 | 640 | 5.2405e+06 | 35580.6 | 0.22623 | 1.73077 | 3(Loss) | true |
| simdjson (ondemand) | 854.424 | 0.09017 | 6704.15ms | 53331 | 2560 | 7.37526e+06 | 59526 | 0.0411285 | 2.89633 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11584.7 | 0.138656 | 498.965ms | 58581 | 40 | 1788.46 | 4822.5 | 0.36157 | 0.212391 | 1(Win) | true |
| Glaze | 4961.56 | 0.173489 | 1126.86ms | 58581 | 30 | 11448.3 | 11260 | 0.3267 | 0.497828 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12168.2 | 0.140737 | 474.908ms | 58581 | 80 | 3340.19 | 4591.25 | 0.0272183 | 0.20235 | 1(Win) | true |
| Glaze | 5813.44 | 0.185548 | 986.164ms | 58581 | 40 | 12717.9 | 9610 | 0.207684 | 0.424778 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1289 | 0.232902 | 4887.92ms | 65103 | 640 | 8.05415e+06 | 48166.7 | 0.0178449 | 1.91942 | 1(Win) | true |
| Jsonifier (two-stage) | 1198.87 | 0.416986 | 5206.4ms | 65103 | 1280 | 5.96915e+07 | 51788.1 | 0.0440303 | 2.06376 | 2(Loss) | true |
| Glaze | 1177.7 | 0.442043 | 5328.53ms | 65103 | 160 | 8.68921e+06 | 52718.8 | 0.431014 | 2.10121 | 3(Loss) | true |
| simdjson (ondemand) | 834.612 | 0.267893 | 7547.79ms | 65103 | 320 | 1.27088e+07 | 74390.3 | 0.112288 | 2.96538 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1868.76 | 0.122381 | 4028.74ms | 65103 | 4890 | 8.08411e+06 | 33223.6 | 0.214872 | 1.32369 | 1(Win) | true |
| Jsonifier (two-stage) | 1708.16 | 0.16298 | 4356.21ms | 65103 | 1280 | 4.49181e+06 | 36347.3 | 0.0526882 | 1.44827 | 2(Loss) | true |
| Glaze | 1634.72 | 0.295589 | 4518.56ms | 65103 | 640 | 8.06628e+06 | 37980.3 | 0.339481 | 1.51338 | 3(Loss) | true |
| simdjson (ondemand) | 1026.48 | 0.0771153 | 6758.55ms | 65103 | 4890 | 1.06388e+07 | 60485.5 | 0.177808 | 2.41091 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9766.96 | 0.230216 | 788.241ms | 78778 | 2560 | 802790 | 7692.11 | 0.123756 | 0.252482 | 1(Win) | true |
| Glaze | 4606.14 | 0.182451 | 1660.07ms | 78778 | 2560 | 2.26708e+06 | 16310.5 | 0.184786 | 0.536598 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10254.1 | 0.129786 | 756.587ms | 78778 | 30 | 2712.64 | 7326.67 | 0.182315 | 0.240984 | 1(Win) | true |
| Glaze | 5272.18 | 0.546293 | 1451.6ms | 78778 | 80 | 484810 | 14250 | 0.0526039 | 0.468807 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1448.21 | 0.268686 | 788.044ms | 11812 | 2560 | 1.11819e+06 | 7778.44 | 0.20834 | 1.70328 | 1(Win) | true |
| Jsonifier (two-stage) | 1209.97 | 0.102186 | 957.765ms | 11812 | 80 | 7240.51 | 9310 | 0.0268456 | 2.04101 | 2(Loss) | true |
| Glaze | 812.917 | 0.202431 | 1423.09ms | 11812 | 2560 | 2.01441e+06 | 13857.3 | 0.0270689 | 3.03914 | 3(Loss) | true |
| simdjson (ondemand) | 671.035 | 0.155066 | 1698.43ms | 11812 | 4890 | 3.31358e+06 | 16787.2 | 0.201282 | 3.68357 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1674.65 | 0.141363 | 781.012ms | 11812 | 30 | 2712.64 | 6726.67 | 1.17532 | 1.4727 | 1(Win) | true |
| Jsonifier (two-stage) | 1324.66 | 0.19472 | 950.449ms | 11812 | 2560 | 701942 | 8503.95 | 0.182944 | 1.8633 | 2(Loss) | true |
| Glaze | 920.797 | 0.412242 | 1340.37ms | 11812 | 320 | 813904 | 12233.8 | 0.137748 | 2.6828 | 3(Loss) | true |
| simdjson (ondemand) | 749.165 | 0.131523 | 1610.75ms | 11812 | 4890 | 1.9125e+06 | 15036.5 | 0.207727 | 3.29883 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9082.23 | 0.156452 | 128.869ms | 11812 | 640 | 2409.92 | 1240.31 | 0.100883 | 0.266682 | 1(Win) | true |
| Glaze | 2927.29 | 0.24798 | 390.651ms | 11812 | 4890 | 445304 | 3848.2 | 0.0822248 | 0.839813 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10035.5 | 0.595694 | 116.678ms | 11812 | 40 | 1788.46 | 1122.5 | 0.074184 | 0.241348 | 1(Win) | true |
| Glaze | 3384.09 | 0.152974 | 342.672ms | 11812 | 80 | 2074.37 | 3328.75 | 0.112782 | 0.725111 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2514.21 | 0.133132 | 989.105ms | 25388 | 30 | 4931.03 | 9630 | 0.242887 | 0.980164 | 1(Win) | true |
| Jsonifier (two-stage) | 2278.23 | 0.0869373 | 1105.82ms | 25388 | 80 | 6829.11 | 10627.5 | 0.259434 | 1.08397 | 2(Loss) | true |
| Glaze | 1487.14 | 0.195641 | 1661.95ms | 25388 | 2560 | 2.59725e+06 | 16280.8 | 0.110485 | 1.66197 | 3(Loss) | true |
| simdjson (ondemand) | 1407.39 | 0.126137 | 1768.72ms | 25388 | 30 | 14126.4 | 17203.3 | 0.0387372 | 1.75545 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2815.34 | 0.0965645 | 967.402ms | 25388 | 30 | 2068.97 | 8600 | 0.0387747 | 0.876493 | 1(Win) | true |
| Jsonifier (two-stage) | 2466.75 | 0.368857 | 1082.02ms | 25388 | 640 | 838889 | 9815.31 | 0.0318481 | 1.00106 | 2(Loss) | true |
| Glaze | 1657.39 | 0.1608 | 1572.96ms | 25388 | 2560 | 1.4126e+06 | 14608.4 | 0.144186 | 1.49115 | 3(Loss) | true |
| simdjson (ondemand) | 1565.42 | 0.113195 | 1684.01ms | 25388 | 30 | 9195.4 | 15466.7 | 0.0430849 | 1.57859 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11579 | 0.263738 | 260.878ms | 31235 | 4890 | 225111 | 2572.6 | 0.0948306 | 0.211564 | 1(Win) | true |
| Glaze | 4100.39 | 0.197349 | 737.617ms | 31235 | 2560 | 526193 | 7264.69 | 0.0796435 | 0.601467 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12373 | 0.175187 | 245.842ms | 31235 | 40 | 711.538 | 2407.5 | 0.034626 | 0.197713 | 1(Win) | true |
| Glaze | 4587.48 | 0.126464 | 671.647ms | 31235 | 30 | 2022.99 | 6493.33 | 0.102775 | 0.537919 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1645.23 | 0.105508 | 6380.07ms | 108313 | 2560 | 1.12338e+07 | 62784.9 | 0.0647469 | 1.50424 | 1(Win) | true |
| Jsonifier (two-stage) | 1194.13 | 0.0796593 | 8761.42ms | 108313 | 2560 | 1.21554e+07 | 86502.4 | 0.132397 | 2.07265 | 2(Loss) | true |
| Glaze | 1026 | 0.182086 | 5203.67ms | 108313 | 320 | 1.0754e+07 | 100678 | 0.01831 | 2.41244 | 3(Loss) | true |
| simdjson (ondemand) | 902.566 | 0.308679 | 5917.71ms | 108313 | 160 | 1.99682e+07 | 114446 | 0.0720343 | 2.74244 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1946.15 | 0.198717 | 5681.21ms | 108313 | 640 | 7.11966e+06 | 53076.7 | 0.190105 | 1.27157 | 1(Win) | true |
| Jsonifier (two-stage) | 1338.89 | 0.06851 | 8056.05ms | 108313 | 4890 | 1.36612e+07 | 77150.1 | 0.047672 | 1.84846 | 2(Loss) | true |
| Glaze | 1159.2 | 0.0895072 | 9278.05ms | 108313 | 1280 | 8.1428e+06 | 89109.5 | 0.0576556 | 2.13521 | 3(Loss) | true |
| simdjson (ondemand) | 1013.35 | 0.368946 | 5481.45ms | 108313 | 80 | 1.13152e+07 | 101935 | 0.0294392 | 2.44258 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15107.2 | 0.0877475 | 712.752ms | 108313 | 80 | 2879.75 | 6837.5 | 0 | 0.163019 | 1(Win) | true |
| Glaze | 3136.55 | 0.129491 | 3320.16ms | 108313 | 1280 | 2.3278e+06 | 32932.7 | 0.00260942 | 0.788577 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15740.2 | 0.13012 | 666.342ms | 108313 | 40 | 2916.67 | 6562.5 | 0.0126968 | 0.156363 | 1(Win) | true |
| Glaze | 3314.44 | 0.175106 | 3139.62ms | 108313 | 1280 | 3.812e+06 | 31165.2 | 0.0553696 | 0.746322 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2122.42 | 0.11456 | 8363.73ms | 183677 | 1280 | 1.14425e+07 | 82532.2 | 0.115352 | 1.16609 | 1(Win) | true |
| Jsonifier (two-stage) | 1928.6 | 0.109271 | 9227.79ms | 183677 | 1280 | 1.26079e+07 | 90826.6 | 0.497048 | 1.28325 | 2(Loss) | true |
| simdjson (ondemand) | 1485.5 | 0.429681 | 6142.36ms | 183677 | 80 | 2.05375e+07 | 117919 | 0.062504 | 1.66642 | 3(Loss) | true |
| Glaze | 1415.53 | 0.143774 | 6319.85ms | 183677 | 640 | 2.02588e+07 | 123748 | 0.328735 | 1.74865 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2404.41 | 0.101976 | 7626.47ms | 183677 | 1280 | 7.06476e+06 | 72852.9 | 0.114505 | 1.02934 | 1(Win) | true |
| Jsonifier (two-stage) | 2160.48 | 0.136927 | 8576.09ms | 183677 | 640 | 7.88794e+06 | 81078.1 | 0.0771456 | 1.14559 | 2(Loss) | true |
| simdjson (ondemand) | 1646.46 | 0.282459 | 5666.6ms | 183677 | 160 | 1.4449e+07 | 106391 | 0.0886275 | 1.5034 | 3(Loss) | true |
| Glaze | 1584.48 | 0.066475 | 5815.15ms | 183677 | 2560 | 1.38259e+07 | 110553 | 0.0288054 | 1.56217 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13873.9 | 0.0565077 | 1507.36ms | 213963 | 40 | 2762.82 | 14707.5 | 0.0169952 | 0.178027 | 1(Win) | true |
| Glaze | 3701.02 | 0.1225 | 5570.81ms | 213963 | 4890 | 2.23057e+07 | 55133.7 | 0.257035 | 0.6686 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14072.5 | 0.0572727 | 1495.62ms | 213963 | 30 | 2068.97 | 14500 | 0 | 0.175603 | 1(Win) | true |
| Glaze | 3911.29 | 0.135176 | 5267.57ms | 213963 | 640 | 3.18287e+06 | 52169.7 | 0.0275467 | 0.632667 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 680.52 | 0.280529 | 8091.78ms | 1834197 | 80 | 4.15964e+09 | 2.57043e+06 | 0.304419 | 3.63809 | 1(Win) | true |
| Jsonifier (two-stage) | 600.257 | 0.32209 | 9047.1ms | 1834197 | 80 | 7.04795e+09 | 2.91413e+06 | 0.425644 | 4.12438 | 2(Loss) | true |
| simdjson (ondemand) | 225.175 | 1.78554 | 5311.83ms | 1834197 | 40 | 7.69579e+11 | 7.76831e+06 | 1.35656 | 10.9945 | 3(Loss) | true |
| Glaze | 206.909 | 0.491675 | 5991.77ms | 1834197 | 40 | 6.91115e+10 | 8.4541e+06 | 1.33058 | 11.9655 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 772.374 | 0.163313 | 8052.87ms | 1834197 | 30 | 4.10393e+08 | 2.26474e+06 | 0.183433 | 3.20541 | 1(Win) | true |
| Jsonifier (two-stage) | 691.615 | 0.0685022 | 8890.56ms | 1834197 | 80 | 2.40139e+08 | 2.52919e+06 | 1.11796 | 3.57966 | 2(Loss) | true |
| simdjson (ondemand) | 243.462 | 0.311817 | 5322.89ms | 1834197 | 30 | 1.50574e+10 | 7.18481e+06 | 0.294476 | 10.1691 | 3(Loss) | true |
| Glaze | 215.791 | 0.475209 | 5988ms | 1834197 | 30 | 4.45161e+10 | 8.10612e+06 | 0.580112 | 11.4731 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1260.9 | 0.173101 | 9268.15ms | 1922245 | 40 | 2.53348e+08 | 1.45388e+06 | 0.549281 | 1.96338 | 1(Win) | true |
| Glaze | 495.566 | 0.230969 | 5273.27ms | 1833577 | 40 | 2.65684e+09 | 3.52856e+06 | 1.59156 | 4.99576 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1795.65 | 0.165723 | 6506.24ms | 1922245 | 30 | 8.58731e+07 | 1.02091e+06 | 0.0375624 | 1.37873 | 1(Win) | true |
| Glaze | 602.919 | 0.0508327 | 9084.88ms | 1833577 | 80 | 1.73883e+08 | 2.90028e+06 | 0.0134883 | 4.10631 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2211.38 | 0.235909 | 9943.58ms | 7351818 | 40 | 2.23775e+09 | 3.17053e+06 | 0.849631 | 1.11951 | 1(Win) | true |
| Jsonifier | 1859.37 | 0.0969136 | 5762.77ms | 7351818 | 40 | 5.34181e+08 | 3.77076e+06 | 1.26372 | 1.33147 | 2(Loss) | true |
| simdjson (ondemand) | 905.758 | 0.156848 | 5506.25ms | 7351818 | 30 | 4.42224e+09 | 7.74074e+06 | 0.0562936 | 2.73335 | 3(Loss) | true |
| Glaze | 737.017 | 0.228113 | 6782.34ms | 7351818 | 40 | 1.88363e+10 | 9.51299e+06 | 0.623485 | 3.35916 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2477.59 | 0.255216 | 9935.41ms | 7351818 | 160 | 8.34574e+09 | 2.82986e+06 | 0.601229 | 0.999254 | 1(Win) | true |
| Jsonifier | 2026.95 | 0.0857633 | 5743.67ms | 7351818 | 80 | 7.04037e+08 | 3.45901e+06 | 0.481516 | 1.22142 | 2(Loss) | true |
| simdjson (ondemand) | 935.637 | 0.138802 | 5526.36ms | 7351818 | 30 | 3.24554e+09 | 7.49355e+06 | 0.619319 | 2.64609 | 3(Loss) | true |
| Glaze | 770.935 | 0.269117 | 6761.18ms | 7351818 | 40 | 2.39605e+10 | 9.09446e+06 | 0.159637 | 3.21137 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2929.65 | 0.462833 | 10157.8ms | 10018896 | 160 | 3.64567e+10 | 3.2614e+06 | 0.343815 | 0.845056 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1099.64 | 0.190932 | 5947.86ms | 9930228 | 40 | 1.08153e+10 | 8.61212e+06 | 2.80759 | 2.25122 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6524.67 | 0.0823218 | 9377.79ms | 10018896 | 80 | 1.16263e+08 | 1.46441e+06 | 0.0516154 | 0.379446 | 1(Win) | true |
| Glaze | 2839.34 | 0.0625944 | 5109.69ms | 9930228 | 40 | 1.74347e+08 | 3.33535e+06 | 0.168314 | 0.871953 | 2(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1171.74 | 0.232811 | 6823.31ms | 650573 | 40 | 6.07849e+07 | 529498 | 0.271688 | 2.11278 | 1(Win) | true |
| Jsonifier (two-stage) | 1124.16 | 0.0930522 | 7050.92ms | 650573 | 320 | 8.43988e+07 | 551908 | 0.0271292 | 2.20221 | 2(Loss) | true |
| simdjson (ondemand) | 584.137 | 0.186799 | 6812.26ms | 650573 | 30 | 1.18096e+08 | 1.06214e+06 | 0.151496 | 4.23828 | 3(Loss) | true |
| Glaze | 488.713 | 0.120877 | 8088.97ms | 650573 | 30 | 7.06469e+07 | 1.26953e+06 | 0.0202216 | 5.06589 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1261.32 | 0.0722337 | 6732.65ms | 650573 | 640 | 8.07981e+07 | 491893 | 0.0425515 | 1.96275 | 1(Win) | true |
| Jsonifier (two-stage) | 1205.62 | 0.266234 | 7031.2ms | 650573 | 30 | 5.63148e+07 | 514620 | 0.325392 | 2.05347 | 2(Loss) | true |
| simdjson (ondemand) | 636.027 | 0.138861 | 6472.23ms | 650573 | 80 | 1.46789e+08 | 975485 | 0.229385 | 3.89251 | 3(Loss) | true |
| Glaze | 514.751 | 0.0996829 | 7921.43ms | 650573 | 40 | 5.7743e+07 | 1.20531e+06 | 0.266164 | 4.80964 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1206.15 | 0.158251 | 6642.73ms | 657773 | 160 | 1.08383e+08 | 520086 | 0.226194 | 2.05231 | 1(Win) | true |
| Glaze | 781.479 | 0.0692097 | 10006.7ms | 642692 | 640 | 1.88576e+08 | 784306 | 0.281382 | 3.16767 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1529.83 | 0.0880004 | 5346.07ms | 657773 | 320 | 4.16661e+07 | 410045 | 0.180674 | 1.61825 | 1(Win) | true |
| Glaze | 931.936 | 0.211457 | 8392.24ms | 642692 | 30 | 5.80228e+07 | 657683 | 0.12958 | 2.65655 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1763.3 | 0.154121 | 7403.44ms | 1066167 | 160 | 1.26369e+08 | 576632 | 0.138004 | 1.40399 | 1(Win) | true |
| Jsonifier | 1397.74 | 0.127846 | 9297.82ms | 1066167 | 160 | 1.38386e+08 | 727444 | 0.171096 | 1.77122 | 2(Loss) | true |
| simdjson (ondemand) | 923.198 | 0.32184 | 6997.19ms | 1066167 | 30 | 3.76931e+08 | 1.10136e+06 | 0.761485 | 2.68171 | 3(Loss) | true |
| Glaze | 732.528 | 0.849801 | 8864.44ms | 1066167 | 30 | 4.17405e+09 | 1.38804e+06 | 0.263655 | 3.37969 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1880.28 | 0.0948173 | 7413.41ms | 1066167 | 320 | 8.41258e+07 | 540757 | 0.150949 | 1.31663 | 1(Win) | true |
| Jsonifier | 1478.88 | 0.0856748 | 9240.48ms | 1066167 | 320 | 1.1103e+08 | 687530 | 0.0516608 | 1.67401 | 2(Loss) | true |
| simdjson (ondemand) | 1013.36 | 0.12387 | 6604.81ms | 1066167 | 40 | 6.17898e+07 | 1.00337e+06 | 0.361466 | 2.44311 | 3(Loss) | true |
| Glaze | 759.137 | 0.324151 | 8627.66ms | 1066167 | 320 | 6.0319e+09 | 1.33938e+06 | 0.950394 | 3.26128 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1724.22 | 0.113736 | 8782.53ms | 1241040 | 160 | 9.75226e+07 | 686425 | 0.026944 | 1.43563 | 1(Win) | true |
| Glaze | 1247.58 | 0.312888 | 5898.94ms | 1225970 | 40 | 3.43924e+08 | 937158 | 0.323382 | 1.98429 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2511.34 | 0.0863564 | 6061.27ms | 1241040 | 320 | 5.30028e+07 | 471281 | 0.314241 | 0.985797 | 1(Win) | true |
| Glaze | 1651.85 | 0.170046 | 9079.04ms | 1225970 | 30 | 4.34583e+07 | 707797 | 0.0146014 | 1.49875 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 584.301 | 2.38072 | 9663.13ms | 8588350 | 40 | 4.45476e+12 | 1.40176e+07 | 1.91716 | 4.23685 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 559.948 | 1.17945 | 10344ms | 8588350 | 40 | 1.19054e+12 | 1.46272e+07 | 0.162478 | 4.42124 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 555.559 | 1.95015 | 10154.9ms | 8588350 | 30 | 2.47979e+12 | 1.47428e+07 | 1.38164 | 4.45626 | 1(Tie) | true |
| simdjson (ondemand) DID NOT CONVERGE | 540.976 | 1.34065 | 11021.1ms | 8588350 | 40 | 1.64799e+12 | 1.51402e+07 | 8.34168 | 4.5763 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1163.86 | 2.89977 | 7849.42ms | 8588350 | 30 | 1.24929e+12 | 7.03734e+06 | 0.689017 | 2.12715 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1018.19 | 0.696634 | 8403.79ms | 8588350 | 30 | 9.42086e+10 | 8.04415e+06 | 2.28479 | 2.4315 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1012.33 | 1.21423 | 8767.86ms | 8588350 | 40 | 3.86044e+11 | 8.09074e+06 | 7.97883 | 2.44555 | -(Tie) | false |
| simdjson (ondemand) | 952.24 | 0.998893 | 9006.28ms | 8588350 | 40 | 2.95274e+11 | 8.60128e+06 | 1.3015 | 2.59986 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2631.93 | 2.48258 | 8182.26ms | 8588566 | 30 | 1.79069e+11 | 3.11205e+06 | 0.643107 | 0.940524 | 1(Win) | true |
| Glaze | 1132.07 | 0.501281 | 5111.87ms | 8588562 | 40 | 5.26155e+10 | 7.23512e+06 | 1.68637 | 2.18674 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4807.02 | 1.96878 | 5125.01ms | 8588566 | 160 | 1.80054e+11 | 1.7039e+06 | 2.49353 | 0.515 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 3189.99 | 3.59039 | 9359.76ms | 8588562 | 30 | 2.54956e+11 | 2.56762e+06 | 2.52313 | 0.77608 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 648.593 | 1.41113 | 10931.1ms | 10377903 | 40 | 1.85467e+12 | 1.52594e+07 | 0.530054 | 3.81702 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 627.708 | 1.43639 | 10696.2ms | 10377903 | 30 | 1.53876e+12 | 1.57671e+07 | 1.25239 | 3.94393 | 1(Tie) | true |
| simdjson (ondemand) | 603.926 | 1.22982 | 11442.7ms | 10377903 | 40 | 1.62477e+12 | 1.6388e+07 | 1.32889 | 4.09933 | 3(Loss) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 516.232 | 2.74922 | 5090.52ms | 10377903 | 30 | 8.33429e+12 | 1.91719e+07 | 15.6074 | 4.7957 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1163.85 | 0.557331 | 8937.21ms | 10377903 | 30 | 6.73865e+10 | 8.5038e+06 | 1.1375 | 2.12722 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 1152.77 | 2.12717 | 9145.7ms | 10377903 | 40 | 1.33412e+12 | 8.5855e+06 | 3.28497 | 2.14761 | -(Tie) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 1089.67 | 0.757719 | 9910.06ms | 10377903 | 40 | 1.89455e+11 | 9.08271e+06 | 9.47602 | 2.27197 | -(Loss) | false |
| simdjson (ondemand) DID NOT CONVERGE | 1042.05 | 0.65574 | 9868.3ms | 10377903 | 40 | 1.55154e+11 | 9.49772e+06 | 3.06359 | 2.37579 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1684.25 | 2.80828 | 9054.39ms | 11078530 | 40 | 1.24135e+12 | 6.27301e+06 | 0.705456 | 1.46975 | 1(Win) | true |
| Glaze | 1108.12 | 0.567123 | 6868.23ms | 11078526 | 30 | 8.77131e+10 | 9.53442e+06 | 0.897248 | 2.23401 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4751.9 | 2.12094 | 6995.17ms | 11078530 | 160 | 3.55801e+11 | 2.22339e+06 | 1.29042 | 0.520953 | 1(Win) | true |
| Glaze | 2239.14 | 4.04367 | 6642.74ms | 11078526 | 30 | 1.09213e+12 | 4.71846e+06 | 0.346718 | 1.10564 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 9509.75 | 0.158936 | 4685.11ms | 466906 | 1280 | 7.08882e+06 | 46823.1 | 0.400501 | 0.260137 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9491.57 | 0.163994 | 4747.64ms | 466906 | 1280 | 7.57615e+06 | 46912.8 | 0.390817 | 0.260643 | 1(Tie) | true |
| simdjson (ondemand) | 6135.61 | 0.467434 | 7400.19ms | 466906 | 80 | 9.20607e+06 | 72572.5 | 0.243986 | 0.403334 | 3(Loss) | true |
| Glaze | 3007.61 | 0.144073 | 7624.85ms | 466906 | 640 | 2.91179e+07 | 148050 | 0.329144 | 0.822979 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10123.8 | 0.230707 | 4636.82ms | 466906 | 640 | 6.58982e+06 | 43983.1 | 0.17023 | 0.244377 | 1(Win) | true |
| Jsonifier (two-stage) | 9980.85 | 0.179321 | 4672.37ms | 466906 | 1280 | 8.1921e+06 | 44613 | 0.502673 | 0.247878 | 2(Loss) | true |
| simdjson (ondemand) | 6456.57 | 0.166846 | 7107.34ms | 466906 | 640 | 8.47361e+06 | 68964.8 | 0.0663394 | 0.383266 | 3(Loss) | true |
| Glaze | 3101.69 | 0.157369 | 7460.46ms | 466906 | 640 | 3.2665e+07 | 143559 | 0.00402692 | 0.798059 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 10547.3 | 0.42972 | 5765.89ms | 631514 | 160 | 9.63327e+06 | 57100.6 | 0.231487 | 0.234612 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 10463.6 | 0.0844082 | 5830.7ms | 631514 | 4890 | 1.1542e+07 | 57557.3 | 0.0347398 | 0.236454 | 1(Tie) | true |
| simdjson (ondemand) | 7115.29 | 0.105938 | 8493.17ms | 631514 | 2560 | 2.05838e+07 | 84642.9 | 0.10191 | 0.347803 | 3(Loss) | true |
| Glaze | 3691.2 | 0.082309 | 8403.53ms | 631514 | 1280 | 2.30853e+07 | 163161 | 0.301656 | 0.670606 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11042.5 | 0.0749118 | 5707.94ms | 631514 | 4890 | 8.16277e+06 | 54539.9 | 0.555382 | 0.224074 | 1(Win) | true |
| Jsonifier (two-stage) | 11014.6 | 0.0798529 | 5677.51ms | 631514 | 4890 | 9.32223e+06 | 54678.3 | 0.00960777 | 0.22463 | 2(Loss) | true |
| simdjson (ondemand) | 7543.48 | 0.0800404 | 8174.01ms | 631514 | 4890 | 1.99687e+07 | 79838.3 | 0.479872 | 0.32805 | 3(Loss) | true |
| Glaze | 3810.62 | 0.199873 | 8246.86ms | 631514 | 320 | 3.19326e+07 | 158048 | 0.0581651 | 0.649588 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1402.74 | 0.345729 | 8187.01ms | 466906 | 80 | 9.63537e+07 | 317434 | 0.0476705 | 1.76477 | 1(Win) | true |
| Jsonifier (two-stage) | 1177.58 | 0.237753 | 9771.81ms | 466906 | 80 | 6.4658e+07 | 378129 | 0.0406442 | 2.10225 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1126.64 | 0.250712 | 5045.35ms | 466906 | 80 | 7.85461e+07 | 395224 | 0.00853874 | 2.1973 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1123.74 | 0.294587 | 5072.18ms | 466906 | 30 | 4.08771e+07 | 396247 | 0.035344 | 2.20291 | 3(Tie) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1930.11 | 0.101326 | 6934.89ms | 466906 | 640 | 3.49717e+07 | 230699 | 0.0162523 | 1.28254 | 1(Win) | true |
| Jsonifier (two-stage) | 1544.03 | 0.297225 | 8397.79ms | 466906 | 40 | 2.93885e+07 | 288385 | 0.0896596 | 1.60322 | 2(Loss) | true |
| simdjson (ondemand) | 1503.61 | 0.196375 | 8740.4ms | 466906 | 160 | 5.41108e+07 | 296139 | 0.0764584 | 1.64636 | 3(Loss) | true |
| Glaze | 1452.17 | 0.288206 | 8769.74ms | 466906 | 40 | 3.12385e+07 | 306628 | 0.197425 | 1.70467 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13187.2 | 0.434041 | 3677.34ms | 475954 | 320 | 7.14223e+06 | 34420 | 0.192846 | 0.187593 | 1(Win) | true |
| Glaze | 5067.69 | 0.117199 | 9357.01ms | 475954 | 1280 | 1.41047e+07 | 89568.4 | 0.278426 | 0.488327 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13506.7 | 0.26044 | 3595.97ms | 475954 | 640 | 4.90259e+06 | 33605.9 | 0.189339 | 0.183159 | 1(Win) | true |
| Glaze | 5709.87 | 0.162323 | 8478.45ms | 475954 | 640 | 1.06565e+07 | 79494.8 | 0.3051 | 0.433429 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1588.1 | 0.187867 | 5042.64ms | 631514 | 160 | 8.12141e+07 | 379231 | 3.55871 | 1.55882 | -(Win) | false |
| Jsonifier (two-stage) | 1497.74 | 0.199038 | 5193.26ms | 631514 | 80 | 5.12457e+07 | 402112 | 0.410143 | 1.65282 | 2(Loss) | true |
| simdjson (ondemand) | 1475.33 | 0.225253 | 5196.4ms | 631514 | 640 | 5.41141e+08 | 408220 | 0.056234 | 1.67792 | 3(Loss) | true |
| Glaze | 1339.69 | 0.904804 | 5965.34ms | 631514 | 160 | 2.6472e+09 | 449551 | 2.25513 | 1.84786 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2096.13 | 0.500037 | 8770.59ms | 631514 | 30 | 6.19237e+07 | 287320 | 0.44866 | 1.18107 | 1(Win) | true |
| simdjson (ondemand) | 1952.04 | 0.311065 | 8779.09ms | 631514 | 40 | 3.68426e+07 | 308528 | 0.600052 | 1.26815 | 2(Loss) | true |
| Jsonifier (two-stage) | 1922.29 | 0.105051 | 8969.32ms | 631514 | 640 | 6.93284e+07 | 313303 | 0.428055 | 1.28779 | 3(Loss) | true |
| Glaze | 1717.79 | 0.317796 | 5214.06ms | 631514 | 30 | 3.72428e+07 | 350600 | 0.670507 | 1.44113 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5708.41 | 0.146372 | 6163.6ms | 716365 | 640 | 1.96398e+07 | 119679 | 0.166083 | 0.433564 | 1(Win) | true |
| Glaze | 2735.58 | 0.173281 | 6406.17ms | 716365 | 1280 | 2.39706e+08 | 249738 | 0.0668066 | 0.904635 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5733.07 | 0.108277 | 6117.73ms | 716365 | 1280 | 2.13099e+07 | 119165 | 0.224107 | 0.431703 | 1(Win) | true |
| Glaze | 5476.11 | 0.102313 | 6449.86ms | 716365 | 1280 | 2.08545e+07 | 124756 | 0.0436285 | 0.452018 | 2(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 747.157 | 0.22574 | 8801.9ms | 532959 | 80 | 1.88656e+08 | 680271 | 0.0523414 | 3.3134 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 745.626 | 0.228287 | 8795.69ms | 532959 | 40 | 9.68648e+07 | 681668 | 0.0485565 | 3.32024 | 1(Tie) | true |
| Jsonifier (two-stage) | 690.979 | 0.214833 | 9468.16ms | 532959 | 80 | 1.99778e+08 | 735579 | 0.116541 | 3.58278 | 3(Loss) | true |
| simdjson (ondemand) | 647.917 | 0.276321 | 5026.03ms | 532959 | 30 | 1.4096e+08 | 784467 | 0.0254885 | 3.82102 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 960.371 | 0.210654 | 8446.79ms | 532959 | 40 | 4.97174e+07 | 529242 | 0.157367 | 2.57781 | 1(Win) | true |
| Jsonifier | 927.59 | 0.11975 | 8617.03ms | 532959 | 320 | 1.37778e+08 | 547946 | 0.0952652 | 2.66889 | 2(Loss) | true |
| Jsonifier (two-stage) | 856.18 | 0.233941 | 9252.56ms | 532959 | 80 | 1.54298e+08 | 593648 | 0.372393 | 2.89149 | 3(Loss) | true |
| simdjson (ondemand) | 814.185 | 0.175802 | 9506.63ms | 532959 | 80 | 9.63556e+07 | 624268 | 0.0236221 | 3.04064 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3535.49 | 0.191787 | 7983.2ms | 565748 | 1280 | 1.09646e+08 | 152606 | 0.104391 | 0.69965 | 1(Win) | true |
| Glaze | 2253.78 | 0.100971 | 6195.08ms | 565748 | 1280 | 7.47871e+07 | 239393 | 0.238771 | 1.09798 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10325.5 | 0.10633 | 5286.53ms | 565748 | 4890 | 1.50955e+07 | 52253 | 0.541347 | 0.2396 | 1(Win) | true |
| Glaze | 4098.66 | 0.160425 | 6757.44ms | 565748 | 320 | 1.42711e+07 | 131638 | 0.0693669 | 0.603861 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 901.072 | 0.0972749 | 9550.94ms | 704785 | 320 | 1.68479e+08 | 745928 | 0.107761 | 2.7474 | 1(Win) | true |
| Jsonifier | 874.33 | 0.276537 | 9974.67ms | 704785 | 30 | 1.35578e+08 | 768743 | 0.245253 | 2.83154 | 2(Loss) | true |
| Jsonifier (two-stage) | 861.241 | 0.246889 | 10056.6ms | 704785 | 30 | 1.11375e+08 | 780427 | 0.0772484 | 2.87457 | 3(Loss) | true |
| simdjson (ondemand) | 850.453 | 0.300787 | 5044.83ms | 704785 | 30 | 1.69532e+08 | 790327 | 0.16476 | 2.91105 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1129.21 | 0.380671 | 9341.79ms | 704785 | 40 | 2.05365e+08 | 595228 | 0.00433989 | 2.19242 | 1(Win) | true |
| Jsonifier | 1068.59 | 0.124773 | 9709.93ms | 704785 | 320 | 1.97097e+08 | 628991 | 0.0500058 | 2.31676 | 2(Loss) | true |
| simdjson (ondemand) | 1062.96 | 0.119394 | 9553.7ms | 704785 | 320 | 1.8239e+08 | 632326 | 0.136314 | 2.32902 | 3(Loss) | true |
| Jsonifier (two-stage) | 1055.17 | 0.187715 | 9850.23ms | 704785 | 80 | 1.14382e+08 | 636991 | 0.117798 | 2.34622 | 4(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4273.03 | 0.446887 | 9287.67ms | 824646 | 160 | 1.08238e+08 | 184048 | 0.200293 | 0.579235 | 1(Win) | true |
| Glaze | 2373.24 | 0.144377 | 8476.73ms | 824646 | 320 | 7.32481e+07 | 331380 | 0.0464184 | 1.0429 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4413.09 | 0.138309 | 9133.83ms | 824646 | 640 | 3.88807e+07 | 178207 | 0.00333191 | 0.560887 | 1(Win) | true |
| Glaze | 4228.89 | 0.249441 | 9576.91ms | 824646 | 160 | 3.44302e+07 | 185969 | 0.306568 | 0.58529 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1339.71 | 0.27319 | 190.744ms | 2632 | 4890 | 128112 | 1873.6 | 0.0440921 | 1.8207 | 1(Win) | true |
| Jsonifier (two-stage) | 1195.96 | 0.30231 | 220.44ms | 2632 | 2560 | 103058 | 2098.79 | 0.00558389 | 2.04194 | 2(Loss) | true |
| Glaze | 950.855 | 0.298863 | 267.266ms | 2632 | 2560 | 159341 | 2639.8 | 0.0458512 | 2.57588 | 3(Loss) | true |
| simdjson (ondemand) | 844.209 | 0.247965 | 307.891ms | 2632 | 2560 | 139153 | 2973.28 | 0.215926 | 2.90539 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1865.36 | 0.293548 | 171.154ms | 2632 | 160 | 2496.46 | 1345.62 | 0.232775 | 1.29939 | 1(Win) | true |
| Jsonifier (two-stage) | 1584.89 | 0.285128 | 189.554ms | 2632 | 80 | 1631.33 | 1583.75 | 0.0788644 | 1.53334 | 2(Loss) | true |
| Glaze | 1570.33 | 0.118981 | 189.754ms | 2632 | 320 | 1157.43 | 1598.44 | 0.25351 | 1.55426 | 3(Loss) | true |
| simdjson (ondemand) | 1372.8 | 0.0976018 | 213.175ms | 2632 | 640 | 2038.24 | 1828.44 | 0.0683177 | 1.77383 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10027.7 | 0.790185 | 28.6647ms | 2632 | 640 | 2503.81 | 250.312 | 0.249066 | 0.221892 | 1(Win) | true |
| Glaze | 3711.75 | 0.755286 | 71.3988ms | 2632 | 80 | 2087.03 | 676.25 | 0.185185 | 0.640843 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10958 | 0.784152 | 26.0487ms | 2632 | 640 | 2064.85 | 229.062 | 0 | 0.199862 | 1(Win) | true |
| Glaze | 4346.44 | 0.573445 | 61.3116ms | 2632 | 160 | 1754.72 | 577.5 | 0.21692 | 0.540122 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1545.14 | 0.158355 | 219.918ms | 3370 | 160 | 1735.85 | 2080 | 0.359281 | 1.58033 | 1(Win) | true |
| Jsonifier (two-stage) | 1432.97 | 0.12509 | 229.936ms | 3370 | 320 | 2518.71 | 2242.81 | 0.097629 | 1.7034 | 2(Loss) | true |
| Glaze | 1150.74 | 0.47783 | 288.953ms | 3370 | 1280 | 227963 | 2792.89 | 0.0475764 | 2.12448 | 3(Loss) | true |
| simdjson (ondemand) | 1081.21 | 0.269012 | 304.807ms | 3370 | 40 | 2557.69 | 2972.5 | 0.139978 | 2.27884 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2028.49 | 0.131317 | 188.57ms | 3370 | 320 | 1385.19 | 1584.38 | 0.0788333 | 1.20036 | 1(Win) | true |
| Jsonifier (two-stage) | 1837.82 | 0.16593 | 205.915ms | 3370 | 320 | 2694.36 | 1748.75 | 0.356125 | 1.32709 | 2(Loss) | true |
| Glaze | 1811.44 | 0.426241 | 211.989ms | 3370 | 2560 | 146408 | 1774.22 | 0.0705032 | 1.34642 | 3(Loss) | true |
| simdjson (ondemand) | 1691.86 | 0.279075 | 218.78ms | 3370 | 1280 | 35973.3 | 1899.61 | 0.0287971 | 1.44367 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10277.4 | 0.283909 | 37.5173ms | 3643 | 2560 | 2358.04 | 338.047 | 0.414269 | 0.222573 | 1(Win) | true |
| Glaze | 3463.76 | 0.66532 | 104.691ms | 3682 | 4890 | 222455 | 1013.76 | 0.287222 | 0.695471 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11128.7 | 0.586712 | 34.2799ms | 3643 | 320 | 1073.57 | 312.188 | 0.299401 | 0.203094 | 1(Win) | true |
| Glaze | 3978.96 | 0.355929 | 92.6371ms | 3682 | 160 | 1578.62 | 882.5 | 0 | 0.603955 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 260.432 | 0.140017 | 1837.1ms | 4953 | 2560 | 1.65101e+06 | 18137.3 | 0.0482663 | 9.49159 | 1(Win) | true |
| Jsonifier | 254.772 | 0.102294 | 1872.43ms | 4953 | 4890 | 1.75891e+06 | 18540.3 | 0.0425464 | 9.70301 | 2(Loss) | true |
| simdjson (ondemand) | 194.62 | 0.132508 | 2466.23ms | 4953 | 2560 | 2.64779e+06 | 24270.7 | 0.145868 | 12.7076 | 3(Loss) | true |
| Glaze | 187.039 | 0.249565 | 2606.72ms | 4953 | 640 | 2.54227e+06 | 25254.4 | 0.111491 | 13.2218 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 282.447 | 0.104039 | 1828.93ms | 4953 | 4890 | 1.48035e+06 | 16723.7 | 0.0595942 | 8.75168 | 1(Win) | true |
| Jsonifier | 276.614 | 0.137208 | 1864.18ms | 4953 | 2560 | 1.40536e+06 | 17076.3 | 0.00228747 | 8.93661 | 2(Loss) | true |
| simdjson (ondemand) | 202.166 | 0.485944 | 2506.5ms | 4953 | 320 | 4.12518e+06 | 23364.7 | 0.0494626 | 12.2314 | 3(Loss) | true |
| Glaze | 197.951 | 0.144397 | 2563.32ms | 4953 | 2560 | 3.03934e+06 | 23862.2 | 0.248951 | 12.4926 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1524.63 | 0.245278 | 292.639ms | 4630 | 4890 | 246751 | 2896.11 | 0.0965744 | 1.60888 | 1(Win) | true |
| Glaze | 950.947 | 0.28731 | 471.208ms | 4630 | 1280 | 227805 | 4643.28 | 0.0538123 | 2.58798 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1560.25 | 0.305052 | 289.035ms | 4630 | 160 | 11924.5 | 2830 | 0.0884173 | 1.5744 | 1(Win) | true |
| Glaze | 980.663 | 0.246481 | 458.008ms | 4630 | 2560 | 315304 | 4502.58 | 0.081484 | 2.50832 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 613.92 | 0.100121 | 1867.49ms | 11902 | 4890 | 1.67561e+06 | 18488.8 | 0.0406054 | 4.02658 | 1(Win) | true |
| Jsonifier | 591.049 | 0.172286 | 1945.95ms | 11902 | 1280 | 1.40122e+06 | 19204.2 | 0.0585466 | 4.1827 | 2(Loss) | true |
| simdjson (ondemand) | 458.623 | 0.137931 | 2491.98ms | 11902 | 2560 | 2.98327e+06 | 24749.4 | 0.031872 | 5.39236 | 3(Loss) | true |
| Glaze | 425.837 | 0.227181 | 2703.75ms | 11902 | 640 | 2.3468e+06 | 26654.8 | 0.0369168 | 5.80702 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 665.006 | 0.131171 | 1866.79ms | 11902 | 2560 | 1.28324e+06 | 17068.5 | 0.0492286 | 3.71753 | 1(Win) | true |
| Jsonifier | 637.044 | 0.10572 | 1936.5ms | 11902 | 4890 | 1.7351e+06 | 17817.6 | 0.00543633 | 3.88078 | 2(Loss) | true |
| simdjson (ondemand) | 487.46 | 0.0963105 | 2504.45ms | 11902 | 4890 | 2.45934e+06 | 23285.3 | 0.145477 | 5.07302 | 3(Loss) | true |
| Glaze | 447.782 | 0.224284 | 2690.92ms | 11902 | 1280 | 4.13726e+06 | 25348.6 | 0.544772 | 5.52339 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4181.68 | 0.206286 | 343.132ms | 14795 | 4890 | 236906 | 3374.15 | 0.113009 | 0.587428 | 1(Win) | true |
| Glaze | 2571.59 | 0.223271 | 558.221ms | 14795 | 2560 | 384177 | 5486.72 | 0.00996626 | 0.957983 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4279.96 | 0.101112 | 355.812ms | 14795 | 30 | 333.333 | 3296.67 | 0.10101 | 0.569783 | 1(Win) | true |
| Glaze | 2774.11 | 0.228445 | 516.855ms | 14795 | 2560 | 345608 | 5086.17 | 0.0399208 | 0.887787 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 690.33 | 0.107146 | 460.917ms | 3223 | 160 | 3641.51 | 4452.5 | 0.112423 | 3.54583 | 1(Win) | true |
| Jsonifier (two-stage) | 595.911 | 0.167608 | 529.476ms | 3223 | 4890 | 365472 | 5157.98 | 0.202422 | 4.11591 | 2(Loss) | true |
| Glaze | 503.059 | 0.150161 | 622.624ms | 3223 | 80 | 6734.18 | 6110 | 0.0817661 | 4.8809 | 3(Loss) | true |
| simdjson (ondemand) | 467.455 | 0.167829 | 663.507ms | 3223 | 4890 | 595503 | 6575.38 | 0.0497397 | 5.2611 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 880.399 | 0.0778127 | 422.522ms | 3223 | 160 | 1180.82 | 3491.25 | 0.503778 | 2.79341 | 1(Win) | true |
| Jsonifier (two-stage) | 725.061 | 0.34486 | 496.026ms | 3223 | 640 | 136785 | 4239.22 | 0.106775 | 3.38536 | 2(Loss) | true |
| Glaze | 603.74 | 0.195446 | 579.113ms | 3223 | 4890 | 484154 | 5091.08 | 0.415081 | 4.07923 | 3(Loss) | true |
| simdjson (ondemand) | 555.347 | 0.213438 | 619.871ms | 3223 | 4890 | 682410 | 5534.72 | 0.142014 | 4.43689 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7887.47 | 0.185557 | 42.702ms | 3223 | 4890 | 2556.87 | 389.693 | 0.833526 | 0.292855 | 1(Win) | true |
| Glaze | 2685.38 | 0.414066 | 117.944ms | 3223 | 4890 | 109839 | 1144.6 | 0.164254 | 0.900096 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9149.6 | 0.799691 | 43.7633ms | 3223 | 320 | 2309.46 | 335.938 | 0.0929368 | 0.249829 | 1(Win) | true |
| Glaze | 3156.05 | 0.179817 | 101.603ms | 3223 | 640 | 1962.81 | 973.906 | 0.694669 | 0.762716 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1072.98 | 0.172994 | 528.702ms | 5839 | 4890 | 394156 | 5189.78 | 0.0619399 | 2.28553 | 1(Win) | true |
| Jsonifier (two-stage) | 1045.85 | 0.0952956 | 552.296ms | 5839 | 160 | 4119.1 | 5324.38 | 0.0352278 | 2.34636 | 2(Loss) | true |
| simdjson (ondemand) | 821.962 | 0.219695 | 688.866ms | 5839 | 2560 | 567091 | 6774.65 | 0.0940739 | 2.99249 | 3(Loss) | true |
| Glaze | 804.307 | 0.226709 | 696.339ms | 5839 | 2560 | 630685 | 6923.36 | 0.194467 | 3.05709 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1314.18 | 0.240929 | 493.714ms | 5839 | 4890 | 509627 | 4237.24 | 0.222301 | 1.87168 | 1(Win) | true |
| Jsonifier (two-stage) | 1257.72 | 0.296897 | 508.06ms | 5839 | 2560 | 442344 | 4427.46 | 0.0450164 | 1.95642 | 2(Loss) | true |
| simdjson (ondemand) | 961.369 | 0.524601 | 649.406ms | 5839 | 1280 | 1.18186e+06 | 5792.27 | 0.0931526 | 2.56474 | 3(Loss) | true |
| Glaze | 949.295 | 0.231258 | 656.664ms | 5839 | 2560 | 471094 | 5865.94 | 0.237833 | 2.59652 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7615.3 | 0.503431 | 90.4155ms | 6938 | 4890 | 93558.3 | 868.855 | 0.120107 | 0.315397 | 1(Win) | true |
| Glaze | 3721.13 | 0.253158 | 170.457ms | 6960 | 80 | 1631.33 | 1783.75 | 0.070028 | 0.655539 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8360.55 | 0.155923 | 82.8371ms | 6938 | 640 | 974.545 | 791.406 | 0.0197394 | 0.286296 | 1(Win) | true |
| Glaze | 4686.72 | 0.206576 | 146.876ms | 6960 | 160 | 1369.5 | 1416.25 | 0.176835 | 0.520291 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1211.57 | 0.16105 | 391.264ms | 4857 | 160 | 6065.64 | 3823.12 | 0.0490196 | 2.02754 | 1(Win) | true |
| Jsonifier (two-stage) | 1030.48 | 0.197482 | 476.261ms | 4857 | 80 | 6303.8 | 4495 | 0.222965 | 2.38332 | 2(Loss) | true |
| Glaze | 926.399 | 0.112509 | 500.043ms | 4857 | 80 | 2531.65 | 5000 | 0 | 2.65733 | 3(Loss) | true |
| simdjson (ondemand) | 762.782 | 0.276486 | 630.936ms | 4857 | 40 | 11275.6 | 6072.5 | 0.0685683 | 3.23058 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1771.32 | 0.218651 | 311.591ms | 4857 | 40 | 1307.69 | 2615 | 0.191571 | 1.38615 | 1(Win) | true |
| Glaze | 1445.12 | 0.289546 | 369.193ms | 4857 | 4890 | 421187 | 3205.28 | 0.0303759 | 1.69792 | 2(Loss) | true |
| Jsonifier (two-stage) | 1334.59 | 0.27481 | 383.891ms | 4857 | 4890 | 444852 | 3470.74 | 0.296707 | 1.84039 | 3(Loss) | true |
| simdjson (ondemand) | 1055.73 | 0.328341 | 488.724ms | 4857 | 40 | 8301.28 | 4387.5 | 0.132777 | 2.32977 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6824.3 | 0.678081 | 58.2213ms | 4857 | 80 | 1694.62 | 678.75 | 0.184502 | 0.345442 | 1(Win) | true |
| Glaze | 3112.22 | 0.289679 | 152.075ms | 4857 | 4890 | 90894.5 | 1488.32 | 0.0658461 | 0.781067 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10336.4 | 0.624266 | 48.1369ms | 4857 | 320 | 2504.31 | 448.125 | 0.139276 | 0.225304 | 1(Win) | true |
| Glaze | 3734.37 | 0.333988 | 127.006ms | 4857 | 4890 | 83921.3 | 1240.37 | 0.234312 | 0.648772 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1414.14 | 0.171638 | 456.497ms | 6701 | 4890 | 294192 | 4519.06 | 0.395652 | 1.73985 | 1(Win) | true |
| Jsonifier (two-stage) | 1308.54 | 0.21065 | 504.696ms | 6701 | 80 | 8466.77 | 4883.75 | 0.0768443 | 1.88127 | 2(Loss) | true |
| Glaze | 1226.39 | 0.20945 | 524.959ms | 6701 | 4890 | 582497 | 5210.9 | 2.60608e-05 | 2.00823 | 3(Loss) | true |
| simdjson (ondemand) | 1015.25 | 0.190134 | 637.758ms | 6701 | 4890 | 700429 | 6294.6 | 0.0271831 | 2.42767 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1873.38 | 0.137911 | 376.737ms | 6701 | 80 | 1770.57 | 3411.25 | 0.03663 | 1.31187 | 1(Win) | true |
| Glaze | 1828.49 | 0.203612 | 405.012ms | 6701 | 40 | 2025.64 | 3495 | 0.0476644 | 1.34567 | 2(Loss) | true |
| Jsonifier (two-stage) | 1722.53 | 0.23243 | 421.934ms | 6701 | 40 | 2974.36 | 3710 | 0 | 1.42695 | 3(Loss) | true |
| simdjson (ondemand) | 1441.48 | 0.249761 | 499.166ms | 6701 | 30 | 3678.16 | 4433.33 | 0 | 1.70899 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7685.79 | 0.267229 | 101.114ms | 7376 | 1280 | 7656.71 | 915.234 | 0.0256148 | 0.313137 | 1(Win) | true |
| Glaze | 3195.14 | 0.141399 | 226.171ms | 7376 | 320 | 3101 | 2201.56 | 0.441973 | 0.76534 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7968.06 | 0.239271 | 90.6279ms | 7376 | 320 | 1427.8 | 882.812 | 0.106308 | 0.302119 | 1(Win) | true |
| Glaze | 3576.02 | 0.272092 | 200.441ms | 7376 | 4890 | 140082 | 1967.08 | 0.124679 | 0.682917 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1258.18 | 0.318514 | 131.809ms | 1691 | 4890 | 81501.2 | 1281.74 | 0.162785 | 1.92481 | 1(Win) | true |
| Glaze | 1121.85 | 0.274115 | 147.891ms | 1691 | 160 | 2484.28 | 1437.5 | 0.174216 | 2.16037 | 2(Loss) | true |
| Jsonifier (two-stage) | 1066.39 | 0.388113 | 154.356ms | 1691 | 2560 | 88188.7 | 1512.27 | 0.227826 | 2.27747 | 3(Loss) | true |
| simdjson (ondemand) | 691.945 | 0.161392 | 245.716ms | 1691 | 160 | 2263.76 | 2330.62 | 0.0805153 | 3.52868 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1693.64 | 0.293722 | 119.22ms | 1691 | 320 | 2503.04 | 952.188 | 0.0328084 | 1.42235 | 1(Win) | true |
| Glaze | 1460.25 | 0.142798 | 134.96ms | 1691 | 320 | 795.846 | 1104.38 | 0.282167 | 1.65546 | 2(Loss) | true |
| Jsonifier (two-stage) | 1410.75 | 0.172477 | 140.063ms | 1691 | 640 | 2487.87 | 1143.12 | 0.164294 | 1.71463 | 3(Loss) | true |
| simdjson (ondemand) | 826.08 | 0.145047 | 220.791ms | 1691 | 320 | 2565.73 | 1952.19 | 0.0801025 | 2.95727 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9653.42 | 0.350129 | 23.1313ms | 1996 | 640 | 305.067 | 197.188 | 0.786164 | 0.221763 | 1(Win) | true |
| Glaze | 3690.86 | 0.14952 | 55.6614ms | 1996 | 2560 | 1522.31 | 515.742 | 0.309574 | 0.630036 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12538.1 | 0.470699 | 18.2815ms | 1996 | 4890 | 2497.2 | 151.82 | 0.776282 | 0.164378 | 1(Win) | true |
| Glaze | 4493.71 | 0.309592 | 45.6288ms | 1996 | 4890 | 8410.03 | 423.599 | 0.0658767 | 0.510826 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1355.36 | 0.169294 | 158.063ms | 2158 | 640 | 4229.17 | 1518.44 | 0.309661 | 1.79382 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1296.4 | 0.402684 | 175.373ms | 2158 | 40 | 1634.62 | 1587.5 | 0.052521 | 1.88036 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1292.07 | 0.143522 | 167.546ms | 2158 | 320 | 1672.32 | 1592.81 | 0.0196232 | 1.88631 | 2(Tie) | true |
| simdjson (ondemand) | 879.73 | 0.299744 | 238.907ms | 2158 | 4890 | 240445 | 2339.39 | 0.00785655 | 2.78137 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1754.37 | 0.326148 | 140.939ms | 2158 | 2560 | 37473.9 | 1173.09 | 0.063228 | 1.37989 | 1(Win) | true |
| Glaze | 1723.1 | 0.171815 | 143.074ms | 2158 | 320 | 1347.57 | 1194.38 | 0.052356 | 1.40589 | 2(Loss) | true |
| Jsonifier (two-stage) | 1593.96 | 0.408427 | 152.871ms | 2158 | 4890 | 135984 | 1291.15 | 0.234464 | 1.52152 | 3(Loss) | true |
| simdjson (ondemand) | 1056.75 | 0.410598 | 221.393ms | 2158 | 40 | 2557.69 | 1947.5 | 0.214408 | 2.31345 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8398.05 | 0.915701 | 35.6906ms | 2866 | 4890 | 43432.2 | 325.46 | 1.9906 | 0.271059 | 1(Win) | true |
| Glaze | 3288.1 | 0.662856 | 85.0521ms | 2866 | 80 | 2428.8 | 831.25 | 0.15015 | 0.726758 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10601.6 | 0.535628 | 29.1706ms | 2866 | 1280 | 2440.87 | 257.812 | 1.31579 | 0.209842 | 1(Win) | true |
| Glaze | 4366.95 | 0.487904 | 71.3857ms | 2866 | 4890 | 45600.8 | 625.89 | 0.0485358 | 0.538171 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1319.37 | 0.330875 | 327.403ms | 4390 | 2560 | 282205 | 3173.2 | 0.0221533 | 1.85695 | 1(Win) | true |
| Jsonifier (two-stage) | 1107.87 | 0.316317 | 390.626ms | 4390 | 1280 | 182897 | 3778.98 | 0.0599174 | 2.21803 | 2(Loss) | true |
| Glaze | 826.923 | 0.217958 | 517.541ms | 4390 | 4890 | 595461 | 5062.9 | 0.0627963 | 2.97749 | 3(Loss) | true |
| simdjson (ondemand) | 679.28 | 0.182164 | 632.239ms | 4390 | 30 | 3781.61 | 6163.33 | 0 | 3.62912 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1529.23 | 0.251072 | 313.288ms | 4390 | 4890 | 231039 | 2737.73 | 0.0583761 | 1.60328 | 1(Win) | true |
| Jsonifier (two-stage) | 1283.75 | 0.16807 | 373.549ms | 4390 | 80 | 2403.48 | 3261.25 | 0.115119 | 1.91294 | 2(Loss) | true |
| Glaze | 993.122 | 0.074501 | 476.268ms | 4390 | 160 | 1578.22 | 4215.62 | 0.0444972 | 2.47704 | 3(Loss) | true |
| simdjson (ondemand) | 700.105 | 0.240996 | 665.475ms | 4390 | 40 | 8307.69 | 5980 | 0.111607 | 3.52018 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9201.39 | 0.867117 | 56.2034ms | 4390 | 160 | 2490.57 | 455 | 0.546448 | 0.256343 | 1(Win) | true |
| Glaze | 2892.19 | 0.350164 | 148.106ms | 4390 | 4890 | 125640 | 1447.57 | 0.018087 | 0.837589 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9872.67 | 0.199692 | 46.2833ms | 4390 | 2560 | 1835.78 | 424.062 | 0.0368596 | 0.235985 | 1(Win) | true |
| Glaze | 3275.46 | 0.2846 | 131.226ms | 4390 | 4890 | 64708.9 | 1278.18 | 0.00181238 | 0.738361 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2284.43 | 0.17232 | 404.421ms | 9378 | 40 | 1820.51 | 3915 | 0.0425894 | 1.07472 | 1(Win) | true |
| Jsonifier (two-stage) | 2102.46 | 0.239325 | 431.873ms | 9378 | 4890 | 506814 | 4253.84 | 0.197572 | 1.16995 | 2(Loss) | true |
| Glaze | 1486.95 | 0.326089 | 615.228ms | 9378 | 1280 | 492388 | 6014.69 | 0.341475 | 1.65739 | 3(Loss) | true |
| simdjson (ondemand) | 1358.4 | 0.245866 | 669.837ms | 9378 | 2560 | 670816 | 6583.91 | 0.0604803 | 1.81508 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2665.74 | 0.237445 | 384.134ms | 9378 | 40 | 2538.46 | 3355 | 0.14881 | 0.923209 | 1(Win) | true |
| Jsonifier (two-stage) | 2369.47 | 0.213161 | 422.648ms | 9378 | 4890 | 316549 | 3774.5 | 0.250672 | 1.0375 | 2(Loss) | true |
| Glaze | 1711.98 | 0.178067 | 561.625ms | 9378 | 4890 | 423154 | 5224.09 | 0.193067 | 1.43876 | 3(Loss) | true |
| simdjson (ondemand) | 1423.28 | 0.177032 | 694.26ms | 9378 | 4890 | 605132 | 6283.76 | 0.14691 | 1.73198 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11543.7 | 0.367929 | 98.4784ms | 11521 | 4890 | 59969.1 | 951.8 | 0.314734 | 0.208677 | 1(Win) | true |
| Glaze | 3891.67 | 0.282514 | 293.362ms | 11521 | 2560 | 162865 | 2823.28 | 0.162997 | 0.630285 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12931 | 0.754941 | 87.0738ms | 11521 | 2560 | 105338 | 849.688 | 0.295094 | 0.185544 | 1(Win) | true |
| Glaze | 4399.04 | 0.108557 | 259.836ms | 11521 | 640 | 4704.98 | 2497.66 | 0.243385 | 0.556988 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1593.81 | 0.0732504 | 291.636ms | 4669 | 320 | 1340.13 | 2793.75 | 0.111732 | 1.53933 | 1(Win) | true |
| Jsonifier (two-stage) | 1162.73 | 0.311651 | 400.528ms | 4669 | 640 | 91161 | 3829.53 | 0.394213 | 2.1147 | 2(Loss) | true |
| Glaze | 960.152 | 0.117451 | 474.636ms | 4669 | 80 | 2373.42 | 4637.5 | 0.107701 | 2.56262 | 3(Loss) | true |
| simdjson (ondemand) | 852.6 | 0.128036 | 541.96ms | 4669 | 40 | 1788.46 | 5222.5 | 0.239923 | 2.8926 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1720.02 | 0.10268 | 275.751ms | 4669 | 160 | 1130.5 | 2588.75 | 0.145068 | 1.42346 | 1(Win) | true |
| Jsonifier (two-stage) | 1226.39 | 0.21044 | 378.135ms | 4669 | 4890 | 285467 | 3630.74 | 0.080791 | 2.00427 | 2(Loss) | true |
| Glaze | 1065.24 | 0.123345 | 442.116ms | 4669 | 80 | 2126.58 | 4180 | 0.0598444 | 2.30288 | 3(Loss) | true |
| simdjson (ondemand) | 951.02 | 0.378955 | 496.354ms | 4669 | 640 | 201476 | 4682.03 | 0.871878 | 2.58876 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12773.3 | 0.567189 | 38.425ms | 4669 | 640 | 2501.93 | 348.594 | 0.044843 | 0.17949 | 1(Win) | true |
| Glaze | 2883.91 | 0.383354 | 157.858ms | 4669 | 2560 | 89686.3 | 1543.98 | 0.0404961 | 0.843386 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14524.6 | 0.225861 | 33.8227ms | 4669 | 1280 | 613.663 | 306.562 | 0 | 0.156002 | 1(Win) | true |
| Glaze | 3428.45 | 0.256022 | 142.839ms | 4669 | 80 | 884.494 | 1298.75 | 0.858779 | 0.708251 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2021.88 | 0.213369 | 378.158ms | 7932 | 4890 | 311622 | 3741.35 | 0.132888 | 1.216 | 1(Win) | true |
| Jsonifier (two-stage) | 1767.93 | 0.135958 | 424.39ms | 7932 | 80 | 2707.28 | 4278.75 | 0.145858 | 1.38829 | 2(Loss) | true |
| simdjson (ondemand) | 1426.43 | 0.0634944 | 549.609ms | 7932 | 160 | 1814.07 | 5303.12 | 0.129809 | 1.72646 | 3(Loss) | true |
| Glaze | 1308.46 | 0.107008 | 585.735ms | 7932 | 80 | 3061.71 | 5781.25 | 0.0648228 | 1.8855 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2166.91 | 0.0610541 | 367.344ms | 7932 | 320 | 1453.66 | 3490.94 | 0.188341 | 1.1338 | 1(Win) | true |
| Jsonifier (two-stage) | 1936.83 | 0.0856891 | 416.931ms | 7932 | 160 | 1792.06 | 3905.62 | 0.144231 | 1.26941 | 2(Loss) | true |
| simdjson (ondemand) | 1580.68 | 0.090476 | 501.149ms | 7932 | 160 | 2999.61 | 4785.62 | 0.0130617 | 1.55672 | 3(Loss) | true |
| Glaze | 1431.74 | 0.168977 | 547.382ms | 7932 | 4890 | 389766 | 5283.48 | 0.177754 | 1.72061 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10641.2 | 0.216349 | 87.6929ms | 9249 | 640 | 2058.27 | 828.906 | 0.469043 | 0.225921 | 1(Win) | true |
| Glaze | 3615.44 | 0.155331 | 253.951ms | 9249 | 320 | 4595.51 | 2439.69 | 0.24278 | 0.677138 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11754.6 | 0.225392 | 78.334ms | 9249 | 2560 | 7323.02 | 750.391 | 0.176678 | 0.203274 | 1(Win) | true |
| Glaze | 4043.8 | 0.201323 | 227.747ms | 9249 | 80 | 1542.72 | 2181.25 | 0.0573394 | 0.604909 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 251.109 | 0.285532 | 1763.73ms | 4604 | 640 | 1.59528e+06 | 17485.3 | 0.157523 | 9.84405 | 1(Win) | true |
| Jsonifier (two-stage) | 237.736 | 0.135518 | 1870.84ms | 4604 | 2560 | 1.60366e+06 | 18468.9 | 0.258916 | 10.3986 | 2(Loss) | true |
| simdjson (ondemand) | 201.562 | 0.119199 | 2209.53ms | 4604 | 4890 | 3.29691e+06 | 21783.4 | 0.0556119 | 12.2676 | 3(Loss) | true |
| Glaze | 169.073 | 0.0852336 | 2629.3ms | 4604 | 4890 | 2.39581e+06 | 25969.3 | 0.0733128 | 14.6277 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 279.31 | 0.295608 | 1727.62ms | 4604 | 640 | 1.382e+06 | 15719.8 | 0.0784618 | 8.84906 | 1(Win) | true |
| Jsonifier (two-stage) | 265.78 | 0.114574 | 1805.11ms | 4604 | 4890 | 1.75189e+06 | 16520.1 | 0.149778 | 9.3003 | 2(Loss) | true |
| simdjson (ondemand) | 222.954 | 0.10163 | 2105.94ms | 4604 | 4890 | 1.95882e+06 | 19693.4 | 0.408665 | 11.09 | 3(Loss) | true |
| Glaze | 182.716 | 0.266768 | 2553.54ms | 4604 | 640 | 2.63007e+06 | 24030.3 | 0.461173 | 13.5355 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2348.02 | 0.125156 | 208.727ms | 4918 | 80 | 500 | 1997.5 | 0 | 1.03933 | 1(Win) | true |
| Glaze | 769.983 | 0.168306 | 582.316ms | 4604 | 4890 | 450416 | 5702.35 | 0.07242 | 3.20009 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2483.06 | 0.544143 | 190.565ms | 4918 | 2560 | 270439 | 1888.87 | 0.259175 | 0.982682 | 1(Win) | true |
| Glaze | 804.161 | 0.100948 | 556.758ms | 4604 | 80 | 2430.38 | 5460 | 0.183486 | 3.06503 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 929.973 | 0.0933614 | 1911.44ms | 18245 | 40 | 12205.1 | 18710 | 0.124555 | 2.65882 | 1(Win) | true |
| Jsonifier | 861.776 | 0.469078 | 2063.67ms | 18245 | 320 | 2.87038e+06 | 20190.6 | 0.114665 | 2.8686 | 2(Loss) | true |
| simdjson (ondemand) | 773.668 | 0.140366 | 2322.71ms | 18245 | 30 | 29896.6 | 22490 | 0.19305 | 3.19268 | 3(Loss) | true |
| Glaze | 603.532 | 0.200144 | 2939.14ms | 18245 | 1280 | 4.26171e+06 | 28829.9 | 0.0805476 | 4.098 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1030.49 | 0.0888362 | 1864.99ms | 18245 | 40 | 9000 | 16885 | 0.128484 | 2.39935 | 1(Win) | true |
| Jsonifier | 947.133 | 0.180406 | 1987.94ms | 18245 | 1280 | 1.40598e+06 | 18371 | 0.061625 | 2.61018 | 2(Loss) | true |
| simdjson (ondemand) | 835.653 | 0.100711 | 2207.03ms | 18245 | 4890 | 2.15029e+06 | 20821.8 | 0.0490912 | 2.95907 | 3(Loss) | true |
| Glaze | 645.634 | 0.170728 | 2842.48ms | 18245 | 1280 | 2.70979e+06 | 26949.9 | 0.00956544 | 3.83085 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7251.57 | 0.128434 | 346.691ms | 24893 | 160 | 2828.62 | 3273.75 | 0.0764234 | 0.337666 | 1(Win) | true |
| Glaze | 3008.55 | 0.0692302 | 793.007ms | 24579 | 80 | 2327.53 | 7791.25 | 0.112179 | 0.819403 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7737.56 | 0.123868 | 322.609ms | 24893 | 160 | 2310.93 | 3068.12 | 0.345108 | 0.318427 | 1(Win) | true |
| Glaze | 3358.84 | 0.174476 | 711.469ms | 24579 | 4890 | 724985 | 6978.71 | 0.0178981 | 0.734288 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 300.881 | 0.106375 | 396.557ms | 1219 | 160 | 2702.83 | 3863.75 | 0.0969619 | 8.18332 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 299.621 | 0.191438 | 406.981ms | 1219 | 30 | 1655.17 | 3880 | 0.692042 | 8.17815 | 1(Tie) | true |
| simdjson (ondemand) | 204.311 | 0.250132 | 588.404ms | 1219 | 40 | 8102.56 | 5690 | 0.233781 | 12.0609 | 3(Loss) | true |
| Glaze | 190.033 | 0.184044 | 633.607ms | 1219 | 40 | 5070.51 | 6117.5 | 0.095264 | 12.9764 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 375.066 | 0.411727 | 334.163ms | 1219 | 1280 | 208460 | 3099.53 | 0.0403449 | 6.54508 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 373.609 | 0.246712 | 329.636ms | 1219 | 4890 | 288178 | 3111.62 | 0.166436 | 6.57022 | 1(Tie) | true |
| simdjson (ondemand) | 317.631 | 0.106151 | 393.682ms | 1219 | 160 | 2415.09 | 3660 | 0.205339 | 7.73752 | 3(Loss) | true |
| Glaze | 285.371 | 0.121517 | 443.656ms | 1219 | 80 | 1960.44 | 4073.75 | 0.0306937 | 8.62081 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1516.31 | 0.486378 | 81.7377ms | 1251 | 4890 | 71613.7 | 786.81 | 0.235538 | 1.5817 | 1(Win) | true |
| Glaze | 772.175 | 0.134448 | 150.657ms | 1181 | 640 | 2461.24 | 1458.59 | 0.2884 | 3.13907 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1622.27 | 0.44453 | 76.3119ms | 1251 | 4890 | 52261.3 | 735.419 | 0.0251414 | 1.47117 | 1(Win) | true |
| Glaze | 774.082 | 0.27116 | 145.151ms | 1181 | 160 | 2490.57 | 1455 | 0.258398 | 3.13535 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 519.869 | 0.22948 | 400.554ms | 2157 | 4890 | 403193 | 3956.91 | 5.04701e-05 | 4.72959 | 1(Win) | true |
| Jsonifier | 484.579 | 0.246289 | 432.617ms | 2157 | 2560 | 279835 | 4245.08 | 0.0386626 | 5.07635 | 2(Loss) | true |
| simdjson (ondemand) | 354.921 | 0.171575 | 587.422ms | 2157 | 4890 | 483562 | 5795.87 | 0.0725681 | 6.94297 | 3(Loss) | true |
| Glaze | 314.549 | 0.21092 | 662.133ms | 2157 | 2560 | 487078 | 6539.77 | 0.00358372 | 7.83902 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 656.819 | 0.117998 | 347.862ms | 2157 | 160 | 2185.14 | 3131.88 | 0.258758 | 3.73766 | 1(Win) | true |
| Jsonifier | 599.321 | 0.303043 | 366.652ms | 2157 | 1280 | 138484 | 3432.34 | 0.0182124 | 4.10038 | 2(Loss) | true |
| simdjson (ondemand) | 581.199 | 0.188012 | 381.367ms | 2157 | 4890 | 216538 | 3539.37 | 0.0140968 | 4.22879 | 3(Loss) | true |
| Glaze | 467.285 | 0.239703 | 473.061ms | 2157 | 2560 | 285052 | 4402.19 | 0.11193 | 5.26571 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2695.63 | 0.116946 | 94.9125ms | 2566 | 640 | 721.342 | 907.812 | 0.0687994 | 0.892289 | 1(Win) | true |
| Glaze | 1398.16 | 0.429827 | 176.073ms | 2507 | 30 | 1620.69 | 1710 | 0.194553 | 1.73777 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2831.1 | 0.219171 | 91.0958ms | 2566 | 640 | 2296.95 | 864.375 | 0.108578 | 0.848225 | 1(Win) | true |
| Glaze | 1558.36 | 0.122334 | 158.156ms | 2507 | 640 | 2254.47 | 1534.22 | 0.0712396 | 1.55966 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1685.11 | 0.231331 | 207.554ms | 3450 | 160 | 3264.15 | 1952.5 | 0.0639795 | 1.44991 | 1(Win) | true |
| Jsonifier (two-stage) | 1450.83 | 0.365179 | 230.221ms | 3450 | 4890 | 335373 | 2267.79 | 0.315277 | 1.68548 | 2(Loss) | true |
| Glaze | 1152.93 | 0.196569 | 291.825ms | 3450 | 80 | 2517.41 | 2853.75 | 0.218531 | 2.12548 | 3(Loss) | true |
| simdjson (ondemand) | 1109.2 | 0.136613 | 302.562ms | 3450 | 160 | 2627.36 | 2966.25 | 0.0843526 | 2.21348 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2043.28 | 0.294189 | 201.114ms | 3450 | 4890 | 109735 | 1610.25 | 0.381145 | 1.19181 | 1(Win) | true |
| Jsonifier (two-stage) | 1759.26 | 0.301752 | 223.344ms | 3450 | 4890 | 155735 | 1870.2 | 0.0673742 | 1.38549 | 2(Loss) | true |
| Glaze | 1446.23 | 0.115106 | 277.085ms | 3450 | 320 | 2194.36 | 2275 | 0.275482 | 1.69161 | 3(Loss) | true |
| simdjson (ondemand) | 1282.45 | 0.469168 | 305.064ms | 3450 | 1280 | 185450 | 2565.55 | 0.253389 | 1.91071 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12541.5 | 0.531775 | 29.2352ms | 3450 | 2560 | 4982.39 | 262.344 | 0.680272 | 0.177696 | 1(Win) | true |
| Glaze | 4439.62 | 0.26432 | 78.5873ms | 3450 | 640 | 2455.77 | 741.094 | 0.0632111 | 0.535934 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15761.3 | 0.757877 | 23.939ms | 3450 | 320 | 800.94 | 208.75 | 0.3003 | 0.136719 | 1(Win) | true |
| Glaze | 5457.59 | 0.329786 | 63.5428ms | 3450 | 4890 | 19329.1 | 602.863 | 0.634406 | 0.430531 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1723.74 | 0.107315 | 245.946ms | 4321 | 320 | 2106.19 | 2390.62 | 0.260756 | 1.42071 | 1(Win) | true |
| Jsonifier (two-stage) | 1683.26 | 0.119856 | 260.08ms | 4321 | 320 | 2755.09 | 2448.12 | 0.0765306 | 1.45835 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1356.3 | 0.567265 | 313.87ms | 4321 | 1280 | 380222 | 3038.28 | 0.0668106 | 1.81021 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1354.05 | 0.302361 | 313.709ms | 4321 | 30 | 2540.23 | 3043.33 | 0.109409 | 1.81113 | 3(Tie) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2127.79 | 0.46206 | 237.886ms | 4321 | 30 | 2402.3 | 1936.67 | 0.343053 | 1.13979 | 1(Win) | true |
| Jsonifier (two-stage) | 1857.85 | 0.339874 | 264.337ms | 4321 | 4890 | 277900 | 2218.06 | 0.688488 | 1.31626 | 2(Loss) | true |
| Glaze | 1681.97 | 0.326792 | 293.753ms | 4321 | 40 | 2564.1 | 2450 | 0.13587 | 1.45868 | 3(Loss) | true |
| simdjson (ondemand) | 1582.27 | 0.164501 | 314.447ms | 4321 | 160 | 2936.71 | 2604.38 | 0.120135 | 1.55115 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8042.4 | 0.506907 | 59.3092ms | 4654 | 320 | 2504.31 | 551.875 | 0.3386 | 0.292493 | 1(Win) | true |
| Glaze | 4392.85 | 0.539126 | 104.246ms | 4654 | 4890 | 145094 | 1010.37 | 0.346925 | 0.546999 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12528.7 | 0.277994 | 39.0427ms | 4654 | 2560 | 2482.84 | 354.258 | 1.55655 | 0.183278 | 1(Win) | true |
| Glaze | 5174.1 | 0.371849 | 88.8021ms | 4654 | 4890 | 49753.9 | 857.812 | 0.0182861 | 0.461427 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 6850.45 | 0.203633 | 44.1278ms | 2889 | 320 | 214.636 | 402.188 | 0.847458 | 0.338796 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6826.58 | 0.198219 | 44.0684ms | 2889 | 640 | 409.6 | 403.594 | 0.271739 | 0.338377 | 1(Tie) | true |
| simdjson (ondemand) | 4995.2 | 0.358437 | 65.806ms | 2889 | 640 | 2501.47 | 551.562 | 0.169683 | 0.472905 | 3(Loss) | true |
| Glaze | 3051.76 | 0.141873 | 95.1308ms | 2889 | 320 | 524.98 | 902.812 | 0.103734 | 0.788968 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 7466.89 | 0.350528 | 41.3828ms | 2889 | 1280 | 2141.27 | 368.984 | 0.0635593 | 0.308149 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7429.14 | 0.342613 | 41.7037ms | 2889 | 1280 | 2066.5 | 370.859 | 0.0631579 | 0.311305 | 1(Tie) | true |
| simdjson (ondemand) | 5416.39 | 0.240678 | 55.5042ms | 2889 | 1280 | 1918.48 | 508.672 | 0.716682 | 0.434018 | 3(Loss) | true |
| Glaze | 3165.72 | 0.293922 | 95.2664ms | 2889 | 320 | 2093.95 | 870.312 | 0.25198 | 0.757784 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 7625.39 | 0.50029 | 51.5553ms | 3808 | 320 | 1816.61 | 476.25 | 0.131406 | 0.305699 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7615.4 | 0.495032 | 51.6922ms | 3808 | 320 | 1783.31 | 476.875 | 0 | 0.307427 | 1(Tie) | true |
| simdjson (ondemand) | 5971.79 | 0.177733 | 72.1472ms | 3808 | 640 | 747.653 | 608.125 | 0.460358 | 0.397042 | 3(Loss) | true |
| Glaze | 3654.43 | 0.274053 | 106.08ms | 3808 | 80 | 593.354 | 993.75 | 0.37594 | 0.661322 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 8488.75 | 0.414331 | 47.8029ms | 3808 | 640 | 2010.86 | 427.812 | 0.29304 | 0.274631 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8371.9 | 0.711073 | 47.4742ms | 3808 | 4890 | 46524.6 | 433.783 | 0.404926 | 0.2781 | 1(Tie) | true |
| simdjson (ondemand) | 6358.14 | 0.221748 | 61.8862ms | 3808 | 1280 | 2053.36 | 571.172 | 0.0136799 | 0.37133 | 3(Loss) | true |
| Glaze | 3753.58 | 0.271049 | 109.245ms | 3808 | 320 | 2200.63 | 967.5 | 0.129032 | 0.640344 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1687.86 | 0.360173 | 173.341ms | 2889 | 2560 | 88488.4 | 1632.34 | 0.0430931 | 1.43919 | 1(Win) | true |
| simdjson (ondemand) | 1572.13 | 0.33628 | 181.009ms | 2889 | 80 | 2778.48 | 1752.5 | 0.142857 | 1.55419 | 2(Loss) | true |
| Glaze | 1424.32 | 0.194723 | 203.489ms | 2889 | 160 | 2270.05 | 1934.38 | 0.16129 | 1.71553 | 3(Loss) | true |
| Jsonifier (two-stage) | 1384.07 | 0.152986 | 205.547ms | 2889 | 160 | 1483.88 | 1990.62 | 0.0941029 | 1.76644 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1968.52 | 0.353254 | 162.345ms | 2889 | 4890 | 119536 | 1399.61 | 0.448705 | 1.23428 | 1(Win) | true |
| simdjson (ondemand) | 1750.01 | 0.219907 | 173.332ms | 2889 | 160 | 1917.85 | 1574.38 | 0.118953 | 1.38651 | 2(Loss) | true |
| Glaze | 1637.54 | 0.254084 | 188.117ms | 2889 | 80 | 1462.03 | 1682.5 | 0 | 1.4911 | 3(Loss) | true |
| Jsonifier (two-stage) | 1584 | 0.222764 | 193.399ms | 2889 | 160 | 2402.12 | 1739.38 | 0.17934 | 1.53923 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8318.64 | 0.569771 | 37.6523ms | 2963 | 640 | 2397.4 | 339.688 | 0.092081 | 0.274589 | 1(Win) | true |
| Glaze | 4253.23 | 0.414431 | 76.9111ms | 2963 | 320 | 2425.94 | 664.375 | 0 | 0.554309 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9904.01 | 0.490805 | 31.7763ms | 2963 | 640 | 1254.99 | 285.312 | 0.976139 | 0.227934 | 1(Win) | true |
| Glaze | 4932.08 | 0.654637 | 59.9665ms | 2963 | 2560 | 36011.7 | 572.93 | 0.362666 | 0.476532 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2002.72 | 0.348112 | 195.561ms | 3808 | 30 | 1195.4 | 1813.33 | 0.184162 | 1.21396 | 1(Win) | true |
| Jsonifier | 1864.75 | 0.203353 | 201.567ms | 3808 | 160 | 2509.43 | 1947.5 | 0.192184 | 1.31094 | 2(Loss) | true |
| Jsonifier (two-stage) | 1703.47 | 0.173348 | 225.994ms | 3808 | 160 | 2185.14 | 2131.88 | 0.0293255 | 1.43539 | 3(Loss) | true |
| Glaze | 1625.78 | 0.167879 | 232.556ms | 3808 | 160 | 2250 | 2233.75 | 0 | 1.50443 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2213.86 | 0.304105 | 178.463ms | 3808 | 4890 | 121688 | 1640.39 | 0.0976643 | 1.10081 | 1(Win) | true |
| Jsonifier | 2130.55 | 0.0754751 | 189.759ms | 3808 | 640 | 1059.25 | 1704.53 | 0.174472 | 1.1429 | 2(Loss) | true |
| Jsonifier (two-stage) | 1912.62 | 0.219595 | 209.448ms | 3808 | 80 | 1390.82 | 1898.75 | 0.197889 | 1.27317 | 3(Loss) | true |
| Glaze | 1837.62 | 0.242268 | 217.629ms | 3808 | 80 | 1833.86 | 1976.25 | 0.189394 | 1.3313 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7070.34 | 0.775923 | 61.6143ms | 4300 | 80 | 1620.25 | 580 | 0 | 0.332756 | 1(Win) | true |
| Glaze | 3773.03 | 0.388784 | 111.993ms | 4300 | 4890 | 87313.8 | 1086.87 | 0.121993 | 0.640417 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7719.15 | 0.488503 | 57.3503ms | 4300 | 320 | 2155.17 | 531.25 | 0 | 0.305612 | 1(Win) | true |
| Glaze | 4758 | 0.22293 | 90.3572ms | 4300 | 640 | 2362.68 | 861.875 | 0.218023 | 0.504162 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1587.54 | 0.283184 | 299.095ms | 4557 | 40 | 2403.85 | 2737.5 | 0.0304507 | 1.54732 | 1(Win) | true |
| Glaze | 1522.06 | 0.214691 | 297.294ms | 4557 | 4890 | 183753 | 2855.28 | 0.0260927 | 1.61101 | 2(Loss) | true |
| Jsonifier (two-stage) | 1381.64 | 0.216665 | 320.982ms | 4557 | 4890 | 227119 | 3145.46 | 0.116597 | 1.77653 | 3(Loss) | true |
| simdjson (ondemand) | 1253.79 | 0.219858 | 350.219ms | 4557 | 4890 | 283989 | 3466.2 | 0.0379091 | 1.95926 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2046.71 | 0.435319 | 252.033ms | 4557 | 2560 | 218727 | 2123.36 | 0.26055 | 1.19513 | 1(Win) | true |
| Glaze | 1917.72 | 0.309456 | 270.253ms | 4557 | 4890 | 240488 | 2266.18 | 0.0864368 | 1.2767 | 2(Loss) | true |
| simdjson (ondemand) | 1468.17 | 0.472603 | 336.331ms | 4557 | 1280 | 250500 | 2960.08 | 0.2396 | 1.67103 | 3(Loss) | true |
| Jsonifier (two-stage) | 1033.51 | 0.118906 | 295.532ms | 4557 | 40 | 1000 | 4205 | 0.119048 | 2.3826 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9727.48 | 0.813466 | 49.8653ms | 4743 | 160 | 2289.31 | 465 | 0 | 0.238592 | 1(Win) | true |
| Glaze | 5219.79 | 0.301685 | 90.6449ms | 4743 | 1280 | 8748.14 | 866.562 | 0.448752 | 0.460008 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19042.2 | 0.461787 | 26.8067ms | 4743 | 2560 | 3080.3 | 237.539 | 0.979741 | 0.115782 | 1(Win) | true |
| Glaze | 6717.33 | 0.578842 | 70.325ms | 4743 | 4890 | 74291.9 | 673.374 | 0.0196134 | 0.354052 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1688.64 | 0.319642 | 317.727ms | 5312 | 30 | 2758.62 | 3000 | 0 | 1.45301 | 1(Win) | true |
| Jsonifier | 1590.56 | 0.211815 | 337.901ms | 5312 | 40 | 1820.51 | 3185 | 0.157233 | 1.54264 | 2(Loss) | true |
| Jsonifier (two-stage) | 1512.85 | 0.27809 | 346.332ms | 5312 | 2560 | 221991 | 3348.59 | 0.202566 | 1.62298 | 3(Loss) | true |
| simdjson (ondemand) | 1454.16 | 0.16502 | 351.676ms | 5312 | 80 | 2643.99 | 3483.75 | 0.0358938 | 1.68836 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2128.96 | 0.0726405 | 291.783ms | 5312 | 640 | 1912.14 | 2379.53 | 0.0197031 | 1.14951 | 1(Win) | true |
| Jsonifier | 1973.09 | 0.148737 | 303.896ms | 5312 | 160 | 2333.33 | 2567.5 | 0 | 1.24221 | 2(Loss) | true |
| Jsonifier (two-stage) | 1884.99 | 0.126708 | 310.961ms | 5312 | 160 | 1855.35 | 2687.5 | 0.13973 | 1.3034 | 3(Loss) | true |
| simdjson (ondemand) | 1688.64 | 0.167718 | 344.324ms | 5312 | 80 | 2025.32 | 3000 | 0.166389 | 1.45182 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8636.22 | 0.310748 | 68.6132ms | 5865 | 640 | 2592.31 | 647.656 | 0.168593 | 0.27471 | 1(Win) | true |
| Glaze | 5060.83 | 0.368736 | 114.264ms | 5865 | 4890 | 81214.4 | 1105.21 | 0.11122 | 0.477302 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12234.1 | 0.605963 | 49.6329ms | 5865 | 320 | 2456.01 | 457.188 | 0.0683995 | 0.192204 | 1(Win) | true |
| Glaze | 6406.07 | 0.402654 | 91.9603ms | 5865 | 160 | 1977.59 | 873.125 | 0.215208 | 0.373475 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24736.7 | 0.373098 | 1818.46ms | 466906 | 640 | 2.8867e+06 | 18000.6 | 0.255852 | 0.0999158 | 1(Win) | true |
| simdjson (ondemand) | 23685 | 0.248671 | 1877.43ms | 466906 | 1280 | 2.79752e+06 | 18799.9 | 0.279621 | 0.10435 | 2(Loss) | true |
| Glaze | 1921.59 | 0.173443 | 5976.43ms | 466906 | 320 | 5.16892e+07 | 231723 | 0.0133493 | 1.28828 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25881 | 0.25782 | 1743.23ms | 466906 | 1280 | 2.51848e+06 | 17204.8 | 0.0195297 | 0.0954972 | 1(Win) | true |
| simdjson (ondemand) | 25228.1 | 0.0496917 | 1856.87ms | 466906 | 40 | 3076.92 | 17650 | 0.0566251 | 0.0980735 | 2(Loss) | true |
| Glaze | 1929.16 | 0.509233 | 5953.66ms | 466906 | 30 | 4.14453e+07 | 230813 | 0.439506 | 1.28319 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3327.84 | 0.158833 | 5127.99ms | 699405 | 320 | 3.24311e+07 | 200432 | 0.575654 | 0.743861 | 1(Win) | true |
| Jsonifier | 2706.82 | 0.181533 | 6272.48ms | 699405 | 320 | 6.40325e+07 | 246416 | 0.692625 | 0.914292 | 2(Loss) | true |
| simdjson (ondemand) | 1802.83 | 0.381687 | 5192.4ms | 767297 | 40 | 9.60045e+07 | 405890 | 0.0756113 | 1.37271 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4869.04 | 0.199961 | 7266.36ms | 699405 | 320 | 2.40111e+07 | 136989 | 0.189012 | 0.508374 | 1(Win) | true |
| Glaze | 3396.61 | 0.111194 | 5046.14ms | 699405 | 1280 | 6.10299e+07 | 196374 | 0.268851 | 0.728797 | 2(Loss) | true |
| simdjson (ondemand) | 1815.45 | 0.142829 | 5160.55ms | 767297 | 640 | 2.12116e+08 | 403069 | 0.723282 | 1.36287 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4773.83 | 0.0822066 | 6533.95ms | 631514 | 1280 | 1.37675e+07 | 126158 | 0.0415971 | 0.518499 | 1(Win) | true |
| Glaze | 2562.98 | 0.23276 | 6099.82ms | 631514 | 80 | 2.39323e+07 | 234984 | 0.0175575 | 0.965888 | 2(Loss) | true |
