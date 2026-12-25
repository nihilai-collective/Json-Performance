# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.2.0 compiler).  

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
| **simdjson (reflection)** | `icelake` |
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
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5187.63 | 0.1165 | 19.8738ms | 905 | 640 | 24.043 | 166.372 | 0.301498 | 0.398158 | 1(Win) | true |
| Glaze | 3563.67 | 0.139513 | 27.8485ms | 905 | 160 | 18.2665 | 242.188 | 0.241994 | 0.614206 | 2(Loss) | true |
| simdjson (reflection) | 1601.02 | 0.0278623 | 57.2794ms | 905 | 640 | 14.4383 | 539.078 | 0.028413 | 1.46567 | 3(Loss) | true |
| simdjson (ondemand) | 551.263 | 0.0561755 | 162.014ms | 905 | 30 | 23.2057 | 1565.63 | 0.168479 | 4.40803 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2456.88 | 0.0309586 | 38.0295ms | 905 | 1280 | 15.1392 | 351.289 | 0.0968704 | 0.928291 | 1(Win) | true |
| simdjson (reflection) | 244.341 | 0.0667133 | 365.086ms | 905 | 80 | 444.241 | 3532.25 | 0.0573618 | 10.0542 | 2(Loss) | true |
| Glaze | 229.941 | 0.256083 | 386.423ms | 905 | 1280 | 118259 | 3753.47 | 0.548424 | 10.6876 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6431.3 | 0.102447 | 21.6888ms | 905 | 1280 | 24.1941 | 134.199 | 0.208558 | 0.305803 | 1(Win) | true |
| simdjson (reflection) | 2360.59 | 0.108694 | 46.4882ms | 905 | 160 | 25.2688 | 365.619 | 0.0941072 | 0.967914 | 2(Loss) | true |
| Glaze | 1819.49 | 0.0384536 | 56.3879ms | 905 | 1280 | 42.5876 | 474.351 | 0.105353 | 1.28029 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1519.72 | 0.0424462 | 118.702ms | 1811 | 160 | 37.2313 | 1136.46 | 0.0132006 | 1.58952 | 1(Win) | true |
| Glaze | 1165.49 | 0.0820279 | 150.592ms | 1811 | 30 | 44.3264 | 1481.87 | 0.0450086 | 2.08406 | 2(Loss) | true |
| simdjson (ondemand) | 343.096 | 0.233116 | 509.831ms | 1811 | 1280 | 176263 | 5033.89 | 0.455687 | 7.17602 | 3(Loss) | true |
| simdjson (reflection) | 331.697 | 0.192833 | 569.84ms | 1811 | 80 | 8065.05 | 5206.88 | 0.45628 | 7.42488 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 433.057 | 0.243012 | 447.051ms | 1997 | 40 | 4568.59 | 4397.77 | 0.206307 | 5.6801 | 1(Win) | true |
| simdjson (reflection) | 319.339 | 0.0454569 | 610.645ms | 1997 | 40 | 293.977 | 5963.85 | 0.0405055 | 7.71666 | 2(Loss) | true |
| Glaze | 294.703 | 0.0949767 | 607.258ms | 1798 | 40 | 1221.53 | 5818.43 | 0.135734 | 8.36174 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1100.26 | 0.0250749 | 180.039ms | 1997 | 160 | 30.1415 | 1730.94 | 0.0148063 | 2.21433 | 1(Win) | true |
| simdjson (reflection) | 701.374 | 0.060719 | 284.267ms | 1997 | 30 | 81.5506 | 2715.37 | 0.17279 | 3.49523 | 2(Loss) | true |
| Glaze | 667.747 | 0.134426 | 271.579ms | 1798 | 30 | 357.472 | 2567.9 | 0.105255 | 3.67047 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2293.65 | 0.0565825 | 57.7158ms | 1313 | 320 | 30.5344 | 545.931 | 0.00343438 | 1.02542 | 1(Win) | true |
| simdjson (reflection) | 1137.81 | 0.033915 | 113.032ms | 1313 | 160 | 22.2892 | 1100.51 | 0.316762 | 2.12123 | 2(Loss) | true |
| Glaze | 1031.02 | 0.0374757 | 125.549ms | 1313 | 160 | 33.1447 | 1214.5 | 0.142236 | 2.34202 | 3(Loss) | true |
| simdjson (ondemand) | 346.144 | 0.0200657 | 365.325ms | 1313 | 80 | 42.1519 | 3617.5 | 0.175917 | 7.09701 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1583.65 | 0.177217 | 82.529ms | 1313 | 320 | 628.308 | 790.691 | 0.218082 | 1.50993 | 1(Win) | true |
| simdjson (reflection) | 344.721 | 0.113833 | 359.177ms | 1313 | 40 | 683.892 | 3632.43 | 0.183424 | 7.12867 | 2(Loss) | true |
| Glaze | 310.81 | 0.0646948 | 403.488ms | 1313 | 40 | 271.731 | 4028.75 | 0.209352 | 7.91034 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3392.48 | 0.0434141 | 45.1609ms | 1313 | 640 | 16.4338 | 369.103 | 0.0693769 | 0.676278 | 1(Win) | true |
| simdjson (reflection) | 2464.36 | 0.071821 | 59.0548ms | 1313 | 160 | 21.308 | 508.113 | 0.0664664 | 0.952756 | 2(Loss) | true |
| Glaze | 1731.74 | 0.0679598 | 80.2799ms | 1313 | 160 | 38.6358 | 723.075 | 0.0709281 | 1.3753 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1805 | 0.26311 | 225.507ms | 4215 | 30 | 1030 | 2227 | 0.0763942 | 1.35377 | 1(Win) | true |
| simdjson (reflection) | 1100.95 | 0.0614312 | 370.063ms | 4215 | 80 | 402.467 | 3651.16 | 0.246762 | 2.23189 | 2(Loss) | true |
| Glaze | 1065.68 | 0.26082 | 372.908ms | 4215 | 1280 | 123889 | 3771.99 | 0.0572769 | 2.306 | 3(Loss) | true |
| simdjson (ondemand) | 760.365 | 0.183173 | 533.191ms | 4215 | 80 | 7501.74 | 5286.59 | 0.0101662 | 3.23917 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3098.38 | 0.0508207 | 133.028ms | 4215 | 160 | 69.555 | 1297.37 | 0.27528 | 0.781901 | 1(Win) | true |
| Glaze | 1457.17 | 0.0724866 | 277.747ms | 4215 | 40 | 159.938 | 2758.6 | 0.261685 | 1.68119 | 2(Loss) | true |
| simdjson (reflection) | 1300.91 | 0.128809 | 314.179ms | 4215 | 30 | 475.237 | 3089.93 | 0.0549871 | 1.88547 | 3(Loss) | true |
| simdjson (ondemand) | 845.94 | 0.0995964 | 475.801ms | 4215 | 40 | 895.908 | 4751.8 | 0.155973 | 2.90934 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3328.7 | 0.26213 | 123.356ms | 4215 | 40 | 400.81 | 1207.6 | 0.129566 | 0.727076 | 1(Win) | true |
| simdjson (reflection) | 1309.62 | 0.621155 | 308.198ms | 4215 | 320 | 116319 | 3069.38 | 0.373205 | 1.87271 | 2(Loss) | true |
| Glaze | 993.57 | 0.407382 | 412.805ms | 4215 | 40 | 10865.8 | 4045.75 | 0.382516 | 2.47509 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7718.21 | 0.40731 | 72.2213ms | 4215 | 2560 | 11520 | 520.812 | 0.0594421 | 0.303989 | 1(Win) | true |
| simdjson (reflection) | 4488.19 | 0.137312 | 99.3889ms | 4215 | 40 | 60.4968 | 895.625 | 0.0698324 | 0.535718 | 2(Loss) | true |
| Glaze | 3836.26 | 0.0392491 | 114.887ms | 4215 | 320 | 54.124 | 1047.83 | 0.140272 | 0.628697 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2385.29 | 0.161667 | 53.5545ms | 1213 | 40 | 24.5891 | 484.975 | 0.194546 | 0.98211 | 1(Win) | true |
| simdjson (reflection) | 1231.25 | 0.0448826 | 96.4092ms | 1213 | 160 | 28.4514 | 939.538 | 0.133221 | 1.95165 | 2(Loss) | true |
| Glaze | 1031.4 | 0.121774 | 115.923ms | 1213 | 80 | 149.233 | 1121.59 | 0.340982 | 2.3221 | 3(Loss) | true |
| simdjson (ondemand) | 312.925 | 0.0293583 | 369.11ms | 1213 | 40 | 47.1154 | 3696.75 | 0.0618041 | 7.84979 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1720.13 | 0.103094 | 71.4336ms | 1213 | 80 | 38.4555 | 672.513 | 0.0353029 | 1.37952 | 1(Win) | true |
| simdjson (reflection) | 315.251 | 0.255866 | 384.484ms | 1213 | 2560 | 225669 | 3669.48 | 0.0578341 | 7.7936 | 2(Loss) | true |
| Glaze | 286.572 | 0.131424 | 408.823ms | 1213 | 30 | 844.355 | 4036.7 | 0.0816832 | 8.57947 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3770.17 | 0.130941 | 38.7285ms | 1213 | 160 | 25.8267 | 306.831 | 0.0386871 | 0.596908 | 1(Win) | true |
| simdjson (reflection) | 2328.75 | 0.153541 | 58.9607ms | 1213 | 40 | 23.2692 | 496.75 | 0.00335525 | 1.00305 | 2(Loss) | true |
| Glaze | 1717.97 | 0.0362491 | 76.075ms | 1213 | 640 | 38.13 | 673.358 | 0.197862 | 1.38227 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1737.36 | 0.0626354 | 5246.23ms | 94653 | 4890 | 5.1789e+06 | 51957.1 | 0.122569 | 1.42431 | 1(Win) | true |
| Jsonifier (two-stage) | 1654.74 | 0.121411 | 5528.85ms | 94653 | 640 | 2.80743e+06 | 54551.4 | 0.420734 | 1.49547 | 2(Loss) | true |
| simdjson (ondemand) | 1361.9 | 0.339477 | 6720.62ms | 94653 | 80 | 4.05035e+06 | 66281.2 | 0.0349336 | 1.8172 | 3(Loss) | true |
| Glaze | 1250.56 | 0.0542547 | 7272.54ms | 94653 | 4890 | 7.49965e+06 | 72181.9 | 0.0678465 | 1.97905 | 4(Loss) | true |
| simdjson (reflection) | 1112.69 | 0.216021 | 8061.22ms | 94653 | 160 | 4.91397e+06 | 81125.9 | 0.241232 | 2.22434 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2559.57 | 0.139856 | 4787.39ms | 94653 | 4890 | 1.18962e+07 | 35267 | 0.27037 | 0.966549 | 1(Win) | true |
| Jsonifier (two-stage) | 2302.8 | 0.177445 | 5163.7ms | 94653 | 4890 | 2.36588e+07 | 39199.2 | 0.396189 | 1.07437 | 2(Loss) | true |
| simdjson (ondemand) | 1799.46 | 0.084879 | 6213.54ms | 94653 | 2560 | 4.64115e+06 | 50164.1 | 0.259125 | 1.37513 | 3(Loss) | true |
| simdjson (reflection) | 1681.94 | 0.199475 | 6567.56ms | 94653 | 640 | 7.3351e+06 | 53669.2 | 0.173953 | 1.47126 | 4(Loss) | true |
| Glaze | 1587.29 | 0.131391 | 6961.09ms | 94653 | 640 | 3.57328e+06 | 56869.4 | 0.150422 | 1.55905 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25420.1 | 0.0718946 | 363.878ms | 94653 | 40 | 260.715 | 3551.05 | 0.17476 | 0.0966345 | 1(Win) | true |
| simdjson (reflection) | 15665.8 | 0.145872 | 578.269ms | 94653 | 4890 | 345473 | 5762.12 | 0.127251 | 0.157269 | 2(Loss) | true |
| Glaze | 5717.92 | 0.104871 | 1584.04ms | 94653 | 4890 | 1.34032e+06 | 15786.9 | 0.299405 | 0.432169 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25089.3 | 0.180987 | 361.862ms | 94653 | 4890 | 207345 | 3597.87 | 0.0143824 | 0.0978932 | 1(Win) | true |
| simdjson (reflection) | 15587.8 | 0.0526903 | 594.233ms | 94653 | 30 | 279.306 | 5790.93 | 0.481214 | 0.158045 | 2(Loss) | true |
| Glaze | 6367.51 | 0.0529803 | 1431.25ms | 94653 | 30 | 1692.31 | 14176.4 | 0.136191 | 0.388051 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1972.93 | 0.191735 | 6006.14ms | 124597 | 640 | 8.53446e+06 | 60227.7 | 0.479212 | 1.25433 | 1(Win) | true |
| simdjson (reflection) | 1747.9 | 0.246098 | 6849.66ms | 124597 | 160 | 4.47836e+06 | 67981.7 | 0.00755661 | 1.41591 | 2(Loss) | true |
| simdjson (ondemand) | 1687.48 | 0.358528 | 6897.22ms | 124597 | 30 | 1.91207e+06 | 70415.6 | 0.304307 | 1.46665 | 3(Loss) | true |
| Jsonifier (two-stage) | 1587.35 | 0.0866571 | 7447.57ms | 124597 | 2560 | 1.07725e+07 | 74857.3 | 0.231704 | 1.55913 | 4(Loss) | true |
| Glaze | 1571.29 | 0.219945 | 7711.13ms | 124597 | 80 | 2.21318e+06 | 75622.3 | 0.00629814 | 1.5751 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2805.66 | 0.196172 | 5485.99ms | 124597 | 320 | 2.20886e+06 | 42351.8 | 0.369921 | 0.881874 | 1(Win) | true |
| simdjson (ondemand) | 2290.19 | 0.11214 | 6418.96ms | 124597 | 2560 | 8.66631e+06 | 51884.3 | 0.320182 | 1.08049 | 2(Loss) | true |
| simdjson (reflection) | 2241.38 | 0.0452839 | 6530.82ms | 124597 | 4890 | 2.81825e+06 | 53014.1 | 0.164516 | 1.10405 | 3(Loss) | true |
| Jsonifier (two-stage) | 2072.14 | 0.115588 | 6920.16ms | 124597 | 640 | 2.81177e+06 | 57344.1 | 0.233097 | 1.19423 | 4(Loss) | true |
| Glaze | 1990.36 | 0.104231 | 7269.78ms | 124597 | 1280 | 4.9563e+06 | 59700.1 | 0.313611 | 1.24333 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23383 | 0.14364 | 558.453ms | 136037 | 4890 | 310580 | 5548.27 | 0.468117 | 0.105365 | 1(Win) | true |
| Glaze | 5940.63 | 0.275683 | 2172.78ms | 136076 | 160 | 580279 | 21844.8 | 0.0493866 | 0.41625 | 2(Loss) | true |
| simdjson (reflection) | 636.414 | 0.383948 | 5383.21ms | 136037 | 40 | 2.45041e+07 | 203853 | 0.214083 | 3.88942 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23657.6 | 0.238336 | 552.969ms | 136037 | 2560 | 437314 | 5483.86 | 0.25069 | 0.104132 | 1(Win) | true |
| Glaze | 6364.42 | 0.99168 | 2123.07ms | 136076 | 40 | 1.63549e+06 | 20390.2 | 0.289088 | 0.388501 | 2(Loss) | true |
| simdjson (reflection) | 628.823 | 0.764802 | 5363.34ms | 136037 | 40 | 9.95899e+07 | 206314 | 0.398981 | 3.93655 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 963.713 | 0.148717 | 6999.74ms | 2251027 | 30 | 3.29237e+08 | 2.22758e+06 | 0.742562 | 2.56904 | 1(Win) | true |
| Jsonifier (two-stage) | 916.834 | 0.123551 | 7286.07ms | 2251027 | 30 | 2.51069e+08 | 2.34148e+06 | 0.872155 | 2.70041 | 2(Loss) | true |
| Glaze | 757.404 | 0.15666 | 8835.01ms | 2251027 | 40 | 7.88648e+08 | 2.83435e+06 | 0.133968 | 3.26884 | 3(Loss) | true |
| simdjson (ondemand) | 749.048 | 0.0938017 | 8839.01ms | 2251027 | 160 | 1.15634e+09 | 2.86597e+06 | 0.0762184 | 3.3053 | 4(Loss) | true |
| simdjson (reflection) | 712.764 | 0.174334 | 9450.93ms | 2251027 | 40 | 1.10279e+09 | 3.01186e+06 | 0.285837 | 3.47357 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1210.43 | 0.177883 | 6956.02ms | 2251027 | 30 | 2.98591e+08 | 1.77355e+06 | 0.00872376 | 2.04541 | 1(Win) | true |
| Jsonifier (two-stage) | 1090.85 | 0.0842849 | 7338.22ms | 2251027 | 160 | 4.40198e+08 | 1.96795e+06 | 0.120065 | 2.26961 | 2(Loss) | true |
| simdjson (ondemand) | 896 | 0.255922 | 8753.02ms | 2251027 | 30 | 1.12793e+09 | 2.39592e+06 | 0.315945 | 2.76319 | 3(Loss) | true |
| Glaze | 886.141 | 0.0848899 | 8892.83ms | 2251027 | 160 | 6.76687e+08 | 2.42258e+06 | 0.120542 | 2.79394 | 4(Loss) | true |
| simdjson (reflection) | 831.262 | 0.230723 | 9332.94ms | 2251027 | 80 | 2.84025e+09 | 2.58252e+06 | 0.117889 | 2.9784 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1547.06 | 0.0720986 | 8229.6ms | 2090326 | 320 | 2.76195e+08 | 1.28856e+06 | 0.45704 | 1.60033 | 1(Win) | true |
| Glaze | 1320.49 | 0.101883 | 9526.09ms | 2090234 | 30 | 7.09653e+07 | 1.50959e+06 | 0.559991 | 1.87492 | 2(Loss) | true |
| simdjson (reflection) | 1179.14 | 0.064052 | 5193.73ms | 2090326 | 160 | 1.87622e+08 | 1.69063e+06 | 0.311353 | 2.09968 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1552.53 | 0.0692532 | 8103.95ms | 2090326 | 30 | 2.3722e+07 | 1.28403e+06 | 0.920433 | 1.59469 | 1(Win) | true |
| Glaze | 1363.25 | 0.219305 | 9291.65ms | 2090234 | 30 | 3.08503e+08 | 1.46225e+06 | 0.337247 | 1.8161 | 2(Loss) | true |
| simdjson (reflection) | 1180.02 | 0.111181 | 5243.22ms | 2090326 | 80 | 2.8223e+08 | 1.68937e+06 | 0.0692838 | 2.0981 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1954.97 | 0.142573 | 8175.84ms | 5373214 | 80 | 1.11726e+09 | 2.62117e+06 | 0.197141 | 1.26642 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1946.67 | 0.264878 | 8204.74ms | 5373214 | 40 | 1.94463e+09 | 2.63234e+06 | 0.839673 | 1.27183 | 1(Tie) | true |
| simdjson (ondemand) | 1694.49 | 0.310498 | 9433.25ms | 5373214 | 160 | 1.41067e+10 | 3.02409e+06 | 0.0978933 | 1.46111 | 3(Loss) | true |
| simdjson (reflection) | 1570.12 | 0.150048 | 10262.8ms | 5373214 | 30 | 7.19424e+08 | 3.26363e+06 | 0.536114 | 1.57684 | 4(Loss) | true |
| Glaze | 1473.09 | 0.0796202 | 5237.35ms | 5373214 | 80 | 6.13684e+08 | 3.4786e+06 | 0.502814 | 1.68071 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2299.58 | 0.0673509 | 8132.64ms | 5373214 | 160 | 3.60396e+08 | 2.22837e+06 | 0.349245 | 1.07664 | 1(Win) | true |
| Jsonifier (two-stage) | 2274.97 | 0.117707 | 8114.44ms | 5373214 | 80 | 5.62354e+08 | 2.25247e+06 | 1.18818 | 1.08829 | 2(Loss) | true |
| simdjson (ondemand) | 1951.94 | 0.0956978 | 9367.72ms | 5373214 | 160 | 1.00985e+09 | 2.62523e+06 | 1.04996 | 1.26838 | 3(Loss) | true |
| simdjson (reflection) | 1773.28 | 0.169339 | 10225.4ms | 5373214 | 40 | 9.57833e+08 | 2.88973e+06 | 0.0339625 | 1.39619 | 4(Loss) | true |
| Glaze | 1673.53 | 0.0901006 | 5200.05ms | 5373214 | 40 | 3.04449e+08 | 3.06196e+06 | 1.09025 | 1.4794 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4218.41 | 0.0898312 | 9478.52ms | 6661989 | 160 | 2.92876e+08 | 1.5061e+06 | 0.00751676 | 0.586901 | 1(Win) | true |
| Glaze | 3058.24 | 0.125287 | 6522.48ms | 6661897 | 40 | 2.70971e+08 | 2.07743e+06 | 0.211267 | 0.809556 | 2(Loss) | true |
| simdjson (reflection) | 429.352 | 0.1218 | 10433.5ms | 6661989 | 40 | 1.29938e+10 | 1.47976e+07 | 0.857537 | 5.76633 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4352.96 | 0.140917 | 9166.59ms | 6661989 | 160 | 6.76841e+08 | 1.45955e+06 | 0.100367 | 0.568759 | 1(Win) | true |
| Glaze | 3251.49 | 0.0625573 | 6061.1ms | 6661897 | 160 | 2.3906e+08 | 1.95396e+06 | 0.0221949 | 0.761436 | 2(Loss) | true |
| simdjson (reflection) | 431.411 | 0.3072 | 10399.3ms | 6661989 | 30 | 6.14033e+10 | 1.4727e+07 | 1.13217 | 5.73888 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2354.86 | 0.175496 | 5236.77ms | 500299 | 80 | 1.01147e+07 | 202612 | 0.0762455 | 1.05117 | 1(Win) | true |
| Jsonifier (two-stage) | 2020.17 | 0.109052 | 6070.84ms | 500299 | 320 | 2.12278e+07 | 236180 | 0.383662 | 1.22536 | 2(Loss) | true |
| simdjson (reflection) | 1600.42 | 0.176716 | 7542.75ms | 500299 | 80 | 2.2204e+07 | 298123 | 0.686972 | 1.54676 | 3(Loss) | true |
| Glaze | 1566.74 | 0.260762 | 7823.54ms | 500299 | 80 | 5.04476e+07 | 304531 | 0.0867906 | 1.58007 | 4(Loss) | true |
| simdjson (ondemand) | 1460.91 | 0.486606 | 8392.97ms | 500299 | 30 | 7.57684e+07 | 326592 | 0.114762 | 1.69453 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2988.06 | 0.134812 | 5030.43ms | 500299 | 320 | 1.48282e+07 | 159676 | 0.105391 | 0.828379 | 1(Win) | true |
| Jsonifier (two-stage) | 2461.76 | 0.289172 | 5816.51ms | 500299 | 80 | 2.51288e+07 | 193814 | 0.192006 | 1.00553 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1867.69 | 0.428606 | 7259.87ms | 500299 | 30 | 3.59656e+07 | 255461 | 0.390883 | 1.32541 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1861.66 | 0.239962 | 7610.17ms | 500299 | 30 | 1.13465e+07 | 256289 | 0.345714 | 1.32975 | 3(Tie) | true |
| simdjson (ondemand) | 1764.42 | 0.16606 | 7778.47ms | 500299 | 160 | 3.22629e+07 | 270413 | 0.0148637 | 1.40303 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9438.93 | 0.177549 | 5049.51ms | 500299 | 640 | 5.15501e+06 | 50548.4 | 0.0899072 | 0.262131 | 1(Win) | true |
| simdjson (reflection) | 9298.87 | 0.0603254 | 5138.48ms | 500299 | 4890 | 4.68499e+06 | 51309.7 | 0.107343 | 0.266093 | 2(Loss) | true |
| Glaze | 3595.4 | 0.131861 | 6778.8ms | 500299 | 320 | 9.79818e+06 | 132703 | 0.137957 | 0.688431 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9494.25 | 0.213186 | 5086.57ms | 500299 | 320 | 3.67286e+06 | 50253.8 | 0.314148 | 0.260616 | 1(Win) | true |
| simdjson (reflection) | 9271.82 | 0.18075 | 5127.3ms | 500299 | 320 | 2.76843e+06 | 51459.4 | 0.0286837 | 0.266852 | 2(Loss) | true |
| Glaze | 4058.99 | 0.293583 | 6192.68ms | 500299 | 160 | 1.90548e+07 | 117547 | 0.184927 | 0.609806 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3932.93 | 0.179761 | 7107.45ms | 1151920 | 160 | 4.03389e+07 | 279323 | 0.307812 | 0.629414 | 1(Win) | true |
| Jsonifier | 3829.18 | 0.370439 | 7331.48ms | 1151920 | 80 | 9.0356e+07 | 286891 | 0.42956 | 0.646456 | 2(Loss) | true |
| simdjson (reflection) | 3324.5 | 0.202324 | 8676.19ms | 1151920 | 40 | 1.78792e+07 | 330443 | 0.150928 | 0.744632 | 3(Loss) | true |
| simdjson (ondemand) | 3046.11 | 0.224915 | 9208.72ms | 1151920 | 30 | 1.97384e+07 | 360643 | 0.556424 | 0.812692 | 4(Loss) | true |
| Glaze | 2384.14 | 0.200175 | 5890.12ms | 1151920 | 80 | 6.80596e+07 | 460777 | 0.700937 | 1.03838 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4702.41 | 0.140573 | 6889.56ms | 1151920 | 160 | 1.72556e+07 | 233616 | 0.212323 | 0.526426 | 1(Win) | true |
| Jsonifier | 4607.09 | 0.182262 | 7034.01ms | 1151920 | 160 | 3.02208e+07 | 238449 | 0.379239 | 0.537326 | 2(Loss) | true |
| simdjson (reflection) | 3830.87 | 0.216891 | 8117.6ms | 1151920 | 40 | 1.54737e+07 | 286764 | 0.685313 | 0.646213 | 3(Loss) | true |
| simdjson (ondemand) | 3576.99 | 0.0812656 | 8764.17ms | 1151920 | 640 | 3.98659e+07 | 307117 | 0.26325 | 0.692086 | 4(Loss) | true |
| Glaze | 2671.04 | 0.315667 | 5785.34ms | 1151920 | 80 | 1.34844e+08 | 411284 | 0.590728 | 0.926836 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14341.2 | 0.417819 | 5075.36ms | 1439562 | 30 | 4.79937e+06 | 95729 | 0.0675757 | 0.172577 | 1(Win) | true |
| Glaze | 4805.78 | 0.296214 | 7117.08ms | 1439584 | 40 | 2.8643e+07 | 285676 | 0.190665 | 0.515105 | 2(Loss) | true |
| simdjson (reflection) | 545.405 | 0.250443 | 7957.72ms | 1439562 | 40 | 1.58964e+09 | 2.51716e+06 | 0.764968 | 4.53939 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15867.9 | 0.0758771 | 8667.95ms | 1439562 | 2560 | 1.10328e+07 | 86519 | 0.353878 | 0.155962 | 1(Win) | true |
| Glaze | 5770.01 | 0.166116 | 5992.61ms | 1439584 | 640 | 9.99829e+07 | 237936 | 0.0389974 | 0.429032 | 2(Loss) | true |
| simdjson (reflection) | 535.349 | 0.291648 | 8042.48ms | 1439562 | 30 | 1.67814e+09 | 2.56445e+06 | 0.392673 | 4.62469 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2385.02 | 0.211175 | 2247.62ms | 56369 | 320 | 724989 | 22539.7 | 0.185684 | 1.03677 | 1(Win) | true |
| Jsonifier (two-stage) | 2071.1 | 0.28877 | 2604.82ms | 56369 | 640 | 3.59553e+06 | 25956.1 | 0.0806216 | 1.19409 | 2(Loss) | true |
| simdjson (reflection) | 1598.4 | 0.379891 | 3417.27ms | 56369 | 160 | 2.61186e+06 | 33632.3 | 0.348964 | 1.54767 | 3(Loss) | true |
| Glaze | 1517.12 | 0.0741979 | 3643.18ms | 56369 | 4890 | 3.38014e+06 | 35434.1 | 0.892814 | 1.63065 | 4(Loss) | true |
| simdjson (ondemand) | 1443.14 | 0.0941958 | 3741.57ms | 56369 | 4890 | 6.02058e+06 | 37250.6 | 0.0615551 | 1.71432 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3225.51 | 0.657863 | 2003.97ms | 56369 | 30 | 360642 | 16666.4 | 0.448982 | 0.766268 | 1(Win) | true |
| Jsonifier (two-stage) | 2717.9 | 0.0784694 | 2334.37ms | 56369 | 4890 | 1.17794e+06 | 19779.1 | 0.404795 | 0.90962 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1842.95 | 0.095981 | 3307.75ms | 56369 | 4890 | 3.83293e+06 | 29169.3 | 0.342501 | 1.34205 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1842.81 | 0.117542 | 3236.87ms | 56369 | 1280 | 1.50494e+06 | 29171.6 | 0.316793 | 1.34222 | 3(Tie) | true |
| simdjson (ondemand) | 1771.64 | 0.0799225 | 3350.31ms | 56369 | 2560 | 1.5056e+06 | 30343.5 | 0.382682 | 1.39619 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15772.1 | 0.0524931 | 342.569ms | 56369 | 80 | 256.094 | 3408.41 | 0.201746 | 0.155714 | 1(Win) | true |
| simdjson (reflection) | 13723.5 | 0.0543321 | 443.712ms | 56369 | 30 | 135.89 | 3917.2 | 0.245321 | 0.179131 | 2(Loss) | true |
| Glaze | 5233.52 | 0.112118 | 1044.78ms | 56369 | 40 | 5305.19 | 10271.8 | 0.121221 | 0.471773 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16174.1 | 0.0327914 | 335.708ms | 56369 | 80 | 95.0277 | 3323.69 | 0.127657 | 0.151834 | 1(Win) | true |
| simdjson (reflection) | 13949.6 | 0.062644 | 395.809ms | 56369 | 30 | 174.838 | 3853.7 | 0.0345868 | 0.17621 | 2(Loss) | true |
| Glaze | 5737.53 | 0.116523 | 943.356ms | 56369 | 40 | 4767.79 | 9369.48 | 0.0226749 | 0.430181 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2915.09 | 0.462722 | 2782.45ms | 83958 | 320 | 5.16904e+06 | 27466.9 | 0.106537 | 0.848357 | 1(Win) | true |
| Jsonifier (two-stage) | 2643.18 | 0.107696 | 3009.25ms | 83958 | 2560 | 2.72467e+06 | 30292.5 | 0.141375 | 0.935788 | 2(Loss) | true |
| simdjson (reflection) | 2296.65 | 0.141735 | 3571.62ms | 83958 | 640 | 1.56269e+06 | 34863.2 | 0.319594 | 1.07716 | 3(Loss) | true |
| simdjson (ondemand) | 2023.66 | 0.353724 | 3963.87ms | 83958 | 640 | 1.2536e+07 | 39566.2 | 0.0795186 | 1.22258 | 4(Loss) | true |
| Glaze | 1780.19 | 0.265526 | 4455.65ms | 83958 | 160 | 2.28206e+06 | 44977.6 | 0.391325 | 1.3899 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3694.23 | 0.0283092 | 2523.94ms | 83958 | 30 | 1129.41 | 21674 | 0.130401 | 0.669277 | 1(Win) | true |
| Jsonifier (two-stage) | 3363.58 | 0.21262 | 2702.11ms | 83958 | 640 | 1.63948e+06 | 23804.5 | 0.356554 | 0.735181 | 2(Loss) | true |
| simdjson (reflection) | 2566.93 | 0.105579 | 3528.9ms | 83958 | 1280 | 1.38825e+06 | 31192.4 | 0.644997 | 0.963646 | 3(Loss) | true |
| simdjson (ondemand) | 2444.55 | 0.174981 | 3681.82ms | 83958 | 320 | 1.05113e+06 | 32753.9 | 0.387451 | 1.01193 | 4(Loss) | true |
| Glaze | 2085.26 | 0.163955 | 4211.97ms | 83958 | 640 | 2.53647e+06 | 38397.3 | 0.0975271 | 1.18644 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16541.6 | 0.0449703 | 562.284ms | 94370 | 80 | 478.911 | 5440.73 | 0.0763348 | 0.14892 | 1(Win) | true |
| Glaze | 4942.75 | 0.249735 | 1849.62ms | 94370 | 640 | 1.32333e+06 | 18208.1 | 0.158323 | 0.50014 | 2(Loss) | true |
| simdjson (reflection) | 515.899 | 0.0894876 | 8961.32ms | 94370 | 1280 | 3.11943e+07 | 174449 | 0.188946 | 4.79766 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16299.4 | 0.0745094 | 551.579ms | 94370 | 30 | 507.771 | 5521.57 | 0.200829 | 0.151126 | 1(Win) | true |
| Glaze | 5324.58 | 0.115804 | 1693.83ms | 94370 | 2560 | 980818 | 16902.4 | 0.235858 | 0.464124 | 2(Loss) | true |
| simdjson (reflection) | 514.196 | 0.136541 | 8939.62ms | 94370 | 640 | 3.65525e+07 | 175027 | 0.131493 | 4.81386 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1969.16 | 0.203367 | 2541.72ms | 53331 | 1280 | 3.53156e+06 | 25828.4 | 0.394507 | 1.25585 | 1(Win) | true |
| simdjson (reflection) | 1685.66 | 0.0744433 | 3032.33ms | 53331 | 4890 | 2.46706e+06 | 30172.4 | 0.10976 | 1.46725 | 2(Loss) | true |
| simdjson (ondemand) | 1598.22 | 0.195588 | 3284ms | 53331 | 320 | 1.23971e+06 | 31823.1 | 0.0747854 | 1.54757 | 3(Loss) | true |
| Jsonifier (two-stage) | 1495.62 | 0.505974 | 3420.72ms | 53331 | 160 | 4.73689e+06 | 34006.2 | 0.498168 | 1.65391 | 4(Loss) | true |
| Glaze | 1361.79 | 0.272645 | 3713.76ms | 53331 | 320 | 3.31805e+06 | 37348.2 | 0.441537 | 1.81667 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2771.34 | 0.251576 | 2325.84ms | 53331 | 40 | 85266.5 | 18352.2 | 0.143968 | 0.891956 | 1(Win) | true |
| simdjson (reflection) | 1904.12 | 0.253898 | 3206.84ms | 53331 | 1280 | 5.88707e+06 | 26710.7 | 0.120532 | 1.29863 | 2(Loss) | true |
| Jsonifier (two-stage) | 1890.48 | 0.227964 | 3211.25ms | 53331 | 640 | 2.40729e+06 | 26903.5 | 0.133957 | 1.30821 | 3(Loss) | true |
| simdjson (ondemand) | 1753.72 | 0.230478 | 3402.74ms | 53331 | 640 | 2.85942e+06 | 29001.4 | 0.248427 | 1.41034 | 4(Loss) | true |
| Glaze | 1702.87 | 0.130886 | 3536.32ms | 53331 | 2560 | 3.91222e+06 | 29867.5 | 0.029289 | 1.45253 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15156.6 | 0.0644251 | 377.641ms | 58581 | 80 | 451.139 | 3686 | 0.0427475 | 0.162002 | 1(Win) | true |
| simdjson (reflection) | 11981.4 | 0.0481895 | 477.038ms | 58581 | 80 | 403.918 | 4662.82 | 0.165409 | 0.205387 | 2(Loss) | true |
| Glaze | 6038.52 | 0.197516 | 924.898ms | 58581 | 30 | 10018 | 9251.8 | 0.0709268 | 0.408781 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15141.7 | 0.242367 | 371.716ms | 58581 | 4890 | 391040 | 3689.64 | 0.0304483 | 0.162251 | 1(Win) | true |
| simdjson (reflection) | 12078.4 | 0.0430998 | 471.997ms | 58581 | 80 | 317.93 | 4625.36 | 0.19523 | 0.20375 | 2(Loss) | true |
| Glaze | 7031.8 | 0.128309 | 795.169ms | 58581 | 80 | 8313.48 | 7944.94 | 0.26676 | 0.350851 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2188.4 | 0.446846 | 2849.37ms | 65103 | 80 | 1.28574e+06 | 28370.9 | 0.206168 | 1.13023 | 1(Win) | true |
| simdjson (reflection) | 2068.52 | 0.350266 | 3043.13ms | 65103 | 320 | 3.53695e+06 | 30015.3 | 0.0310475 | 1.19577 | 2(Loss) | true |
| simdjson (ondemand) | 1944.8 | 0.0897411 | 3198.58ms | 65103 | 4890 | 4.01371e+06 | 31924.7 | 0.251766 | 1.27191 | 3(Loss) | true |
| Jsonifier (two-stage) | 1769.86 | 0.164077 | 3526.28ms | 65103 | 640 | 2.12032e+06 | 35080.3 | 0.138955 | 1.3976 | 4(Loss) | true |
| Glaze | 1553.83 | 0.0903683 | 4008.24ms | 65103 | 4890 | 6.37586e+06 | 39957.6 | 0.30298 | 1.59227 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2860.58 | 0.106462 | 2593.98ms | 65103 | 4890 | 2.61092e+06 | 21704.4 | 0.635986 | 0.864392 | 1(Win) | true |
| simdjson (reflection) | 2279.88 | 0.212194 | 3208.9ms | 65103 | 640 | 2.1371e+06 | 27232.6 | 0.107739 | 1.08468 | 2(Loss) | true |
| simdjson (ondemand) | 2182.93 | 0.192059 | 3399.76ms | 65103 | 1280 | 3.81944e+06 | 28442 | 0.0390966 | 1.13306 | 3(Loss) | true |
| Jsonifier (two-stage) | 2156.34 | 0.231697 | 3297.73ms | 65103 | 640 | 2.84833e+06 | 28792.8 | 0.347309 | 1.14703 | 4(Loss) | true |
| Glaze | 1921.51 | 0.467024 | 3430.01ms | 65103 | 40 | 910870 | 32311.6 | 0.363727 | 1.2874 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14464.9 | 0.216741 | 522.027ms | 78778 | 2560 | 324417 | 5193.87 | 0.185212 | 0.170271 | 1(Win) | true |
| Glaze | 5027.35 | 0.435213 | 1502.81ms | 78778 | 160 | 676793 | 14944 | 0.190699 | 0.491543 | 2(Loss) | true |
| simdjson (reflection) | 656.869 | 0.100828 | 5869.52ms | 78778 | 2560 | 3.40454e+07 | 114374 | 0.00829244 | 3.76729 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14712.8 | 0.143419 | 514.84ms | 78778 | 4890 | 262264 | 5106.33 | 0.0056415 | 0.167236 | 1(Win) | true |
| Glaze | 5942.85 | 0.11287 | 1272.65ms | 78778 | 4890 | 995601 | 12641.8 | 0.338211 | 0.415709 | 2(Loss) | true |
| simdjson (reflection) | 661.714 | 0.0717714 | 5831.02ms | 78778 | 2560 | 1.69986e+07 | 113536 | 0.187362 | 3.7399 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2231.86 | 0.20433 | 512.752ms | 11812 | 2560 | 272281 | 5047.27 | 0.286656 | 1.1026 | 1(Win) | true |
| Jsonifier (two-stage) | 1850.69 | 0.0875424 | 611.135ms | 11812 | 40 | 1135.74 | 6086.82 | 0.435787 | 1.33114 | 2(Loss) | true |
| Glaze | 1619.83 | 0.0588224 | 699.594ms | 11812 | 40 | 669.353 | 6954.32 | 0.0953553 | 1.52204 | 3(Loss) | true |
| simdjson (reflection) | 1368.82 | 0.0489446 | 791.609ms | 11812 | 30 | 486.731 | 8229.6 | 0.0809428 | 1.80245 | 4(Loss) | true |
| simdjson (ondemand) | 1242.66 | 0.096836 | 920.392ms | 11812 | 30 | 2311.75 | 9065.1 | 0.00808898 | 1.9861 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2325.58 | 0.0569724 | 545.774ms | 11812 | 80 | 609.259 | 4843.86 | 0.0901436 | 1.05818 | 1(Win) | true |
| Jsonifier (two-stage) | 1993.28 | 0.191956 | 610.15ms | 11812 | 1280 | 150636 | 5651.4 | 0.152481 | 1.23482 | 2(Loss) | true |
| Glaze | 1725.31 | 0.38122 | 699.543ms | 11812 | 640 | 396502 | 6529.15 | 0.160644 | 1.42891 | 3(Loss) | true |
| simdjson (reflection) | 1475.12 | 0.0580598 | 807.127ms | 11812 | 80 | 1572.66 | 7636.54 | 0.208592 | 1.67205 | 4(Loss) | true |
| simdjson (ondemand) | 1332.47 | 0.131662 | 891.217ms | 11812 | 2560 | 317171 | 8454.1 | 0.110729 | 1.852 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13679.2 | 0.189447 | 86.4007ms | 11812 | 30 | 73.0172 | 823.5 | 0.00809487 | 0.174836 | 1(Win) | true |
| simdjson (reflection) | 11584.8 | 0.0626647 | 100.397ms | 11812 | 160 | 59.4072 | 972.381 | 0.186101 | 0.207739 | 2(Loss) | true |
| Glaze | 3573.99 | 0.0679928 | 319.428ms | 11812 | 160 | 734.83 | 3151.89 | 0.494075 | 0.686509 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15046.5 | 0.0378241 | 78.7086ms | 11812 | 640 | 51.321 | 748.667 | 0.112618 | 0.158426 | 1(Win) | true |
| simdjson (reflection) | 12607.2 | 0.0523513 | 93.9658ms | 11812 | 320 | 70.0185 | 893.519 | 0.182929 | 0.190348 | 2(Loss) | true |
| Glaze | 3929.83 | 0.104477 | 291.807ms | 11812 | 80 | 717.519 | 2866.49 | 0.0544795 | 0.624051 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3515.37 | 0.233178 | 692.081ms | 25388 | 2560 | 660283 | 6887.44 | 0.717482 | 0.701175 | 1(Win) | true |
| Jsonifier (two-stage) | 3196.6 | 0.0599711 | 772.946ms | 25388 | 40 | 825.321 | 7574.25 | 0.158904 | 0.771612 | 2(Loss) | true |
| simdjson (reflection) | 2830.01 | 0.259255 | 859.143ms | 25388 | 1280 | 629718 | 8555.41 | 0.306619 | 0.871996 | 3(Loss) | true |
| simdjson (ondemand) | 2458.38 | 0.128991 | 991.796ms | 25388 | 4890 | 789203 | 9848.71 | 0.113202 | 1.00423 | 4(Loss) | true |
| Glaze | 2349.46 | 0.167862 | 1024.81ms | 25388 | 2560 | 766065 | 10305.3 | 0.333889 | 1.05095 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3691.1 | 0.0474928 | 688.729ms | 25388 | 40 | 388.204 | 6559.52 | 0.0808601 | 0.667613 | 1(Win) | true |
| Jsonifier (two-stage) | 3330.95 | 0.0681318 | 771.432ms | 25388 | 30 | 735.771 | 7268.77 | 0.142416 | 0.740322 | 2(Loss) | true |
| simdjson (reflection) | 2936.82 | 0.045268 | 877.319ms | 25388 | 40 | 557.115 | 8244.25 | 0.304774 | 0.840098 | 3(Loss) | true |
| simdjson (ondemand) | 2641.49 | 0.0902916 | 972.611ms | 25388 | 30 | 2054.83 | 9166 | 0.128208 | 0.934497 | 4(Loss) | true |
| Glaze | 2530.52 | 0.0611655 | 1009.44ms | 25388 | 30 | 1027.48 | 9567.97 | 0.200024 | 0.975525 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20447.3 | 0.0533994 | 149.127ms | 31235 | 160 | 96.8286 | 1456.82 | 0.333091 | 0.11872 | 1(Win) | true |
| Glaze | 5200.31 | 0.22645 | 580.27ms | 31235 | 1280 | 215367 | 5728.12 | 0.191056 | 0.473409 | 2(Loss) | true |
| simdjson (reflection) | 562.603 | 0.367097 | 5344.91ms | 31235 | 40 | 1.51112e+06 | 52946.8 | 0.0447977 | 4.39852 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21896.3 | 0.0994205 | 139.091ms | 31235 | 80 | 146.347 | 1360.41 | 0.0450028 | 0.1108 | 1(Win) | true |
| Glaze | 5684.23 | 0.0367309 | 523.434ms | 31235 | 30 | 111.154 | 5240.47 | 0.045141 | 0.433234 | 2(Loss) | true |
| simdjson (reflection) | 553.29 | 0.245637 | 5362.33ms | 31235 | 2560 | 4.47719e+07 | 53838 | 0.302123 | 4.47249 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2698.16 | 0.220431 | 3790.4ms | 108313 | 160 | 1.13944e+06 | 38283.6 | 0.147463 | 0.916934 | 1(Win) | true |
| Jsonifier (two-stage) | 2585.63 | 0.0577171 | 4063.98ms | 108313 | 4890 | 2.59984e+06 | 39949.8 | 0.266155 | 0.956861 | 2(Loss) | true |
| simdjson (reflection) | 1637.89 | 0.0671633 | 6256.42ms | 108313 | 2560 | 4.59297e+06 | 63066 | 0.111818 | 1.51094 | 3(Loss) | true |
| Glaze | 1610.21 | 0.0604322 | 6346.69ms | 108313 | 4890 | 7.34922e+06 | 64150.2 | 0.955706 | 1.53694 | 4(Loss) | true |
| simdjson (ondemand) | 1467.57 | 0.117518 | 6968.7ms | 108313 | 4890 | 3.34565e+07 | 70385.3 | 0.19447 | 1.68638 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2954.87 | 0.562442 | 3586.74ms | 108313 | 40 | 1.54632e+06 | 34957.7 | 0.15904 | 0.837258 | 1(Win) | true |
| Jsonifier (two-stage) | 2818.79 | 0.074727 | 3835.49ms | 108313 | 2560 | 1.91969e+06 | 36645.3 | 0.338821 | 0.877673 | 2(Loss) | true |
| Glaze | 1722.29 | 0.187308 | 6114.4ms | 108313 | 160 | 2.01922e+06 | 59975.6 | 0.148911 | 1.43686 | 3(Loss) | true |
| simdjson (reflection) | 1655.38 | 0.293065 | 6514.9ms | 108313 | 160 | 5.35075e+06 | 62399.8 | 0.326605 | 1.49496 | 4(Loss) | true |
| simdjson (ondemand) | 1564.39 | 0.180031 | 6804.22ms | 108313 | 320 | 4.52185e+06 | 66029 | 0.147795 | 1.58198 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16754.6 | 0.0239887 | 626.803ms | 108313 | 80 | 174.982 | 6165.18 | 0.133233 | 0.147117 | 1(Win) | true |
| simdjson (reflection) | 15847.8 | 0.0326936 | 654.521ms | 108313 | 40 | 181.638 | 6517.95 | 0.134575 | 0.155537 | 2(Loss) | true |
| Glaze | 2406.6 | 0.119477 | 4301.2ms | 108313 | 1280 | 3.36615e+06 | 42921.7 | 0.118189 | 1.02811 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17083.5 | 0.277749 | 618.85ms | 108313 | 640 | 180508 | 6046.51 | 0.32604 | 0.144276 | 1(Win) | true |
| simdjson (reflection) | 16282.9 | 0.0457954 | 643.065ms | 108313 | 30 | 253.2 | 6343.8 | 0.0892463 | 0.151403 | 2(Loss) | true |
| Glaze | 2547.3 | 0.0812033 | 4073.88ms | 108313 | 2560 | 2.7758e+06 | 40550.9 | 0.138758 | 0.971243 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3637.64 | 0.0918272 | 4851.22ms | 183677 | 1280 | 2.50278e+06 | 48154.3 | 0.616807 | 0.680216 | 1(Win) | true |
| Jsonifier (two-stage) | 3624.39 | 0.0559239 | 4835.47ms | 183677 | 4890 | 3.57226e+06 | 48330.3 | 0.105569 | 0.682695 | 2(Loss) | true |
| simdjson (reflection) | 2605.86 | 0.331255 | 6616.54ms | 183677 | 40 | 1.98331e+06 | 67220.8 | 1.18931 | 0.949703 | 3(Loss) | true |
| simdjson (ondemand) | 2308.14 | 0.206957 | 7596.01ms | 183677 | 320 | 7.89399e+06 | 75891.4 | 0.151659 | 1.07226 | 4(Loss) | true |
| Glaze | 2161.98 | 0.0672743 | 8141.96ms | 183677 | 1280 | 3.8029e+06 | 81022 | 0.432009 | 1.14478 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 3998.64 | 0.328516 | 4647.86ms | 183677 | 80 | 1.65687e+06 | 43806.9 | 0.212604 | 0.618782 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3979.46 | 0.0878484 | 4607.42ms | 183677 | 2560 | 3.82798e+06 | 44018.1 | 0.085248 | 0.621736 | 1(Tie) | true |
| simdjson (reflection) | 2672.59 | 0.159032 | 6646.29ms | 183677 | 2560 | 2.78135e+07 | 65542.4 | 0.0100366 | 0.925973 | 3(Loss) | true |
| simdjson (ondemand) | 2376.85 | 0.0439513 | 7514.94ms | 183677 | 4890 | 5.1305e+06 | 73697.5 | 0.105664 | 1.04125 | 4(Loss) | true |
| Glaze | 2251.95 | 0.187451 | 7964.37ms | 183677 | 320 | 6.80323e+06 | 77784.9 | 0.0583641 | 1.09902 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19370.6 | 0.143 | 1057.74ms | 213963 | 30 | 6807.44 | 10534.1 | 0.0386198 | 0.127499 | 1(Win) | true |
| Glaze | 3700.94 | 0.23103 | 5513.92ms | 213963 | 320 | 5.19207e+06 | 55134.8 | 0.175556 | 0.668581 | 2(Loss) | true |
| simdjson (reflection) | 519.587 | 0.0994561 | 10036.1ms | 213963 | 320 | 4.88173e+07 | 392717 | 0.0920338 | 4.76441 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19642.5 | 0.321794 | 1081.31ms | 213963 | 640 | 715187 | 10388.2 | 0.262355 | 0.125724 | 1(Win) | true |
| Glaze | 3972.72 | 0.0718439 | 5149.57ms | 213963 | 2560 | 3.48595e+06 | 51363 | 0.151973 | 0.622892 | 2(Loss) | true |
| simdjson (reflection) | 515.416 | 0.279339 | 10061.4ms | 213963 | 40 | 4.89197e+07 | 395896 | 0.122868 | 4.80314 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 870.444 | 0.0706017 | 6341.78ms | 1834197 | 30 | 6.03896e+07 | 2.00958e+06 | 0.150895 | 2.84431 | 1(Win) | true |
| Jsonifier (two-stage) | 766.67 | 0.0791215 | 7075.9ms | 1834197 | 80 | 2.60708e+08 | 2.28159e+06 | 0.0268304 | 3.22932 | 2(Loss) | true |
| simdjson (reflection) | 668.781 | 0.152582 | 8057.89ms | 1834197 | 30 | 4.77805e+08 | 2.61554e+06 | 1.07146 | 3.70199 | 3(Loss) | true |
| Glaze | 652.736 | 0.12821 | 8352.22ms | 1834197 | 30 | 3.54147e+08 | 2.67984e+06 | 0.101059 | 3.79299 | 4(Loss) | true |
| simdjson (ondemand) | 627.214 | 0.0862358 | 8653.08ms | 1834197 | 80 | 4.62729e+08 | 2.78888e+06 | 0.186116 | 3.94734 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 961.953 | 0.086729 | 6385.39ms | 1834197 | 160 | 3.97954e+08 | 1.81841e+06 | 0.163585 | 2.57373 | 1(Win) | true |
| Jsonifier (two-stage) | 852.413 | 0.0909058 | 7023.42ms | 1834197 | 40 | 1.39199e+08 | 2.05209e+06 | 0.0310303 | 2.90447 | 2(Loss) | true |
| simdjson (reflection) | 751.485 | 0.0951101 | 7926.17ms | 1834197 | 30 | 1.47037e+08 | 2.32769e+06 | 0.554196 | 3.29458 | 3(Loss) | true |
| Glaze | 710.563 | 0.125756 | 8400.11ms | 1834197 | 160 | 1.53342e+09 | 2.46175e+06 | 0.552754 | 3.48432 | 4(Loss) | true |
| simdjson (ondemand) | 699.486 | 0.131234 | 8476.15ms | 1834197 | 30 | 3.23109e+08 | 2.50073e+06 | 1.3292 | 3.53947 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1884.64 | 0.0904772 | 6176.05ms | 1922245 | 40 | 3.09812e+07 | 972702 | 0.569422 | 1.31365 | 1(Win) | true |
| simdjson (reflection) | 1083.13 | 0.0642286 | 5260.55ms | 1922245 | 80 | 9.45373e+07 | 1.6925e+06 | 0.32116 | 2.2858 | 2(Loss) | true |
| Glaze | 897.691 | 0.132671 | 6023.8ms | 1833577 | 40 | 2.67153e+08 | 1.94792e+06 | 2.38625 | 2.75799 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1890.09 | 0.0906401 | 6138.51ms | 1922245 | 40 | 3.09137e+07 | 969897 | 0.187791 | 1.30987 | 1(Win) | true |
| simdjson (reflection) | 1081.51 | 0.0329167 | 5251.62ms | 1922245 | 160 | 4.9809e+07 | 1.69503e+06 | 1.2828 | 2.2892 | 2(Loss) | true |
| Glaze | 916.289 | 0.174404 | 5898.1ms | 1833577 | 80 | 8.86207e+08 | 1.90839e+06 | 0.199007 | 2.702 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2774.06 | 0.117458 | 7825.17ms | 7351818 | 160 | 1.41008e+09 | 2.52743e+06 | 0.450287 | 0.89249 | 1(Win) | true |
| Jsonifier (two-stage) | 2739.37 | 0.179854 | 7955.56ms | 7351818 | 30 | 6.35696e+08 | 2.55944e+06 | 0.0943115 | 0.903792 | 2(Loss) | true |
| simdjson (reflection) | 2382.68 | 0.907357 | 9059.2ms | 7351818 | 80 | 5.70301e+10 | 2.94259e+06 | 0.0313479 | 1.03909 | 3(Loss) | true |
| simdjson (ondemand) | 2299.11 | 0.211802 | 9574.98ms | 7351818 | 30 | 1.25156e+09 | 3.04955e+06 | 0.0137646 | 1.07687 | 4(Loss) | true |
| Glaze | 1992.35 | 0.0895565 | 5265.85ms | 7351818 | 80 | 7.94591e+08 | 3.51908e+06 | 0.125096 | 1.24267 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3004.18 | 0.092145 | 7921.39ms | 7351818 | 30 | 1.3874e+08 | 2.33383e+06 | 1.07274 | 0.824125 | 1(Win) | true |
| Jsonifier | 2944.31 | 0.236289 | 8053.34ms | 7351818 | 160 | 5.06558e+09 | 2.38128e+06 | 0.00253402 | 0.840879 | 2(Loss) | true |
| simdjson (reflection) | 2662.87 | 0.0667826 | 8820.96ms | 7351818 | 40 | 1.23673e+08 | 2.63296e+06 | 0.0748489 | 0.929755 | 3(Loss) | true |
| simdjson (ondemand) | 2506.68 | 0.132096 | 9339.51ms | 7351818 | 30 | 4.09536e+08 | 2.79702e+06 | 0.143729 | 0.987682 | 4(Loss) | true |
| Glaze | 2122.32 | 0.100937 | 5293.25ms | 7351818 | 30 | 3.33575e+08 | 3.30358e+06 | 0.317915 | 1.16657 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7196.64 | 0.0783458 | 8358.76ms | 10018896 | 40 | 4.32784e+07 | 1.32767e+06 | 0.0246426 | 0.344018 | 1(Win) | true |
| Glaze | 3171.97 | 0.303746 | 9267.68ms | 9930228 | 30 | 2.46719e+09 | 2.98559e+06 | 0.100854 | 0.780522 | 2(Loss) | true |
| simdjson (reflection) | 418.52 | 0.182016 | 6995.99ms | 10018896 | 30 | 5.18019e+10 | 2.28299e+07 | 0.90856 | 5.91566 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7341.82 | 0.0729199 | 8285.99ms | 10018896 | 40 | 3.60234e+07 | 1.30142e+06 | 0.13018 | 0.337212 | 1(Win) | true |
| Glaze | 3773.38 | 0.348464 | 7694.54ms | 9930228 | 30 | 2.29454e+09 | 2.50974e+06 | 0.166944 | 0.656128 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 377.67 | 2.62113 | 7369.99ms | 10018896 | 30 | 1.31921e+13 | 2.52993e+07 | 3.98368 | 6.55557 | -(Loss) | false |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1487.86 | 0.0641042 | 5302.96ms | 650573 | 640 | 4.57322e+07 | 416999 | 0.084376 | 1.66388 | 1(Win) | true |
| Jsonifier (two-stage) | 1268.78 | 0.0764987 | 6245.17ms | 650573 | 320 | 4.47796e+07 | 489003 | 0.158578 | 1.95121 | 2(Loss) | true |
| simdjson (ondemand) | 1119.66 | 0.177948 | 7072.52ms | 650573 | 40 | 3.88923e+07 | 554126 | 0.488838 | 2.2111 | 3(Loss) | true |
| simdjson (reflection) | 1042.46 | 0.103494 | 7556.45ms | 650573 | 80 | 3.03528e+07 | 595167 | 0.0237083 | 2.37486 | 4(Loss) | true |
| Glaze | 969.631 | 0.103623 | 8098.29ms | 650573 | 30 | 1.3189e+07 | 639867 | 0.164136 | 2.55326 | 5(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1580.92 | 0.0587824 | 5328.61ms | 650573 | 640 | 3.40603e+07 | 392452 | 0.179392 | 1.56594 | 1(Win) | true |
| Jsonifier (two-stage) | 1348.42 | 0.0410463 | 6227.73ms | 650573 | 640 | 2.28279e+07 | 460118 | 0.290214 | 1.83596 | 2(Loss) | true |
| Glaze | 1300.39 | 0.211451 | 6411.06ms | 650573 | 40 | 4.07119e+07 | 477113 | 0.181938 | 1.90381 | 3(Loss) | true |
| simdjson (ondemand) | 1231.56 | 0.0708766 | 6703.35ms | 650573 | 320 | 4.07978e+07 | 503780 | 1.01114 | 2.0102 | 4(Loss) | true |
| simdjson (reflection) | 1112.57 | 0.171256 | 7404.38ms | 650573 | 40 | 3.64829e+07 | 557659 | 0.60026 | 2.22517 | 5(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1689.47 | 0.0495099 | 9495.91ms | 657773 | 640 | 2.1628e+07 | 371301 | 0.0830159 | 1.46536 | 1(Win) | true |
| simdjson (reflection) | 1452.8 | 0.139264 | 5494.24ms | 657773 | 320 | 1.1571e+08 | 431788 | 0.168195 | 1.70409 | 2(Loss) | true |
| Glaze | 1335.97 | 0.0936561 | 5858.3ms | 642692 | 160 | 2.95398e+07 | 458783 | 0.300106 | 1.85307 | 3(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1692.94 | 0.341305 | 9579.61ms | 657773 | 30 | 4.79815e+07 | 370539 | 0.344973 | 1.46234 | 1(Win) | true |
| simdjson (reflection) | 1450.48 | 0.0886372 | 5484.91ms | 657773 | 80 | 1.17557e+07 | 432477 | 0.0325615 | 1.7068 | 2(Loss) | true |
| Glaze | 1381.02 | 0.147819 | 5681.29ms | 642692 | 40 | 1.72158e+07 | 443817 | 0.307838 | 1.79266 | 3(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2011.08 | 0.0555099 | 6462.53ms | 1066167 | 640 | 5.04096e+07 | 505587 | 0.410655 | 1.231 | 1(Win) | true |
| Jsonifier | 1989.67 | 0.199985 | 6528.9ms | 1066167 | 30 | 3.13334e+07 | 511028 | 0.0594842 | 1.24428 | 2(Loss) | true |
| simdjson (ondemand) | 1773.69 | 0.0836224 | 7354.76ms | 1066167 | 640 | 1.47069e+08 | 573255 | 0.19751 | 1.39578 | 3(Loss) | true |
| simdjson (reflection) | 1654.12 | 0.156281 | 7829.56ms | 1066167 | 80 | 7.38279e+07 | 614693 | 0.468507 | 1.4967 | 4(Loss) | true |
| Glaze | 1617.38 | 0.0614855 | 8074.2ms | 1066167 | 640 | 9.56205e+07 | 628656 | 0.0902774 | 1.53068 | 5(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2131.14 | 0.0437304 | 6415.49ms | 1066167 | 640 | 2.78595e+07 | 477105 | 0.0687891 | 1.16167 | 1(Win) | true |
| Jsonifier | 2071.17 | 0.136395 | 6537.87ms | 1066167 | 80 | 3.5868e+07 | 490920 | 0.195303 | 1.1953 | 2(Loss) | true |
| simdjson (ondemand) | 1928.47 | 0.179746 | 7033.38ms | 1066167 | 640 | 5.74808e+08 | 527245 | 0.0899723 | 1.28375 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1756.39 | 0.112833 | 7696.96ms | 1066167 | 30 | 1.27996e+07 | 578900 | 0.0345372 | 1.40953 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1750.53 | 0.184372 | 7715.12ms | 1066167 | 640 | 7.33975e+08 | 580838 | 0.293864 | 1.41427 | 4(Tie) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2929.07 | 0.275973 | 5090.55ms | 1241040 | 40 | 4.974e+07 | 404070 | 0.398152 | 0.845212 | 1(Win) | true |
| Glaze | 2296.23 | 0.109473 | 6497.48ms | 1225970 | 80 | 2.48562e+07 | 509172 | 0.242716 | 1.07814 | 2(Loss) | true |
| simdjson (reflection) | 336.515 | 0.13038 | 5330.99ms | 1241040 | 80 | 1.68218e+09 | 3.51707e+06 | 0.384077 | 7.35715 | 3(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2962.31 | 0.0514986 | 5081.86ms | 1241040 | 640 | 2.70946e+07 | 399536 | 0.00159211 | 0.835724 | 1(Win) | true |
| Glaze | 2349.21 | 0.0858147 | 6301.94ms | 1225970 | 320 | 5.83699e+07 | 497689 | 0.203952 | 1.05384 | 2(Loss) | true |
| simdjson (reflection) | 324.931 | 0.154078 | 5465.27ms | 1241040 | 80 | 2.51978e+09 | 3.64246e+06 | 0.361096 | 7.61929 | 3(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1555.85 | 0.170019 | 7923.55ms | 8588350 | 80 | 6.4087e+09 | 5.26431e+06 | 1.14342 | 1.59127 | 1(Win) | true |
| Jsonifier (two-stage) | 1267.34 | 0.236976 | 9746.36ms | 8588350 | 30 | 7.03657e+09 | 6.46273e+06 | 0.475683 | 1.95352 | 2(Loss) | true |
| simdjson (reflection) | 1216.84 | 0.148284 | 10104.9ms | 8588350 | 80 | 7.96956e+09 | 6.73095e+06 | 1.04903 | 2.03461 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | 1150.98 | 0.295719 | 5070.04ms | 8588350 | 30 | 1.3285e+10 | 7.11609e+06 | 3.18431 | 2.15094 | -(Tie) | false |
| Glaze STATISTICAL TIE | 1140.04 | 1.04988 | 5051.85ms | 8588350 | 40 | 2.27574e+11 | 7.18442e+06 | 0.0560136 | 2.17167 | 4(Tie) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2300.27 | 0.614654 | 7335.65ms | 8588350 | 40 | 1.91594e+10 | 3.56066e+06 | 0.428468 | 1.07631 | 1(Win) | true |
| Jsonifier (two-stage) | 1916.71 | 0.116177 | 8938.29ms | 8588350 | 80 | 1.9717e+09 | 4.27321e+06 | 0.118902 | 1.29169 | 2(Loss) | true |
| simdjson (ondemand) | 1698.4 | 0.157667 | 9928.48ms | 8588350 | 40 | 2.3125e+09 | 4.82249e+06 | 0.0349077 | 1.45772 | 3(Loss) | true |
| simdjson (reflection) | 1641.66 | 0.127955 | 10178ms | 8588350 | 30 | 1.22261e+09 | 4.98915e+06 | 0.0980594 | 1.5081 | 4(Loss) | true |
| Glaze | 1549.4 | 0.249623 | 10096.5ms | 8588350 | 40 | 6.96497e+09 | 5.28623e+06 | 0.170974 | 1.59792 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9395.57 | 0.0859305 | 5545.11ms | 8588566 | 320 | 1.79572e+08 | 871761 | 2.44712 | 0.263489 | 1(Win) | true |
| simdjson (reflection) | 7105.07 | 0.111618 | 7267.85ms | 8588566 | 320 | 5.29815e+08 | 1.1528e+06 | 0.0506759 | 0.348403 | 2(Loss) | true |
| Glaze | 3436 | 0.51565 | 7445.5ms | 8588562 | 80 | 1.20875e+10 | 2.38379e+06 | 0.726572 | 0.720501 | 3(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9506.64 | 0.190345 | 5481.23ms | 8588566 | 80 | 2.1516e+08 | 861576 | 0.0488038 | 0.260424 | 1(Win) | true |
| simdjson (reflection) | 7241.94 | 0.111744 | 7195.33ms | 8588566 | 40 | 6.3891e+07 | 1.13101e+06 | 0.380076 | 0.341861 | 2(Loss) | true |
| Glaze | 4823.65 | 0.178762 | 5284.28ms | 8588562 | 40 | 3.68553e+08 | 1.69803e+06 | 0.346429 | 0.513257 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1662.84 | 0.369332 | 9119.65ms | 10377903 | 40 | 1.9329e+10 | 5.95194e+06 | 0.165279 | 1.48889 | 1(Win) | true |
| simdjson (reflection) | 1491.12 | 0.200076 | 10051.9ms | 10377903 | 80 | 1.41083e+10 | 6.63737e+06 | 1.85927 | 1.66031 | 2(Loss) | true |
| Jsonifier (two-stage) | 1372.91 | 0.194315 | 5065.25ms | 10377903 | 40 | 7.84895e+09 | 7.2089e+06 | 1.19167 | 1.80325 | 3(Loss) | true |
| simdjson (ondemand) | 1354.19 | 0.309722 | 5130.44ms | 10377903 | 30 | 1.53718e+10 | 7.30851e+06 | 1.03298 | 1.82821 | 4(Loss) | true |
| Glaze | 1230.4 | 0.292246 | 5627.01ms | 10377903 | 40 | 2.21046e+10 | 8.04384e+06 | 0.879893 | 2.0122 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2511.39 | 0.263856 | 8318.51ms | 10377903 | 30 | 3.24375e+09 | 3.9409e+06 | 1.53621 | 0.985821 | 1(Win) | true |
| simdjson (ondemand) | 2074.25 | 0.603271 | 9801.51ms | 10377903 | 80 | 6.62847e+10 | 4.77144e+06 | 0.615613 | 1.19359 | 2(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2018.21 | 0.385725 | 10060.2ms | 10377903 | 30 | 1.0734e+10 | 4.90392e+06 | 0.45559 | 1.22674 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2010.91 | 0.315867 | 10074ms | 10377903 | 30 | 7.25043e+09 | 4.92173e+06 | 0.159099 | 1.23117 | 3(Tie) | true |
| Glaze | 1597.74 | 0.29217 | 5416.2ms | 10377903 | 30 | 9.82658e+09 | 6.19448e+06 | 1.04876 | 1.54959 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4239.43 | 0.247383 | 7946.6ms | 11078530 | 40 | 1.52037e+09 | 2.49215e+06 | 0.051411 | 0.583953 | 1(Win) | true |
| Glaze | 3540.2 | 0.235788 | 9263.17ms | 11078526 | 30 | 1.4855e+09 | 2.98438e+06 | 0.0716798 | 0.699259 | 2(Loss) | true |
| simdjson (reflection) | 226.028 | 0.310159 | 14237.7ms | 11078530 | 30 | 6.30566e+11 | 4.67434e+07 | 1.98142 | 10.9537 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8548.65 | 0.109834 | 7891.06ms | 11078530 | 160 | 2.94822e+08 | 1.2359e+06 | 0.26519 | 0.289579 | 1(Win) | true |
| Glaze | 4605.29 | 0.139067 | 7056.87ms | 11078526 | 160 | 1.62862e+09 | 2.29417e+06 | 1.16835 | 0.537594 | 2(Loss) | true |
| simdjson (reflection) | 327.297 | 0.286713 | 9758.95ms | 11078530 | 30 | 2.56977e+11 | 3.22804e+07 | 0.239537 | 7.56446 | 3(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10326.7 | 0.57322 | 4389.09ms | 466906 | 80 | 4.88725e+06 | 43118.8 | 0.166765 | 0.239554 | 1(Win) | true |
| Jsonifier (two-stage) | 10153.6 | 0.195988 | 4335.26ms | 466906 | 640 | 4.72782e+06 | 43854.2 | 0.282135 | 0.243647 | 2(Loss) | true |
| simdjson (reflection) | 8272.92 | 0.115131 | 5454.69ms | 466906 | 1280 | 4.91512e+06 | 53823.4 | 0.689944 | 0.299093 | 3(Loss) | true |
| simdjson (ondemand) | 7792.02 | 0.195449 | 5697.03ms | 466906 | 160 | 1.99593e+06 | 57145.1 | 0.2259 | 0.317529 | 4(Loss) | true |
| Glaze | 2941.57 | 0.247599 | 8254.46ms | 466906 | 30 | 4.21424e+06 | 151373 | 0.0136729 | 0.841528 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11132.9 | 0.26434 | 4173.79ms | 466906 | 640 | 7.15404e+06 | 39996.6 | 0.748902 | 0.222238 | 1(Win) | true |
| Jsonifier | 10657.7 | 0.139268 | 4254.21ms | 466906 | 640 | 2.16681e+06 | 41779.9 | 0.682559 | 0.232146 | 2(Loss) | true |
| simdjson (reflection) | 8439.47 | 0.12556 | 5518.04ms | 466906 | 4890 | 2.14606e+07 | 52761.2 | 0.74642 | 0.293216 | 3(Loss) | true |
| simdjson (ondemand) | 8009.05 | 0.0557414 | 5620.03ms | 466906 | 4890 | 4.69637e+06 | 55596.6 | 0.983069 | 0.308961 | 4(Loss) | true |
| Glaze | 2673.6 | 0.0561918 | 8589.31ms | 466906 | 2560 | 2.24208e+07 | 166546 | 0.00689211 | 0.925883 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12186 | 0.160068 | 5096.93ms | 631514 | 320 | 2.00264e+06 | 49422.3 | 0.216311 | 0.203021 | 1(Win) | true |
| Jsonifier | 12026.6 | 0.186523 | 4968.31ms | 631514 | 320 | 2.79187e+06 | 50077.2 | 0.273433 | 0.205706 | 2(Loss) | true |
| simdjson (reflection) | 9473.16 | 0.641055 | 6449.87ms | 631514 | 80 | 1.32879e+07 | 63575.3 | 0.348153 | 0.261222 | 3(Loss) | true |
| simdjson (ondemand) | 8897.74 | 0.43606 | 6566.05ms | 631514 | 30 | 2.61349e+06 | 67686.7 | 0.115074 | 0.27809 | 4(Loss) | true |
| Glaze | 3438.91 | 0.299924 | 9224.11ms | 631514 | 40 | 1.10359e+07 | 175131 | 0.0743569 | 0.719828 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 12511.1 | 0.246905 | 5060.01ms | 631514 | 320 | 4.52049e+06 | 48138.1 | 0.212145 | 0.197776 | 1(Win) | true |
| Jsonifier | 12184.4 | 0.0827798 | 4983.87ms | 631514 | 2560 | 4.28593e+06 | 49428.6 | 0.0523132 | 0.203078 | 2(Loss) | true |
| simdjson (reflection) | 9522.87 | 0.321889 | 6427.17ms | 631514 | 320 | 1.32615e+07 | 63243.4 | 0.205837 | 0.259852 | 3(Loss) | true |
| simdjson (ondemand) | 9098.47 | 0.325681 | 6542.69ms | 631514 | 160 | 7.43589e+06 | 66193.4 | 0.597987 | 0.27196 | 4(Loss) | true |
| Glaze | 3422.96 | 0.0604811 | 9042.92ms | 631514 | 1280 | 1.44948e+07 | 175947 | 0.2858 | 0.723196 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2150.75 | 0.0655926 | 5392.46ms | 466906 | 1280 | 2.36048e+07 | 207033 | 0.415767 | 1.15091 | 1(Win) | true |
| Jsonifier (two-stage) | 1786.99 | 0.0852654 | 6426.15ms | 466906 | 640 | 2.88895e+07 | 249177 | 0.183111 | 1.38525 | 2(Loss) | true |
| simdjson (reflection) | 1743.37 | 0.0640339 | 6604.58ms | 466906 | 1280 | 3.42379e+07 | 255411 | 0.977928 | 1.41993 | 3(Loss) | true |
| Glaze | 1629.75 | 0.186298 | 7005.12ms | 466906 | 320 | 8.29057e+07 | 273217 | 0.23532 | 1.51891 | 4(Loss) | true |
| simdjson (ondemand) | 1524.53 | 0.198561 | 7525.85ms | 466906 | 640 | 2.15255e+08 | 292074 | 0.0338439 | 1.62378 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2713.97 | 0.249358 | 9946.58ms | 466906 | 160 | 2.67803e+07 | 164068 | 0.10087 | 0.9121 | 1(Win) | true |
| Jsonifier (two-stage) | 2143.97 | 0.221471 | 6103.38ms | 466906 | 80 | 1.69256e+07 | 207687 | 0.0337821 | 1.1546 | 2(Loss) | true |
| simdjson (reflection) | 2030.72 | 0.195224 | 6350.74ms | 466906 | 160 | 2.93186e+07 | 219270 | 0.0511476 | 1.219 | 3(Loss) | true |
| Glaze | 1937.17 | 0.172422 | 6551.77ms | 466906 | 320 | 5.0264e+07 | 229859 | 0.371043 | 1.27792 | 4(Loss) | true |
| simdjson (ondemand) | 1775.42 | 0.0757348 | 7067.01ms | 466906 | 1280 | 4.61803e+07 | 250800 | 0.142533 | 1.39432 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17298.4 | 0.126013 | 2646.55ms | 475954 | 1280 | 1.39946e+06 | 26239.7 | 0.219636 | 0.142975 | 1(Win) | true |
| simdjson (reflection) | 13044.9 | 0.0941545 | 3509.28ms | 475954 | 2560 | 2.7477e+06 | 34795.5 | 0.148231 | 0.189615 | 2(Loss) | true |
| Glaze | 5980.96 | 0.0872661 | 7601.81ms | 475954 | 1280 | 5.61421e+06 | 75891.6 | 0.176834 | 0.41377 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17309.1 | 0.0891058 | 2688.4ms | 475954 | 4890 | 2.66993e+06 | 26223.4 | 0.166845 | 0.142877 | 1(Win) | true |
| simdjson (reflection) | 13060.3 | 0.211262 | 3546.5ms | 475954 | 640 | 3.45019e+06 | 34754.4 | 0.0387345 | 0.189394 | 2(Loss) | true |
| Glaze | 6970.18 | 0.052806 | 6552.09ms | 475954 | 4890 | 5.78252e+06 | 65121 | 0.0512042 | 0.355041 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2490.55 | 0.15175 | 6221.83ms | 631514 | 320 | 4.30906e+07 | 241817 | 0.936135 | 0.993916 | 1(Win) | true |
| simdjson (reflection) | 2246.63 | 0.0797132 | 6919.74ms | 631514 | 640 | 2.92242e+07 | 268072 | 0.133977 | 1.10187 | 2(Loss) | true |
| Jsonifier (two-stage) | 2204.58 | 0.169755 | 7118.46ms | 631514 | 80 | 1.72047e+07 | 273185 | 0.0387407 | 1.12285 | 3(Loss) | true |
| simdjson (ondemand) | 1931.78 | 0.224221 | 7758.54ms | 631514 | 30 | 1.46596e+07 | 311763 | 0.0581656 | 1.28144 | 4(Loss) | true |
| Glaze | 1779.43 | 0.117742 | 8448.43ms | 631514 | 320 | 5.0818e+07 | 338456 | 0.0296046 | 1.39118 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3046.56 | 0.43473 | 5804.18ms | 631514 | 40 | 2.95423e+07 | 197685 | 0.338693 | 0.812545 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2622.14 | 0.318511 | 6742.72ms | 631514 | 40 | 2.14074e+07 | 229682 | 0.0686202 | 0.944022 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2618.58 | 0.114286 | 6674.99ms | 631514 | 320 | 2.21092e+07 | 229995 | 0.286815 | 0.945338 | 2(Tie) | true |
| simdjson (ondemand) | 2372.64 | 0.230089 | 7370.29ms | 631514 | 40 | 1.36444e+07 | 253835 | 0.21653 | 1.04336 | 4(Loss) | true |
| Glaze | 2152.59 | 0.175387 | 7926.74ms | 631514 | 80 | 1.92631e+07 | 279783 | 0.0407044 | 1.15004 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8143.04 | 0.0693638 | 8425.77ms | 716365 | 4890 | 1.65604e+07 | 83897.3 | 0.620927 | 0.303929 | 1(Win) | true |
| Glaze | 4311.27 | 0.285034 | 8281.29ms | 716365 | 30 | 6.12032e+06 | 158464 | 0.0186759 | 0.57413 | 2(Loss) | true |
| simdjson (reflection) | 590.02 | 1.21931 | 7122.46ms | 716365 | 40 | 7.97301e+09 | 1.15789e+06 | 0.118366 | 4.19609 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8169.38 | 0.155853 | 8456.38ms | 716365 | 640 | 1.08718e+07 | 83626.8 | 0.0764366 | 0.30296 | 1(Win) | true |
| Glaze | 5049.48 | 0.223515 | 7124.61ms | 716365 | 80 | 7.31605e+06 | 135297 | 0.33068 | 0.490218 | 2(Loss) | true |
| simdjson (reflection) | 594.666 | 0.183149 | 7273.17ms | 716365 | 320 | 1.41671e+09 | 1.14884e+06 | 0.27791 | 4.1633 | 3(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1160.42 | 0.122139 | 5626.6ms | 532959 | 80 | 2.28957e+07 | 438004 | 0.128071 | 2.13335 | 1(Win) | true |
| simdjson (reflection) | 1022.29 | 0.0705834 | 6378.55ms | 532959 | 160 | 1.97044e+07 | 497186 | 0.147309 | 2.42167 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 949.851 | 0.170085 | 6817.83ms | 532959 | 80 | 6.62676e+07 | 535104 | 0.0763077 | 2.60635 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 946.441 | 0.225213 | 6632.98ms | 532959 | 40 | 5.85121e+07 | 537032 | 0.0234382 | 2.61576 | 3(Tie) | true |
| Glaze | 870.731 | 0.196528 | 7708.92ms | 532959 | 30 | 3.94813e+07 | 583727 | 0.0783685 | 2.84323 | 5(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1702.09 | 0.121504 | 5368.98ms | 532959 | 80 | 1.05316e+07 | 298615 | 0.0218179 | 1.4544 | 1(Win) | true |
| simdjson (reflection) | 1490.78 | 0.0520993 | 5668.11ms | 532959 | 640 | 2.01933e+07 | 340943 | 0.413003 | 1.66062 | 2(Loss) | true |
| simdjson (ondemand) | 1409.27 | 0.129006 | 6094.37ms | 532959 | 80 | 1.73185e+07 | 360661 | 0.0252829 | 1.75667 | 3(Loss) | true |
| Jsonifier (two-stage) | 1357.87 | 0.135788 | 6500.64ms | 532959 | 160 | 4.13348e+07 | 374315 | 0.223292 | 1.82315 | 4(Loss) | true |
| Glaze | 1084.89 | 0.192859 | 7533.6ms | 532959 | 40 | 3.26552e+07 | 468496 | 0.172795 | 2.28197 | 5(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14068 | 0.172016 | 3912.25ms | 565748 | 640 | 2.78547e+06 | 38352.2 | 0.180064 | 0.175846 | 1(Win) | true |
| simdjson (reflection) | 11191 | 0.304137 | 4789.34ms | 565748 | 320 | 6.88018e+06 | 48212.1 | 0.480122 | 0.221087 | 2(Loss) | true |
| Glaze | 4466.04 | 0.0670123 | 6212.29ms | 565748 | 1280 | 8.38918e+06 | 120809 | 0.243424 | 0.554152 | 3(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13546.3 | 0.211442 | 3929.62ms | 565748 | 1280 | 9.07804e+06 | 39829.1 | 0.109322 | 0.182611 | 1(Win) | true |
| simdjson (reflection) | 11481.9 | 0.0765457 | 4750.02ms | 565748 | 4890 | 6.32659e+06 | 46990.5 | 0.0485682 | 0.215475 | 2(Loss) | true |
| Glaze | 5559.54 | 0.057258 | 9786.62ms | 565748 | 2560 | 7.90462e+06 | 97047.5 | 0.150857 | 0.445126 | 3(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1413.45 | 0.0783496 | 6064.9ms | 704785 | 640 | 8.88398e+07 | 475529 | 0.0761193 | 1.75149 | 1(Win) | true |
| simdjson (reflection) | 1300.9 | 0.0845177 | 6550.64ms | 704785 | 640 | 1.2204e+08 | 516670 | 1.2426 | 1.90303 | 2(Loss) | true |
| simdjson (ondemand) | 1244.62 | 0.0520056 | 6953.18ms | 704785 | 640 | 5.04801e+07 | 540033 | 0.117275 | 1.98909 | 3(Loss) | true |
| Jsonifier (two-stage) | 1177.56 | 0.0628118 | 7251.77ms | 704785 | 640 | 8.22635e+07 | 570785 | 0.394415 | 2.10238 | 4(Loss) | true |
| Glaze | 1025.91 | 0.0870931 | 8271.34ms | 704785 | 640 | 2.08373e+08 | 655160 | 0.0827868 | 2.41318 | 5(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2019.31 | 0.0591718 | 5777.7ms | 704785 | 640 | 2.48265e+07 | 332853 | 0.494522 | 1.22595 | 1(Win) | true |
| simdjson (reflection) | 1909.86 | 0.0521664 | 5782.09ms | 704785 | 640 | 2.15712e+07 | 351930 | 0.0237124 | 1.29624 | 2(Loss) | true |
| simdjson (ondemand) | 1797.4 | 0.264499 | 6261.78ms | 704785 | 30 | 2.93492e+07 | 373950 | 0.150009 | 1.37733 | 3(Loss) | true |
| Jsonifier (two-stage) | 1551.98 | 0.273999 | 7032.97ms | 704785 | 30 | 4.22436e+07 | 433083 | 0.107631 | 1.59514 | 4(Loss) | true |
| Glaze | 1319.23 | 0.0948317 | 8106.73ms | 704785 | 320 | 7.47013e+07 | 509490 | 1.37056 | 1.87659 | 5(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6256.44 | 0.323756 | 6359.13ms | 824646 | 160 | 2.64994e+07 | 125701 | 0.121346 | 0.395487 | 1(Win) | true |
| Glaze | 4317.76 | 0.0611463 | 9306.82ms | 824646 | 1280 | 1.5877e+07 | 182142 | 0.0296968 | 0.573292 | 2(Loss) | true |
| simdjson (reflection) | 506.668 | 0.093879 | 9932.17ms | 824646 | 30 | 6.3701e+07 | 1.55219e+06 | 0.347006 | 4.88643 | 3(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6284.48 | 0.201434 | 6588.32ms | 824646 | 80 | 5.08338e+06 | 125141 | 0.386514 | 0.393874 | 1(Win) | true |
| Glaze | 5239.9 | 0.11916 | 7743.53ms | 824646 | 1280 | 4.09413e+07 | 150088 | 0.188238 | 0.4724 | 2(Loss) | true |
| simdjson (reflection) | 503.784 | 0.144638 | 9940.94ms | 824646 | 160 | 8.15702e+08 | 1.56107e+06 | 0.000919247 | 4.9144 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2883.73 | 0.171221 | 90.3221ms | 2632 | 80 | 177.691 | 870.425 | 0.13481 | 0.832979 | 1(Win) | true |
| Jsonifier (two-stage) | 2613.02 | 0.330301 | 98.5097ms | 2632 | 4890 | 49228.3 | 960.602 | 0.111962 | 0.921468 | 2(Loss) | true |
| simdjson (ondemand) | 2160.64 | 0.0714455 | 120.202ms | 2632 | 320 | 220.449 | 1161.73 | 0.132976 | 1.12068 | 3(Loss) | true |
| simdjson (reflection) | 2134.19 | 0.107052 | 122.983ms | 2632 | 80 | 126.82 | 1176.12 | 0.0127521 | 1.13449 | 4(Loss) | true |
| Glaze | 1680.41 | 0.0613477 | 154.76ms | 2632 | 40 | 33.5891 | 1493.72 | 0.0563151 | 1.44739 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3211.08 | 0.247424 | 86.5502ms | 2632 | 2560 | 9576.19 | 781.691 | 0.280105 | 0.744976 | 1(Win) | true |
| Jsonifier (two-stage) | 2997.05 | 0.159042 | 92.1823ms | 2632 | 160 | 283.874 | 837.513 | 0.058242 | 0.800114 | 2(Loss) | true |
| simdjson (ondemand) | 2415.28 | 0.0947921 | 114.879ms | 2632 | 320 | 310.55 | 1039.25 | 0.152687 | 0.999408 | 3(Loss) | true |
| simdjson (reflection) | 2171.19 | 0.0580615 | 126.693ms | 2632 | 320 | 144.179 | 1156.08 | 0.0938858 | 1.11464 | 4(Loss) | true |
| Glaze | 2015.91 | 0.0955511 | 137.668ms | 2632 | 30 | 42.4644 | 1245.13 | 0.0508906 | 1.20152 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15245.5 | 0.0865086 | 19.3693ms | 2632 | 1280 | 25.9668 | 164.644 | 0.0635438 | 0.137198 | 1(Win) | true |
| simdjson (reflection) | 11567.4 | 0.100084 | 24.3783ms | 2632 | 640 | 30.1862 | 216.995 | 0.137343 | 0.188528 | 2(Loss) | true |
| Glaze | 4224.37 | 0.0589133 | 62.3232ms | 2632 | 320 | 39.2124 | 594.188 | 0.0840778 | 0.560517 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16073.5 | 0.138168 | 18.0532ms | 2632 | 640 | 29.7951 | 156.162 | 0.345 | 0.128534 | 1(Win) | true |
| simdjson (reflection) | 11103.6 | 0.206013 | 25.0773ms | 2632 | 320 | 69.404 | 226.059 | 0.41226 | 0.197817 | 2(Loss) | true |
| Glaze | 4693.18 | 0.194781 | 55.8275ms | 2632 | 30 | 32.5575 | 534.833 | 0.0373808 | 0.502153 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3255.39 | 0.114618 | 110.707ms | 3370 | 40 | 51.2179 | 987.25 | 0.0760264 | 0.739466 | 1(Win) | true |
| Jsonifier (two-stage) | 2790.95 | 0.233452 | 117.509ms | 3370 | 4890 | 35339.4 | 1151.54 | 0.195689 | 0.866887 | 2(Loss) | true |
| simdjson (reflection) | 2640.72 | 0.122154 | 126.519ms | 3370 | 40 | 88.4077 | 1217.05 | 0.118999 | 0.917841 | 3(Loss) | true |
| simdjson (ondemand) | 2583.1 | 0.332754 | 131.65ms | 3370 | 2560 | 43879.9 | 1244.2 | 0.385798 | 0.938411 | 4(Loss) | true |
| Glaze | 2293.05 | 0.13034 | 146.568ms | 3370 | 80 | 266.982 | 1401.58 | 0.0712974 | 1.05945 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3664.14 | 0.0601397 | 101.615ms | 3370 | 160 | 44.5204 | 877.119 | 0.0363274 | 0.655417 | 1(Win) | true |
| Jsonifier (two-stage) | 3161.82 | 0.186826 | 111.454ms | 3370 | 30 | 108.189 | 1016.47 | 0.00983703 | 0.762483 | 2(Loss) | true |
| simdjson (ondemand) | 2946.18 | 0.102192 | 120.792ms | 3370 | 160 | 198.836 | 1090.86 | 0.0676528 | 0.819889 | 3(Loss) | true |
| simdjson (reflection) | 2699.24 | 0.0945746 | 129.913ms | 3370 | 80 | 101.442 | 1190.66 | 0.030436 | 0.896843 | 4(Loss) | true |
| Glaze | 2469 | 0.0642494 | 137.467ms | 3370 | 160 | 111.912 | 1301.69 | 0.103338 | 0.983055 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11515.1 | 0.310207 | 35.81ms | 3643 | 160 | 140.156 | 301.712 | 0.482395 | 0.196981 | 1(Win) | true |
| Glaze | 4671.82 | 0.0588518 | 77.8722ms | 3682 | 160 | 31.3066 | 751.619 | 0.332888 | 0.511699 | 2(Loss) | true |
| simdjson (reflection) | 592.125 | 0.118124 | 600.846ms | 3643 | 30 | 1441.08 | 5867.4 | 0.181466 | 4.16178 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18116.2 | 0.206375 | 21.6745ms | 3643 | 80 | 12.531 | 191.775 | 0 | 0.118776 | 1(Win) | true |
| Glaze | 4898.59 | 0.0783112 | 74.2711ms | 3682 | 80 | 25.2095 | 716.825 | 0.00348772 | 0.487802 | 2(Loss) | true |
| simdjson (reflection) | 595.142 | 0.23996 | 588.33ms | 3643 | 640 | 125584 | 5837.66 | 0.0753961 | 4.14216 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1042.61 | 0.0356213 | 459.403ms | 4953 | 80 | 208.354 | 4530.5 | 0.0502404 | 2.36132 | 1(Win) | true |
| Jsonifier (two-stage) | 976.762 | 0.0533425 | 494.462ms | 4953 | 40 | 266.174 | 4835.93 | 0.095891 | 2.52135 | 2(Loss) | true |
| simdjson (ondemand) | 770.382 | 0.0744426 | 624.97ms | 4953 | 30 | 625.013 | 6131.43 | 0.0222845 | 3.19978 | 3(Loss) | true |
| Glaze | 756.815 | 0.179425 | 625.749ms | 4953 | 2560 | 321044 | 6241.35 | 0.0983325 | 3.25689 | 4(Loss) | true |
| simdjson (reflection) | 739.925 | 0.249162 | 641.353ms | 4953 | 1280 | 323843 | 6383.82 | 0.0253635 | 3.33239 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1231.71 | 0.0405413 | 459.306ms | 4953 | 80 | 193.378 | 3834.96 | 0.0980143 | 1.99668 | 1(Win) | true |
| Jsonifier (two-stage) | 1140.25 | 0.0376012 | 499.438ms | 4953 | 80 | 194.1 | 4142.54 | 0.0708604 | 2.15733 | 2(Loss) | true |
| Glaze | 869.349 | 0.0841725 | 621.089ms | 4953 | 30 | 627.495 | 5433.43 | 0.0374086 | 2.83461 | 3(Loss) | true |
| simdjson (ondemand) | 856.927 | 0.197448 | 634.044ms | 4953 | 2560 | 303245 | 5512.19 | 0.349579 | 2.87524 | 4(Loss) | true |
| simdjson (reflection) | 804.314 | 0.055135 | 672.274ms | 4953 | 30 | 314.53 | 5872.77 | 0.0681574 | 3.0649 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1683.49 | 0.126967 | 267.325ms | 4630 | 320 | 3548.71 | 2622.83 | 0.444928 | 1.45648 | 1(Win) | true |
| Glaze | 1449.41 | 0.0579211 | 314.57ms | 4630 | 80 | 249.081 | 3046.41 | 0.413932 | 1.69376 | 2(Loss) | true |
| simdjson (reflection) | 1381.2 | 0.0237921 | 325.517ms | 4630 | 160 | 92.5629 | 3196.88 | 0.242616 | 1.77855 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1707.16 | 0.189585 | 264.271ms | 4630 | 160 | 3847.14 | 2586.46 | 0.131281 | 1.436 | 1(Win) | true |
| Glaze | 1559.96 | 0.0491958 | 284.819ms | 4630 | 160 | 310.251 | 2830.53 | 0.0377437 | 1.57279 | 2(Loss) | true |
| simdjson (reflection) | 1392.48 | 0.0331559 | 357.686ms | 4630 | 80 | 88.4297 | 3170.97 | 0.126303 | 1.76291 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2136.93 | 0.0403577 | 539.033ms | 11902 | 80 | 367.623 | 5311.65 | 0.118748 | 1.15281 | 1(Win) | true |
| Jsonifier | 2105.62 | 0.0323035 | 548.855ms | 11902 | 80 | 242.588 | 5390.64 | 0.0905843 | 1.1702 | 2(Loss) | true |
| simdjson (ondemand) | 1747.82 | 0.125449 | 651.226ms | 11902 | 4890 | 324557 | 6494.15 | 0.0548669 | 1.41086 | 3(Loss) | true |
| simdjson (reflection) | 1683.48 | 0.0724034 | 687.001ms | 11902 | 30 | 714.93 | 6742.37 | 0.108388 | 1.46506 | 4(Loss) | true |
| Glaze | 1512.39 | 0.274704 | 757.756ms | 11902 | 640 | 272033 | 7505.09 | 0.0550763 | 1.63144 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2492.52 | 0.265255 | 531.251ms | 11902 | 640 | 93382.9 | 4553.87 | 0.0163693 | 0.987587 | 1(Win) | true |
| Jsonifier | 2428.76 | 0.135951 | 549.382ms | 11902 | 4890 | 197398 | 4673.43 | 0.0688489 | 1.0138 | 2(Loss) | true |
| simdjson (ondemand) | 1962.84 | 0.153646 | 663.988ms | 11902 | 4890 | 386031 | 5782.77 | 0.011063 | 1.25572 | 3(Loss) | true |
| simdjson (reflection) | 1837.09 | 0.141547 | 696.081ms | 11902 | 2560 | 195804 | 6178.6 | 0.0813513 | 1.34209 | 4(Loss) | true |
| Glaze | 1670.5 | 0.32686 | 760.067ms | 11902 | 320 | 157842 | 6794.75 | 0.212808 | 1.47612 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4874.46 | 0.0510162 | 295.111ms | 14795 | 30 | 65.4207 | 2894.6 | 0.127661 | 0.503409 | 1(Win) | true |
| Glaze | 3305.58 | 0.230961 | 430.306ms | 14795 | 2560 | 248802 | 4268.42 | 0.0205501 | 0.744494 | 2(Loss) | true |
| simdjson (reflection) | 497.442 | 0.0580589 | 2852.07ms | 14795 | 4890 | 1.32615e+06 | 28364.4 | 0.0461607 | 4.97259 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5011.05 | 0.0483594 | 287.544ms | 14795 | 40 | 74.1641 | 2815.7 | 0.257555 | 0.489498 | 1(Win) | true |
| Glaze | 3831.93 | 0.0538332 | 375.366ms | 14795 | 80 | 314.329 | 3682.11 | 0.145425 | 0.641682 | 2(Loss) | true |
| simdjson (reflection) | 497.005 | 0.135687 | 2905.35ms | 14795 | 1280 | 1.89932e+06 | 28389.3 | 0.0600802 | 4.97705 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2301.85 | 0.050448 | 135.893ms | 3223 | 160 | 72.6061 | 1335.31 | 0.0037443 | 1.05442 | 1(Win) | true |
| Jsonifier (two-stage) | 1809.62 | 0.163814 | 170.485ms | 3223 | 30 | 232.257 | 1698.53 | 0.198604 | 1.34741 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1440.66 | 0.205337 | 217.636ms | 3223 | 30 | 575.775 | 2133.53 | 0.189403 | 1.69809 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1437.46 | 0.1194 | 224.13ms | 3223 | 80 | 521.473 | 2138.29 | 0.0754677 | 1.7007 | 3(Tie) | true |
| simdjson (ondemand) | 1409.27 | 0.205811 | 226.952ms | 3223 | 2560 | 51583.8 | 2181.06 | 0.112741 | 1.73574 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2705.48 | 0.155713 | 137.08ms | 3223 | 30 | 93.8862 | 1136.1 | 0.235273 | 0.893515 | 1(Win) | true |
| Jsonifier (two-stage) | 2157.68 | 0.120263 | 161.87ms | 3223 | 30 | 88.0506 | 1424.53 | 0.00468011 | 1.12743 | 2(Loss) | true |
| Glaze | 1662.23 | 0.141515 | 206.105ms | 3223 | 30 | 205.43 | 1849.13 | 0.0559133 | 1.46788 | 3(Loss) | true |
| simdjson (ondemand) | 1599.75 | 0.166737 | 212.462ms | 3223 | 4890 | 50187 | 1921.36 | 0.0715231 | 1.5265 | 4(Loss) | true |
| simdjson (reflection) | 1562.51 | 0.22776 | 216.582ms | 3223 | 40 | 802.951 | 1967.15 | 0.0702723 | 1.56492 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9382.1 | 0.208293 | 35.4954ms | 3223 | 80 | 37.253 | 327.613 | 0.0343276 | 0.243178 | 1(Win) | true |
| simdjson (reflection) | 8263.59 | 0.097811 | 39.897ms | 3223 | 320 | 42.3554 | 371.956 | 0.109101 | 0.277799 | 2(Loss) | true |
| Glaze | 2749.45 | 0.0963609 | 115.687ms | 3223 | 160 | 185.674 | 1117.93 | 0.375421 | 0.879922 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10667.4 | 0.0543266 | 31.2646ms | 3223 | 1280 | 31.3645 | 288.139 | 0.255519 | 0.211458 | 1(Win) | true |
| simdjson (reflection) | 9880.48 | 0.148849 | 34.0899ms | 3223 | 160 | 34.3068 | 311.087 | 0.140438 | 0.229708 | 2(Loss) | true |
| Glaze | 3076.94 | 0.243528 | 102.428ms | 3223 | 4890 | 28939.5 | 998.945 | 0.216992 | 0.783682 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3099.81 | 0.0705222 | 182.962ms | 5839 | 80 | 128.395 | 1796.4 | 0.168109 | 0.786969 | 1(Win) | true |
| Jsonifier (two-stage) | 2858.54 | 0.219234 | 199.107ms | 5839 | 4890 | 89189.4 | 1948.02 | 0.232606 | 0.853942 | 2(Loss) | true |
| simdjson (reflection) | 2425.24 | 0.295728 | 232.152ms | 5839 | 2560 | 118030 | 2296.06 | 0.0902834 | 1.00931 | 3(Loss) | true |
| simdjson (ondemand) | 2375.29 | 0.064101 | 236.746ms | 5839 | 80 | 180.661 | 2344.35 | 0.283395 | 1.03097 | 4(Loss) | true |
| Glaze | 1842.75 | 0.104902 | 315.695ms | 5839 | 80 | 803.901 | 3021.85 | 0.277086 | 1.33181 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3557.41 | 0.0764114 | 175.568ms | 5839 | 80 | 114.45 | 1565.33 | 0.208057 | 0.684584 | 1(Win) | true |
| Jsonifier (two-stage) | 3288.27 | 0.18724 | 188.425ms | 5839 | 4890 | 49164.4 | 1693.45 | 0.187866 | 0.741366 | 2(Loss) | true |
| simdjson (ondemand) | 2735.66 | 0.0773504 | 225.867ms | 5839 | 160 | 396.641 | 2035.53 | 0.277107 | 0.893675 | 3(Loss) | true |
| simdjson (reflection) | 2680.16 | 0.204809 | 227.895ms | 5839 | 4890 | 88544.7 | 2077.68 | 0.00757443 | 0.912271 | 4(Loss) | true |
| Glaze | 2097.21 | 0.115628 | 284.42ms | 5839 | 40 | 377.036 | 2655.2 | 0.098017 | 1.16895 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10466.9 | 0.457495 | 66.8558ms | 6938 | 2560 | 21411.2 | 632.141 | 0.201536 | 0.22686 | 1(Win) | true |
| Glaze | 3676.49 | 0.189012 | 184.208ms | 6960 | 160 | 1863.16 | 1805.41 | 0.138281 | 0.66373 | 2(Loss) | true |
| simdjson (reflection) | 544.269 | 0.0925202 | 1219.56ms | 6938 | 40 | 5060.28 | 12156.9 | 0.0924549 | 4.53875 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12461.8 | 0.0457392 | 56.1354ms | 6938 | 640 | 37.7457 | 530.952 | 0.0409221 | 0.189205 | 1(Win) | true |
| Glaze | 4258.16 | 0.196931 | 158.107ms | 6960 | 4890 | 46080.1 | 1558.79 | 0.00754557 | 0.571825 | 2(Loss) | true |
| simdjson (reflection) | 542.578 | 0.0784583 | 1218.73ms | 6938 | 30 | 2746.27 | 12194.7 | 0.0650978 | 4.55379 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2349.11 | 0.069509 | 205.128ms | 4857 | 80 | 150.281 | 1971.81 | 0.157601 | 1.04007 | 1(Win) | true |
| Jsonifier (two-stage) | 1981.22 | 0.16247 | 236.717ms | 4857 | 4890 | 70554.4 | 2337.95 | 0.432413 | 1.2339 | 2(Loss) | true |
| Glaze | 1739.95 | 0.171558 | 269.775ms | 4857 | 4890 | 101998 | 2662.14 | 0.148446 | 1.40842 | 3(Loss) | true |
| simdjson (reflection) | 1696.43 | 0.414433 | 280.449ms | 4857 | 30 | 3841.43 | 2730.43 | 0.270528 | 1.44421 | 4(Loss) | true |
| simdjson (ondemand) | 1456.59 | 0.16457 | 322.22ms | 4857 | 4890 | 133928 | 3180.03 | 0.175954 | 1.68603 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2980.55 | 0.085052 | 176.692ms | 4857 | 80 | 139.766 | 1554.08 | 0.287166 | 0.815174 | 1(Win) | true |
| Jsonifier (two-stage) | 2476.8 | 0.132643 | 207.481ms | 4857 | 4890 | 30090.7 | 1870.15 | 0.305948 | 0.984985 | 2(Loss) | true |
| Glaze | 2289.03 | 0.0602774 | 229.785ms | 4857 | 160 | 238.046 | 2023.56 | 0.0655215 | 1.06762 | 3(Loss) | true |
| simdjson (ondemand) | 1668.98 | 0.0556488 | 304.865ms | 4857 | 40 | 95.4128 | 2775.35 | 0.116965 | 1.46875 | 4(Loss) | true |
| simdjson (reflection) | 1334.16 | 0.13132 | 261.747ms | 4857 | 30 | 623.592 | 3471.83 | 0.0288115 | 1.8416 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10083.9 | 0.0948183 | 48.6342ms | 4857 | 320 | 60.7038 | 459.347 | 0.169686 | 0.231218 | 1(Win) | true |
| simdjson (reflection) | 7555.35 | 0.0638351 | 62.9832ms | 4857 | 640 | 98.0225 | 613.075 | 0.834704 | 0.313705 | 2(Loss) | true |
| Glaze | 3802.13 | 0.0671812 | 125.419ms | 4857 | 640 | 428.704 | 1218.26 | 0.0410589 | 0.637424 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14902.9 | 0.120205 | 33.4767ms | 4857 | 80 | 11.1669 | 310.812 | 0.0201126 | 0.151606 | 1(Win) | true |
| simdjson (reflection) | 10860.1 | 0.0611837 | 45.556ms | 4857 | 640 | 43.5835 | 426.516 | 0.0329815 | 0.214077 | 2(Loss) | true |
| Glaze | 4532.44 | 0.283814 | 104.689ms | 4857 | 4890 | 41138.5 | 1021.96 | 0.0101084 | 0.532469 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2610.69 | 0.0687252 | 249.992ms | 6701 | 80 | 226.408 | 2447.85 | 0.40686 | 0.938457 | 1(Win) | true |
| Jsonifier (two-stage) | 2339.19 | 0.290336 | 287.527ms | 6701 | 1280 | 80530.8 | 2731.96 | 0.0633015 | 1.04707 | 2(Loss) | true |
| simdjson (reflection) | 2261.45 | 0.251539 | 285.677ms | 6701 | 2560 | 129346 | 2825.87 | 0.0608451 | 1.08375 | 3(Loss) | true |
| Glaze | 1946.25 | 0.237793 | 328.515ms | 6701 | 30 | 1828.95 | 3283.53 | 0.0609471 | 1.26177 | 4(Loss) | true |
| simdjson (ondemand) | 1923.37 | 0.193332 | 335.067ms | 6701 | 4890 | 201776 | 3322.59 | 0.0202922 | 1.27727 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3147.85 | 0.170125 | 226.062ms | 6701 | 4890 | 58330.9 | 2030.14 | 0.0254499 | 0.776632 | 1(Win) | true |
| Jsonifier (two-stage) | 2827.36 | 0.128376 | 249.38ms | 6701 | 80 | 673.563 | 2260.26 | 0.20145 | 0.865319 | 2(Loss) | true |
| simdjson (reflection) | 2617.34 | 0.0605177 | 270.406ms | 6701 | 80 | 174.668 | 2441.62 | 0.286489 | 0.93622 | 3(Loss) | true |
| Glaze | 2443.65 | 0.211113 | 285.423ms | 6701 | 2560 | 78032.1 | 2615.18 | 0.132627 | 1.00235 | 4(Loss) | true |
| simdjson (ondemand) | 2257.03 | 0.239091 | 306.813ms | 6701 | 2560 | 117320 | 2831.41 | 0.0473432 | 1.087 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11286.7 | 0.0930241 | 64.8608ms | 7376 | 160 | 53.7797 | 623.237 | 0.0320802 | 0.210288 | 1(Win) | true |
| Glaze | 4172.55 | 0.351836 | 172.304ms | 7376 | 2560 | 90065.7 | 1685.85 | 0.424693 | 0.584187 | 2(Loss) | true |
| simdjson (reflection) | 548.033 | 0.133669 | 1287.96ms | 7376 | 4890 | 1.43946e+06 | 12835.5 | 0.0241693 | 4.50855 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14614.8 | 0.115517 | 50.7937ms | 7376 | 160 | 49.4615 | 481.312 | 0.0727707 | 0.160343 | 1(Win) | true |
| Glaze | 4744.57 | 0.437048 | 153.681ms | 7376 | 1280 | 53742.2 | 1482.6 | 0.132877 | 0.512701 | 2(Loss) | true |
| simdjson (reflection) | 545.975 | 0.118013 | 1289.54ms | 7376 | 4890 | 1.13048e+06 | 12883.9 | 0.139972 | 4.52563 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2459.45 | 0.109479 | 66.9708ms | 1691 | 80 | 41.2253 | 655.7 | 0.0457317 | 0.964001 | 1(Win) | true |
| Jsonifier (two-stage) | 1963.58 | 0.0919964 | 85.4853ms | 1691 | 160 | 91.3382 | 821.288 | 0.232325 | 1.22104 | 2(Loss) | true |
| simdjson (reflection) | 1871.22 | 0.217986 | 86.7574ms | 1691 | 40 | 141.174 | 861.825 | 0.134586 | 1.2834 | 3(Loss) | true |
| simdjson (ondemand) | 1850.37 | 0.0529747 | 90.8832ms | 1691 | 320 | 68.2118 | 871.538 | 0.00573666 | 1.29743 | 4(Loss) | true |
| Glaze | 1649.33 | 0.0613107 | 101.427ms | 1691 | 160 | 57.4996 | 977.769 | 0.296352 | 1.46193 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3475.94 | 0.141084 | 53.2885ms | 1691 | 80 | 34.2759 | 463.95 | 0.0430895 | 0.671459 | 1(Win) | true |
| simdjson (ondemand) | 2357.96 | 0.0689093 | 76.1659ms | 1691 | 320 | 71.0754 | 683.922 | 0.362738 | 1.00963 | 2(Loss) | true |
| simdjson (reflection) | 2103.79 | 0.27811 | 82.8111ms | 1691 | 40 | 181.792 | 766.55 | 0.0282572 | 1.13771 | 3(Loss) | true |
| Glaze | 1849.75 | 0.0259983 | 94.5508ms | 1691 | 640 | 32.8802 | 871.83 | 0.0324495 | 1.29905 | 4(Loss) | true |
| Jsonifier (two-stage) | 1617.85 | 0.125806 | 75.0812ms | 1691 | 160 | 251.611 | 996.794 | 0.134989 | 1.4896 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15074.1 | 0.24719 | 15.1281ms | 1996 | 320 | 31.1795 | 126.278 | 0.0173259 | 0.130592 | 1(Win) | true |
| simdjson (reflection) | 12802 | 0.181105 | 17.3057ms | 1996 | 320 | 23.2049 | 148.691 | 0.0315153 | 0.16002 | 2(Loss) | true |
| Glaze | 6035.6 | 0.189302 | 34.2435ms | 1996 | 320 | 114.062 | 315.384 | 0.0108982 | 0.376559 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16620.6 | 0.138418 | 13.9554ms | 1996 | 1280 | 32.168 | 114.529 | 0.286637 | 0.114708 | 1(Win) | true |
| simdjson (reflection) | 14914 | 0.195137 | 15.0845ms | 1996 | 320 | 19.8502 | 127.634 | 0.356283 | 0.132344 | 2(Loss) | true |
| Glaze | 6688.16 | 0.149689 | 31.1711ms | 1996 | 320 | 58.0813 | 284.613 | 0.199435 | 0.33597 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2700.33 | 0.0514712 | 79.7262ms | 2158 | 320 | 49.2435 | 762.141 | 0.0995379 | 0.886284 | 1(Win) | true |
| simdjson (reflection) | 2380.19 | 0.141169 | 89.7736ms | 2158 | 80 | 119.192 | 864.65 | 0.0984024 | 1.00865 | 2(Loss) | true |
| Glaze | 2335.88 | 0.0880541 | 95.2929ms | 2158 | 80 | 48.1494 | 881.05 | 0.0567183 | 1.02855 | 3(Loss) | true |
| simdjson (ondemand) | 2326.64 | 0.10272 | 90.0353ms | 2158 | 40 | 33.0231 | 884.55 | 0.0622172 | 1.03306 | 4(Loss) | true |
| Jsonifier (two-stage) | 2103.41 | 0.152031 | 98.3012ms | 2158 | 40 | 88.5071 | 978.425 | 0.0946292 | 1.14632 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3387.56 | 0.113065 | 68.8191ms | 2158 | 80 | 37.7462 | 607.525 | 0.00411523 | 0.699484 | 1(Win) | true |
| simdjson (ondemand) | 2978.19 | 0.155221 | 77.0433ms | 2158 | 30 | 34.5161 | 691.033 | 0.0915663 | 0.800355 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 2677.46 | 0.113393 | 84.4242ms | 2158 | 40 | 30.3872 | 768.65 | 0.240104 | 0.893316 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2670.14 | 0.0789438 | 83.5467ms | 2158 | 320 | 118.473 | 770.756 | 0.335207 | 0.896064 | 3(Tie) | true |
| Jsonifier (two-stage) | 2609.04 | 0.165467 | 86.7306ms | 2158 | 160 | 272.572 | 788.806 | 0.0752154 | 0.917203 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15936.6 | 0.155868 | 19.8693ms | 2866 | 160 | 11.4339 | 171.506 | 0.134653 | 0.132838 | 1(Win) | true |
| Glaze | 4508.24 | 0.1203 | 63.7626ms | 2866 | 80 | 42.5563 | 606.275 | 0.0618149 | 0.526348 | 2(Loss) | true |
| simdjson (reflection) | 646.944 | 0.178983 | 425.293ms | 2866 | 2560 | 146380 | 4224.83 | 0.0632914 | 3.8036 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18718.4 | 0.269409 | 17.1013ms | 2866 | 160 | 24.7607 | 146.019 | 0.0728176 | 0.109482 | 1(Win) | true |
| Glaze | 5344.87 | 0.123206 | 53.9121ms | 2866 | 80 | 31.7563 | 511.375 | 0.186119 | 0.438599 | 2(Loss) | true |
| simdjson (reflection) | 646.28 | 0.0635956 | 427.718ms | 2866 | 80 | 578.703 | 4229.18 | 0.0325017 | 3.80707 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2407.7 | 0.132709 | 177.013ms | 4390 | 40 | 213.003 | 1738.85 | 0.138788 | 1.01302 | 1(Win) | true |
| Jsonifier (two-stage) | 2078.67 | 0.204418 | 203.558ms | 4390 | 4890 | 82890.6 | 2014.09 | 0.298749 | 1.17594 | 2(Loss) | true |
| Glaze | 1717.05 | 0.124723 | 246.862ms | 4390 | 30 | 277.444 | 2438.27 | 0.192389 | 1.42612 | 3(Loss) | true |
| simdjson (reflection) | 1530.51 | 0.0672994 | 278.284ms | 4390 | 160 | 542.248 | 2735.44 | 0.137965 | 1.60275 | 4(Loss) | true |
| simdjson (ondemand) | 1391.15 | 0.111281 | 306.915ms | 4390 | 30 | 336.464 | 3009.47 | 0.128649 | 1.76389 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2706.52 | 0.0891833 | 169.722ms | 4390 | 160 | 304.505 | 1546.87 | 0.0149518 | 0.899381 | 1(Win) | true |
| Jsonifier (two-stage) | 2271.42 | 0.0453648 | 200.696ms | 4390 | 640 | 447.458 | 1843.18 | 0.39382 | 1.07493 | 2(Loss) | true |
| Glaze | 1886.15 | 0.139292 | 238.573ms | 4390 | 30 | 286.782 | 2219.67 | 0.0570982 | 1.29781 | 3(Loss) | true |
| simdjson (reflection) | 1630.7 | 0.155163 | 272.582ms | 4390 | 4890 | 77600.7 | 2567.39 | 0.0116798 | 1.50297 | 4(Loss) | true |
| simdjson (ondemand) | 1497.66 | 0.0908592 | 295.306ms | 4390 | 40 | 258.049 | 2795.45 | 0.0137109 | 1.638 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13708.2 | 0.0489436 | 33.1664ms | 4390 | 1280 | 28.6002 | 305.41 | 0.173899 | 0.165134 | 1(Win) | true |
| simdjson (reflection) | 11664.8 | 0.101809 | 39.1865ms | 4390 | 160 | 21.3634 | 358.913 | 0.0348153 | 0.196894 | 2(Loss) | true |
| Glaze | 3461.84 | 0.230508 | 124.161ms | 4390 | 30 | 233.137 | 1209.37 | 0.118379 | 0.69962 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14736.5 | 0.0951082 | 30.92ms | 4390 | 320 | 23.363 | 284.1 | 0.00219988 | 0.15264 | 1(Win) | true |
| simdjson (reflection) | 12671 | 0.0571945 | 35.507ms | 4390 | 640 | 22.8556 | 330.409 | 0.127846 | 0.18021 | 2(Loss) | true |
| Glaze | 3774.76 | 0.117475 | 114.301ms | 4390 | 160 | 271.622 | 1109.11 | 0.0891145 | 0.640417 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3862.47 | 0.172795 | 233.726ms | 9378 | 30 | 480.259 | 2315.5 | 0.217849 | 0.633753 | 1(Win) | true |
| Jsonifier (two-stage) | 3460.68 | 0.0761921 | 262.285ms | 9378 | 80 | 310.176 | 2584.34 | 0.0672772 | 0.708519 | 2(Loss) | true |
| simdjson (reflection) | 2964.41 | 0.0895431 | 303.19ms | 9378 | 40 | 291.922 | 3016.97 | 0.0725918 | 0.827978 | 3(Loss) | true |
| simdjson (ondemand) | 2746.05 | 0.106261 | 326.738ms | 9378 | 40 | 479.087 | 3256.88 | 0.0406666 | 0.894583 | 4(Loss) | true |
| Glaze | 2684.1 | 0.138502 | 340.536ms | 9378 | 4890 | 104147 | 3332.05 | 0.1176 | 0.915322 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4238.76 | 0.029816 | 226.871ms | 9378 | 320 | 126.646 | 2109.95 | 0.0948472 | 0.577119 | 1(Win) | true |
| Jsonifier (two-stage) | 3717.81 | 0.121804 | 258.75ms | 9378 | 40 | 343.426 | 2405.6 | 0.0402002 | 0.658712 | 2(Loss) | true |
| simdjson (reflection) | 3126.87 | 0.096802 | 296.292ms | 9378 | 40 | 306.64 | 2860.22 | 0.0358492 | 0.784456 | 3(Loss) | true |
| simdjson (ondemand) | 2942.07 | 0.0588519 | 321.077ms | 9378 | 80 | 256.05 | 3039.89 | 0.0390792 | 0.834286 | 4(Loss) | true |
| Glaze | 2872.65 | 0.0818375 | 335.086ms | 9378 | 40 | 259.669 | 3113.35 | 0.0530257 | 0.854809 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21820.1 | 0.291506 | 53.7525ms | 11521 | 4890 | 10535.8 | 503.539 | 0.0100889 | 0.107709 | 1(Win) | true |
| Glaze | 5077.33 | 0.0684157 | 220.963ms | 11521 | 160 | 350.704 | 2163.99 | 0.498888 | 0.481817 | 2(Loss) | true |
| simdjson (reflection) | 587.082 | 0.440497 | 1891.22ms | 11521 | 160 | 1.0874e+06 | 18715.1 | 0.13654 | 4.21132 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23701.8 | 0.0776871 | 53.5455ms | 11521 | 160 | 20.7508 | 463.562 | 0.0539011 | 0.0986226 | 1(Win) | true |
| Glaze | 6187.34 | 0.0319138 | 181.958ms | 11521 | 160 | 51.3864 | 1775.77 | 0.147956 | 0.394381 | 2(Loss) | true |
| simdjson (reflection) | 585.499 | 0.189324 | 1893.78ms | 11521 | 640 | 807830 | 18765.7 | 0.00664401 | 4.22276 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3099.95 | 0.177817 | 146.831ms | 4669 | 4890 | 31900.1 | 1436.38 | 0.145404 | 0.78426 | 1(Win) | true |
| Jsonifier (two-stage) | 2592.5 | 0.123864 | 214.717ms | 4669 | 30 | 135.775 | 1717.53 | 0.193701 | 0.940701 | 2(Loss) | true |
| Glaze | 1695.98 | 0.0687189 | 274.898ms | 4669 | 40 | 130.203 | 2625.45 | 0.019683 | 1.44531 | 3(Loss) | true |
| simdjson (reflection) | 1630.77 | 0.146504 | 279.386ms | 4669 | 30 | 480.047 | 2730.43 | 0.0635223 | 1.50331 | 4(Loss) | true |
| simdjson (ondemand) | 1371.4 | 0.0875793 | 345.676ms | 4669 | 40 | 323.43 | 3246.82 | 0.0710446 | 1.79155 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3270.38 | 0.0553091 | 142.514ms | 4669 | 80 | 45.3665 | 1361.53 | 0.220828 | 0.74241 | 1(Win) | true |
| Jsonifier (two-stage) | 2778.34 | 0.133107 | 168.408ms | 4669 | 40 | 182.028 | 1602.65 | 0.0446976 | 0.876751 | 2(Loss) | true |
| Glaze | 1849.8 | 0.0650356 | 248.633ms | 4669 | 80 | 196.06 | 2407.12 | 0.100641 | 1.32412 | 3(Loss) | true |
| simdjson (reflection) | 1706.57 | 0.0969553 | 269.372ms | 4669 | 40 | 255.977 | 2609.15 | 0.0083048 | 1.43599 | 4(Loss) | true |
| simdjson (ondemand) | 1501.57 | 0.0921405 | 302.181ms | 4669 | 30 | 223.964 | 2965.37 | 0.0606639 | 1.63473 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16929.6 | 0.112643 | 29.1865ms | 4669 | 320 | 28.0876 | 263.012 | 0.00237626 | 0.131978 | 1(Win) | true |
| simdjson (reflection) | 11629.9 | 0.0418509 | 40.9813ms | 4669 | 1280 | 32.8637 | 382.868 | 0.288338 | 0.198609 | 2(Loss) | true |
| Glaze | 2036.82 | 0.199453 | 222.266ms | 4669 | 2560 | 48670.4 | 2186.11 | 0.0483467 | 1.2013 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18166 | 0.228238 | 27.193ms | 4669 | 80 | 25.0378 | 245.113 | 0.0152968 | 0.12206 | 1(Win) | true |
| simdjson (reflection) | 13585.7 | 0.152675 | 35.2865ms | 4669 | 160 | 40.0629 | 327.75 | 0.313719 | 0.168102 | 2(Loss) | true |
| Glaze | 2213.14 | 0.158219 | 205.91ms | 4669 | 4890 | 49551.5 | 2011.94 | 0.00491855 | 1.10438 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3987.36 | 0.0934328 | 195.304ms | 7932 | 30 | 94.2575 | 1897.13 | 0.173645 | 0.61304 | 1(Win) | true |
| Jsonifier (two-stage) | 3793.95 | 0.168335 | 201.778ms | 7932 | 4890 | 55086.2 | 1993.85 | 0.0112614 | 0.64401 | 2(Loss) | true |
| simdjson (reflection) | 2653.69 | 0.0733864 | 290.987ms | 7932 | 80 | 350.096 | 2850.57 | 0.065733 | 0.924346 | 3(Loss) | true |
| Glaze | 2195.05 | 0.451584 | 344.721ms | 7932 | 320 | 77500.3 | 3446.18 | 0.0567071 | 1.11922 | 4(Loss) | true |
| simdjson (ondemand) | 2129.93 | 0.0898798 | 360.307ms | 7932 | 40 | 407.587 | 3551.55 | 0.0961097 | 1.15346 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4159.03 | 0.0515204 | 188.699ms | 7932 | 80 | 70.2475 | 1818.83 | 0.11697 | 0.586799 | 1(Win) | true |
| Jsonifier (two-stage) | 3945.17 | 0.0324414 | 196.289ms | 7932 | 320 | 123.818 | 1917.42 | 0.102456 | 0.618836 | 2(Loss) | true |
| simdjson (reflection) | 2755.2 | 0.0488923 | 284.294ms | 7932 | 160 | 288.311 | 2745.56 | 0.0971081 | 0.890085 | 3(Loss) | true |
| Glaze | 2344.75 | 0.0829076 | 338.617ms | 7932 | 30 | 214.626 | 3226.17 | 0.196698 | 1.04747 | 4(Loss) | true |
| simdjson (ondemand) | 2323.12 | 0.0821207 | 325.336ms | 7932 | 30 | 214.51 | 3256.2 | 0.195907 | 1.05698 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14713.9 | 0.103429 | 63.5115ms | 9249 | 160 | 61.5085 | 599.469 | 0.252709 | 0.161009 | 1(Win) | true |
| Glaze | 3516.81 | 0.0893095 | 255.407ms | 9249 | 160 | 802.8 | 2508.11 | 0.124502 | 0.696758 | 2(Loss) | true |
| simdjson (reflection) | 524.871 | 0.373787 | 1688.88ms | 9249 | 320 | 1.26265e+06 | 16805.1 | 0.0435324 | 4.70955 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16300.1 | 0.186433 | 56.9516ms | 9249 | 30 | 30.5333 | 541.133 | 0.05547 | 0.144563 | 1(Win) | true |
| Glaze | 3835.99 | 0.0863631 | 234.696ms | 9249 | 80 | 315.486 | 2299.41 | 0.00054362 | 0.638073 | 2(Loss) | true |
| simdjson (reflection) | 528.712 | 0.071078 | 1674.74ms | 9249 | 4890 | 687591 | 16683 | 0.134687 | 4.67562 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1019.57 | 0.126391 | 433.095ms | 4604 | 4890 | 144870 | 4306.44 | 0.221397 | 2.4084 | 1(Win) | true |
| Jsonifier (two-stage) | 924.095 | 0.125082 | 477.006ms | 4604 | 30 | 1059.62 | 4751.37 | 0.113522 | 2.66434 | 2(Loss) | true |
| simdjson (reflection) | 691.77 | 0.133533 | 642.13ms | 4604 | 2560 | 183893 | 6347.07 | 0.213113 | 3.56441 | 3(Loss) | true |
| Glaze | 686.437 | 0.196096 | 643.07ms | 4604 | 1280 | 201381 | 6396.39 | 0.0322344 | 3.59214 | 4(Loss) | true |
| simdjson (ondemand) | 587.004 | 0.12511 | 728.674ms | 4604 | 40 | 3502.93 | 7479.88 | 0.126834 | 4.20225 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1235.27 | 0.187081 | 424.766ms | 4604 | 4890 | 216229 | 3554.45 | 0.338358 | 1.98612 | 1(Win) | true |
| Jsonifier (two-stage) | 1099.33 | 0.112869 | 472.062ms | 4604 | 30 | 609.655 | 3994 | 0.153328 | 2.23611 | 2(Loss) | true |
| Glaze | 781.025 | 0.17216 | 636.62ms | 4604 | 30 | 2810.13 | 5621.73 | 0.0551736 | 3.1551 | 3(Loss) | true |
| simdjson (reflection) | 768.271 | 0.282374 | 658.594ms | 4604 | 1280 | 333351 | 5715.06 | 0.404195 | 3.20796 | 4(Loss) | true |
| simdjson (ondemand) | 672.89 | 0.223924 | 735.947ms | 4604 | 1280 | 273270 | 6525.16 | 0.127492 | 3.66477 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2771.52 | 0.0527486 | 173.539ms | 4918 | 80 | 63.7462 | 1692.28 | 0.0147708 | 0.879933 | 1(Win) | true |
| simdjson (reflection) | 1553.49 | 0.0329857 | 306.497ms | 4918 | 80 | 79.3416 | 3019.11 | 0.0781903 | 1.58069 | 2(Loss) | true |
| Glaze | 1073.83 | 0.277247 | 414.542ms | 4604 | 640 | 82245 | 4088.83 | 0.0828173 | 2.29113 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2880.59 | 0.0556073 | 166.691ms | 4918 | 80 | 65.5797 | 1628.2 | 0.0184287 | 0.845773 | 1(Win) | true |
| simdjson (reflection) | 1592.46 | 0.0326005 | 301.284ms | 4918 | 80 | 73.753 | 2945.24 | 0.0802786 | 1.54098 | 2(Loss) | true |
| Glaze | 1121.41 | 0.162212 | 398.132ms | 4604 | 4890 | 197250 | 3915.35 | 0.0338005 | 2.19278 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2892.8 | 0.105402 | 605.603ms | 18245 | 4890 | 196542 | 6014.86 | 0.0346195 | 0.851949 | 1(Win) | true |
| Jsonifier (two-stage) | 2793 | 0.127466 | 626.454ms | 18245 | 4890 | 308350 | 6229.79 | 0.19691 | 0.882723 | 2(Loss) | true |
| simdjson (reflection) | 2487.14 | 0.236098 | 707.776ms | 18245 | 640 | 174603 | 6995.9 | 0.0881213 | 0.99169 | 3(Loss) | true |
| simdjson (ondemand) | 2238.94 | 0.161849 | 782.971ms | 18245 | 1280 | 202503 | 7771.44 | 0.00114601 | 1.10218 | 4(Loss) | true |
| Glaze | 1920.84 | 0.109529 | 914.239ms | 18245 | 4890 | 481366 | 9058.44 | 0.129719 | 1.28526 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3602.68 | 0.0707291 | 555.79ms | 18245 | 160 | 1867.04 | 4829.68 | 0.00841082 | 0.683439 | 1(Win) | true |
| Jsonifier | 3305.53 | 0.1859 | 603.336ms | 18245 | 2560 | 245136 | 5263.85 | 0.0345785 | 0.745283 | 2(Loss) | true |
| simdjson (reflection) | 2698.68 | 0.100415 | 722.668ms | 18245 | 4890 | 204971 | 6447.53 | 0.240543 | 0.913714 | 3(Loss) | true |
| simdjson (ondemand) | 2364.28 | 0.0676538 | 824.414ms | 18245 | 80 | 1983.19 | 7359.44 | 0.0579524 | 1.04352 | 4(Loss) | true |
| Glaze | 2077.38 | 0.237586 | 916.953ms | 18245 | 640 | 253442 | 8375.84 | 0.00152967 | 1.18821 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8710.58 | 0.0965437 | 275.834ms | 24893 | 30 | 207.697 | 2725.4 | 0.0991663 | 0.281548 | 1(Win) | true |
| Glaze | 3687.64 | 0.109569 | 640.139ms | 24579 | 30 | 1455.22 | 6356.47 | 0.0257022 | 0.668639 | 2(Loss) | true |
| simdjson (reflection) | 561.258 | 0.0661546 | 4234.53ms | 24893 | 4890 | 3.82876e+06 | 42297.5 | 0.0750115 | 4.40842 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8897.15 | 0.0918871 | 275.655ms | 24893 | 40 | 240.449 | 2668.25 | 0.0281004 | 0.275677 | 1(Win) | true |
| Glaze | 4094.67 | 0.193716 | 575.018ms | 24579 | 2560 | 314818 | 5724.6 | 0.0460928 | 0.601929 | 2(Loss) | true |
| simdjson (reflection) | 562.389 | 0.0860896 | 4299.93ms | 24893 | 1280 | 1.69041e+06 | 42212.5 | 0.599696 | 4.39972 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1326.19 | 0.0392224 | 92.0394ms | 1219 | 320 | 37.8282 | 876.594 | 0.252471 | 1.80852 | 1(Win) | true |
| Jsonifier (two-stage) | 1278.76 | 0.0400341 | 94.6568ms | 1219 | 320 | 42.3875 | 909.103 | 0.00721917 | 1.88066 | 2(Loss) | true |
| simdjson (ondemand) | 839.437 | 0.0328832 | 143.033ms | 1219 | 640 | 132.727 | 1384.89 | 0.0723811 | 2.89455 | 3(Loss) | true |
| simdjson (reflection) | 814.734 | 0.0671406 | 147.385ms | 1219 | 160 | 146.847 | 1426.88 | 0.538042 | 2.98487 | 4(Loss) | true |
| Glaze | 774.039 | 0.162258 | 154.024ms | 1219 | 30 | 178.162 | 1501.9 | 0.042151 | 3.14304 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1499.56 | 0.495101 | 85.0512ms | 1219 | 2560 | 37714.4 | 775.246 | 0.196088 | 1.59661 | 1(Win) | true |
| Jsonifier (two-stage) | 1390.79 | 0.0740109 | 90.9446ms | 1219 | 80 | 30.6171 | 835.875 | 0.00897344 | 1.72306 | 2(Loss) | true |
| Glaze | 1161.75 | 0.243586 | 124.408ms | 1219 | 4890 | 29053.2 | 1000.67 | 0.679264 | 2.07471 | 3(Loss) | true |
| simdjson (ondemand) | 1105.28 | 0.0418483 | 116.306ms | 1219 | 640 | 123.994 | 1051.8 | 0.0614639 | 2.18446 | 4(Loss) | true |
| simdjson (reflection) | 935.985 | 0.102726 | 135.476ms | 1219 | 160 | 260.464 | 1242.04 | 0.117612 | 2.5924 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1870.88 | 0.0309539 | 66.8157ms | 1251 | 640 | 24.9364 | 637.692 | 0.0986473 | 1.26975 | 1(Win) | true |
| simdjson (reflection) | 1380.28 | 0.0321749 | 89.5274ms | 1251 | 320 | 24.7495 | 864.353 | 0.0711731 | 1.73953 | 2(Loss) | true |
| Glaze | 1092.65 | 0.0340682 | 106.437ms | 1181 | 80 | 9.86566 | 1030.79 | 0.0690742 | 2.21153 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1886.24 | 0.0592264 | 66.1412ms | 1251 | 160 | 22.4528 | 632.5 | 0.0710957 | 1.25834 | 1(Win) | true |
| simdjson (reflection) | 1419.45 | 0.0325148 | 87.3669ms | 1251 | 160 | 11.9497 | 840.5 | 0.247749 | 1.69165 | 2(Loss) | true |
| Glaze | 1115.46 | 0.0329458 | 104.053ms | 1181 | 160 | 17.7056 | 1009.71 | 0.00557062 | 2.16289 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2101.84 | 0.112358 | 101.462ms | 2157 | 40 | 48.3692 | 978.7 | 0.122762 | 1.14717 | 1(Win) | true |
| Jsonifier | 1829.85 | 0.0617708 | 118.62ms | 2157 | 80 | 38.5766 | 1124.17 | 0 | 1.32223 | 2(Loss) | true |
| simdjson (ondemand) | 1467.95 | 0.140936 | 143.397ms | 2157 | 40 | 156.02 | 1401.33 | 0.0160588 | 1.65519 | 3(Loss) | true |
| simdjson (reflection) | 1409.51 | 0.135514 | 151.978ms | 2157 | 40 | 156.456 | 1459.42 | 0.00742246 | 1.7251 | 4(Loss) | true |
| Glaze | 1363.2 | 0.0905097 | 156.538ms | 2157 | 40 | 74.6154 | 1509 | 0.0596066 | 1.7857 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2327.54 | 0.183396 | 97.3417ms | 2157 | 40 | 105.087 | 883.8 | 0.511771 | 1.03144 | 1(Win) | true |
| Jsonifier | 2050.51 | 0.179863 | 108.981ms | 2157 | 4890 | 15921 | 1003.2 | 0.00986153 | 1.17557 | 2(Loss) | true |
| simdjson (ondemand) | 1872.15 | 0.117062 | 124.352ms | 2157 | 80 | 132.354 | 1098.78 | 0.104553 | 1.29135 | 3(Loss) | true |
| Glaze | 1653.19 | 0.0520931 | 141.745ms | 2157 | 320 | 134.451 | 1244.31 | 0.0391631 | 1.46717 | 4(Loss) | true |
| simdjson (reflection) | 1551.7 | 0.214922 | 145.112ms | 2157 | 4890 | 39696.8 | 1325.69 | 0.223927 | 1.56332 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3402.13 | 0.0755925 | 74.6669ms | 2566 | 160 | 47.3031 | 719.294 | 0.0008689 | 0.70169 | 1(Win) | true |
| Glaze | 1940.04 | 0.076302 | 127.397ms | 2507 | 40 | 35.3686 | 1232.38 | 0.010142 | 1.24887 | 2(Loss) | true |
| simdjson (reflection) | 326.552 | 0.332711 | 763.947ms | 2566 | 320 | 198927 | 7493.83 | 0.0926619 | 7.53478 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3447.6 | 0.0670425 | 73.5733ms | 2566 | 160 | 36.2327 | 709.806 | 0.0202479 | 0.692064 | 1(Win) | true |
| Glaze | 2112.01 | 0.112417 | 116.807ms | 2507 | 30 | 48.5851 | 1132.03 | 0.117921 | 1.14525 | 2(Loss) | true |
| simdjson (reflection) | 322.969 | 0.0477622 | 766.132ms | 2566 | 80 | 1047.73 | 7576.99 | 0.0268834 | 7.64036 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3339.24 | 0.0760439 | 102.511ms | 3450 | 160 | 89.8239 | 985.306 | 0.00570856 | 0.722257 | 1(Win) | true |
| Jsonifier (two-stage) | 2693.55 | 0.081521 | 126.864ms | 3450 | 320 | 317.304 | 1221.5 | 0.0986541 | 0.899741 | 2(Loss) | true |
| simdjson (reflection) | 2522.49 | 0.32326 | 133.363ms | 3450 | 2560 | 45511.8 | 1304.34 | 0.113843 | 0.961874 | 3(Loss) | true |
| simdjson (ondemand) | 2186.61 | 0.134682 | 154.225ms | 3450 | 160 | 657.107 | 1504.69 | 0.348875 | 1.11245 | 4(Loss) | true |
| Glaze | 1891.27 | 0.389081 | 177.219ms | 3450 | 1280 | 58643.6 | 1739.66 | 0.115236 | 1.28973 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3657.94 | 0.0896878 | 99.483ms | 3450 | 160 | 104.124 | 899.462 | 0.174798 | 0.656837 | 1(Win) | true |
| Jsonifier (two-stage) | 2998.53 | 0.155053 | 121.599ms | 3450 | 80 | 231.563 | 1097.26 | 0.0102517 | 0.80688 | 2(Loss) | true |
| simdjson (ondemand) | 2854.54 | 0.206407 | 129.411ms | 3450 | 80 | 452.797 | 1152.61 | 0.525373 | 0.847964 | 3(Loss) | true |
| simdjson (reflection) | 2715.96 | 0.181755 | 132.749ms | 3450 | 80 | 387.842 | 1211.42 | 0.0041272 | 0.892069 | 4(Loss) | true |
| Glaze | 2201.33 | 0.0607185 | 160.417ms | 3450 | 320 | 263.549 | 1494.63 | 0.20469 | 1.10534 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13049.7 | 0.0628829 | 27.7097ms | 3450 | 2560 | 64.3495 | 252.127 | 0.270705 | 0.170434 | 1(Win) | true |
| simdjson (reflection) | 11813.5 | 0.557099 | 30.1857ms | 3450 | 4890 | 11772.2 | 278.511 | 0.138769 | 0.190418 | 2(Loss) | true |
| Glaze | 6262.6 | 0.0555861 | 55.5415ms | 3450 | 1280 | 109.162 | 525.369 | 0.0671695 | 0.375886 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20516.3 | 0.194584 | 18.3977ms | 3450 | 160 | 15.5801 | 160.369 | 0.0819097 | 0.100899 | 1(Win) | true |
| simdjson (reflection) | 18908.4 | 0.249448 | 20.1012ms | 3450 | 160 | 30.1446 | 174.006 | 0.503895 | 0.111723 | 2(Loss) | true |
| Glaze | 7663.83 | 0.089839 | 45.8562ms | 3450 | 160 | 23.8011 | 429.312 | 0.0436554 | 0.303621 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3615.16 | 0.0667496 | 117.48ms | 4321 | 160 | 92.6258 | 1139.88 | 0.0592521 | 0.669778 | 1(Win) | true |
| simdjson (reflection) | 3039.63 | 0.28105 | 138.926ms | 4321 | 30 | 435.528 | 1355.7 | 0.248952 | 0.798056 | 2(Loss) | true |
| Jsonifier (two-stage) | 3020.3 | 0.0753683 | 144.134ms | 4321 | 320 | 338.374 | 1364.38 | 0.16863 | 0.804446 | 3(Loss) | true |
| simdjson (ondemand) | 2669.7 | 0.22119 | 156.891ms | 4321 | 4890 | 57001.6 | 1543.56 | 0.132052 | 0.911973 | 4(Loss) | true |
| Glaze | 2078.34 | 0.127038 | 201.302ms | 4321 | 40 | 253.782 | 1982.75 | 0.00588443 | 1.17603 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4075.18 | 0.153457 | 113.367ms | 4321 | 40 | 96.3179 | 1011.2 | 0 | 0.592641 | 1(Win) | true |
| simdjson (ondemand) | 3384.93 | 0.255315 | 137.88ms | 4321 | 4890 | 47242.2 | 1217.4 | 0.828809 | 0.715752 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 3334.74 | 0.180208 | 136.379ms | 4321 | 40 | 198.358 | 1235.72 | 0.0195528 | 0.726967 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3330.22 | 0.0813427 | 136.863ms | 4321 | 320 | 324.197 | 1237.4 | 0.011871 | 0.72787 | 3(Tie) | true |
| Glaze | 2316.84 | 0.169856 | 187.597ms | 4321 | 4890 | 44631.8 | 1778.64 | 0.20345 | 1.05325 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15311.4 | 0.168159 | 31.3073ms | 4654 | 320 | 76.0345 | 289.875 | 0.207415 | 0.148019 | 1(Win) | true |
| Glaze | 5219.75 | 0.0710482 | 88.02ms | 4654 | 320 | 116.791 | 850.309 | 0.143904 | 0.459166 | 2(Loss) | true |
| simdjson (reflection) | 628.802 | 0.075095 | 704.889ms | 4654 | 40 | 1123.85 | 7058.5 | 0.0476739 | 3.92315 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18649 | 0.0609159 | 25.9452ms | 4654 | 1280 | 26.9038 | 237.997 | 0.357105 | 0.118312 | 1(Win) | true |
| Glaze | 5991.16 | 0.230322 | 76.7357ms | 4654 | 40 | 116.456 | 740.825 | 0.0979597 | 0.398297 | 2(Loss) | true |
| simdjson (reflection) | 633.275 | 0.0685827 | 702.598ms | 4654 | 40 | 924.182 | 7008.65 | 0.294071 | 3.89495 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 8266.01 | 0.120213 | 36.2283ms | 2889 | 160 | 25.6879 | 333.312 | 0.168476 | 0.276703 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8242.37 | 0.0957858 | 36.1693ms | 2889 | 320 | 32.8053 | 334.269 | 0.018694 | 0.276979 | 1(Tie) | true |
| simdjson (ondemand) | 6920.79 | 0.0671589 | 42.3543ms | 2889 | 320 | 22.874 | 398.1 | 0.154093 | 0.334703 | 3(Loss) | true |
| simdjson (reflection) | 6788 | 0.143966 | 43.2407ms | 2889 | 80 | 27.3163 | 405.887 | 0.126426 | 0.341597 | 4(Loss) | true |
| Glaze | 2730.37 | 0.0560358 | 141.492ms | 2889 | 160 | 51.1569 | 1009.08 | 0.0675575 | 0.883446 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8390.78 | 0.114001 | 36.9304ms | 2889 | 160 | 22.4195 | 328.356 | 0.165324 | 0.27225 | 1(Win) | true |
| Jsonifier (two-stage) | 8350.26 | 0.0290665 | 35.8893ms | 2889 | 2560 | 23.5461 | 329.95 | 0.294351 | 0.27314 | 2(Loss) | true |
| simdjson (reflection) | 7101.6 | 0.0486253 | 41.3336ms | 2889 | 640 | 22.7765 | 387.964 | 0.00523594 | 0.325526 | 3(Loss) | true |
| simdjson (ondemand) | 6857.06 | 0.153368 | 46.0973ms | 2889 | 40 | 15.1897 | 401.8 | 0.033173 | 0.338794 | 4(Loss) | true |
| Glaze | 2765.47 | 0.14887 | 102.865ms | 2889 | 160 | 351.962 | 996.275 | 0.122807 | 0.872798 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8992.43 | 0.165468 | 43.2148ms | 3808 | 80 | 35.7241 | 403.85 | 0.254453 | 0.257209 | 1(Win) | true |
| Jsonifier (two-stage) | 8893.33 | 0.241338 | 43.0548ms | 3808 | 40 | 38.8487 | 408.35 | 0.0122459 | 0.261469 | 2(Loss) | true |
| simdjson (ondemand) | 8332.74 | 0.048754 | 60.7189ms | 3808 | 640 | 28.8947 | 435.822 | 0.0846819 | 0.27961 | 3(Loss) | true |
| simdjson (reflection) | 8250.8 | 0.182365 | 84.8416ms | 3808 | 40 | 25.7718 | 440.15 | 0.0340909 | 0.283128 | 4(Loss) | true |
| Glaze | 3172.58 | 0.0505587 | 117.807ms | 3808 | 160 | 53.5896 | 1144.68 | 0.0748585 | 0.763084 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 9073.69 | 0.15043 | 42.7679ms | 3808 | 30 | 10.8747 | 400.233 | 0.332033 | 0.255313 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9026.33 | 0.27392 | 42.6098ms | 3808 | 30 | 36.4368 | 402.333 | 0.174288 | 0.256215 | 1(Tie) | true |
| simdjson (reflection) | 8528.24 | 0.0803646 | 45.2112ms | 3808 | 320 | 37.4761 | 425.831 | 0.0675606 | 0.272015 | 3(Loss) | true |
| simdjson (ondemand) | 8435.26 | 0.104121 | 45.8253ms | 3808 | 80 | 16.0753 | 430.525 | 0.0290428 | 0.275469 | 4(Loss) | true |
| Glaze | 3186.45 | 0.0345194 | 117.038ms | 3808 | 320 | 49.5285 | 1139.7 | 0.0769897 | 0.759168 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2992.67 | 0.105309 | 96.9895ms | 2889 | 80 | 75.196 | 920.638 | 0.21001 | 0.804288 | 1(Win) | true |
| Jsonifier (two-stage) | 2229.82 | 0.199533 | 133.744ms | 2889 | 80 | 486.268 | 1235.6 | 0.0182131 | 1.08623 | 2(Loss) | true |
| simdjson (reflection) | 2103.6 | 0.146448 | 134.584ms | 2889 | 80 | 294.323 | 1309.74 | 0.00668117 | 1.15304 | 3(Loss) | true |
| Glaze | 2005.87 | 0.0849894 | 138.055ms | 2889 | 40 | 54.5103 | 1373.55 | 0.0619218 | 1.21042 | 4(Loss) | true |
| simdjson (ondemand) | 1770.89 | 0.0783134 | 159.267ms | 2889 | 80 | 118.762 | 1555.81 | 0.12791 | 1.37443 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3302.27 | 0.136752 | 91.0686ms | 2889 | 40 | 52.0712 | 834.325 | 0.179107 | 0.725796 | 1(Win) | true |
| Jsonifier (two-stage) | 2488.84 | 0.129928 | 118.961ms | 2889 | 160 | 331 | 1107.01 | 0.121239 | 0.971621 | 2(Loss) | true |
| Glaze | 2212.38 | 0.0569766 | 132.013ms | 2889 | 80 | 40.2771 | 1245.34 | 0.0371247 | 1.09567 | 3(Loss) | true |
| simdjson (reflection) | 2193.88 | 0.0805049 | 133.746ms | 2889 | 320 | 327.087 | 1255.84 | 0.175619 | 1.10464 | 4(Loss) | true |
| simdjson (ondemand) | 1888.75 | 0.188829 | 152.822ms | 2889 | 4890 | 37101.8 | 1458.73 | 0.0352379 | 1.28718 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13093.1 | 0.259733 | 24.2897ms | 2963 | 160 | 50.2751 | 215.819 | 0.0665625 | 0.167584 | 1(Win) | true |
| simdjson (reflection) | 11141.4 | 0.218379 | 27.7757ms | 2963 | 80 | 24.5411 | 253.625 | 0.500196 | 0.199152 | 2(Loss) | true |
| Glaze | 5087.29 | 0.0966484 | 58.4484ms | 2963 | 640 | 184.442 | 555.45 | 0.0810811 | 0.46427 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15872.7 | 0.348305 | 20.1283ms | 2963 | 80 | 30.7589 | 178.025 | 0.112218 | 0.134842 | 1(Win) | true |
| simdjson (reflection) | 13508.1 | 0.110824 | 23.4988ms | 2963 | 640 | 34.3977 | 209.189 | 0.472038 | 0.160665 | 2(Loss) | true |
| Glaze | 5336.11 | 0.121322 | 54.8011ms | 2963 | 40 | 16.5103 | 529.55 | 0.028334 | 0.440694 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3162.87 | 0.0736874 | 118.136ms | 3808 | 160 | 114.535 | 1148.19 | 0.00816567 | 0.765177 | 1(Win) | true |
| simdjson (reflection) | 2732.28 | 0.103541 | 136.488ms | 3808 | 160 | 303.03 | 1329.14 | 0.0643797 | 0.889095 | 2(Loss) | true |
| Jsonifier (two-stage) | 2637.75 | 0.230341 | 141.464ms | 3808 | 40 | 402.281 | 1376.78 | 0.102397 | 0.920365 | 3(Loss) | true |
| simdjson (ondemand) | 2265.84 | 0.0400391 | 163.953ms | 3808 | 320 | 131.782 | 1602.76 | 0.042718 | 1.07507 | 4(Loss) | true |
| Glaze | 2215.97 | 0.0613531 | 168.221ms | 3808 | 160 | 161.755 | 1638.83 | 0.34672 | 1.10017 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3435.33 | 0.0751977 | 113.335ms | 3808 | 160 | 101.108 | 1057.13 | 0.0597492 | 0.702966 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 2905.68 | 0.203362 | 133.134ms | 3808 | 40 | 258.404 | 1249.83 | 0.0260104 | 0.833476 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2901.56 | 0.210026 | 132.863ms | 3808 | 40 | 276.4 | 1251.6 | 0.253651 | 0.834651 | 2(Tie) | true |
| simdjson (ondemand) | 2456.7 | 0.0511474 | 156.06ms | 3808 | 160 | 91.4653 | 1478.24 | 0.159564 | 0.990206 | 4(Loss) | true |
| Glaze | 2392.27 | 0.12151 | 162.212ms | 3808 | 40 | 136.1 | 1518.05 | 0.0625411 | 1.01746 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10969 | 0.0541992 | 40.0734ms | 4300 | 1280 | 52.5528 | 373.852 | 0.033656 | 0.210294 | 1(Win) | true |
| Glaze | 3841.63 | 0.148804 | 109.633ms | 4300 | 80 | 201.847 | 1067.46 | 0.462331 | 0.628721 | 2(Loss) | true |
| simdjson (reflection) | 616.539 | 0.15342 | 672.174ms | 4300 | 2560 | 266574 | 6651.32 | 0.0324289 | 3.99959 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12330.6 | 0.059123 | 37.2214ms | 4300 | 1280 | 49.4868 | 332.57 | 0.193662 | 0.185375 | 1(Win) | true |
| Glaze | 4695.75 | 0.137837 | 91.282ms | 4300 | 40 | 57.959 | 873.3 | 0.195044 | 0.511221 | 2(Loss) | true |
| simdjson (reflection) | 617.634 | 0.121693 | 676.239ms | 4300 | 30 | 1958.53 | 6639.53 | 0.14077 | 3.99289 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4197.52 | 0.235461 | 106.356ms | 4557 | 4890 | 29061.6 | 1035.35 | 0.0553369 | 0.573607 | 1(Win) | true |
| simdjson (ondemand) | 2864.04 | 0.188795 | 154.806ms | 4557 | 4890 | 40132 | 1517.4 | 0.0446834 | 0.849334 | 2(Loss) | true |
| simdjson (reflection) | 2817.22 | 0.104625 | 155.961ms | 4557 | 160 | 416.778 | 1542.62 | 0.0287743 | 0.863615 | 3(Loss) | true |
| Jsonifier (two-stage) | 2767.95 | 0.292737 | 159.846ms | 4557 | 80 | 1689.99 | 1570.08 | 0.0477912 | 0.879337 | 4(Loss) | true |
| Glaze | 2397.81 | 0.071145 | 186.087ms | 4557 | 160 | 266.035 | 1812.44 | 0.103 | 1.01742 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5565.47 | 0.23403 | 90.097ms | 4557 | 30 | 100.189 | 780.867 | 0.299709 | 0.429983 | 1(Win) | true |
| Jsonifier (two-stage) | 3436.3 | 0.489433 | 138.332ms | 4557 | 40 | 1532.57 | 1264.7 | 0.380983 | 0.706024 | 2(Loss) | true |
| simdjson (reflection) | 3208.78 | 0.1778 | 153.997ms | 4557 | 80 | 463.908 | 1354.38 | 0.0609508 | 0.756169 | 3(Loss) | true |
| simdjson (ondemand) | 3158.24 | 0.0834405 | 152.523ms | 4557 | 80 | 105.466 | 1376.05 | 0.0909223 | 0.768801 | 4(Loss) | true |
| Glaze | 2833.83 | 0.0783769 | 164.757ms | 4557 | 40 | 57.7891 | 1533.58 | 0.0179352 | 0.858213 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21559.4 | 0.059173 | 23.4635ms | 4743 | 1280 | 19.7284 | 209.805 | 0.203272 | 0.100739 | 1(Win) | true |
| simdjson (reflection) | 17633.4 | 0.136879 | 28.0891ms | 4743 | 4890 | 602.863 | 256.518 | 0.0377176 | 0.126332 | 2(Loss) | true |
| Glaze | 6939.14 | 0.167998 | 67.7726ms | 4743 | 160 | 191.877 | 651.85 | 0.516577 | 0.342821 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23929.5 | 0.161536 | 21.6855ms | 4743 | 160 | 14.9176 | 189.025 | 0.0726888 | 0.0883816 | 1(Win) | true |
| simdjson (reflection) | 21959.5 | 0.114304 | 23.1893ms | 4743 | 640 | 35.4786 | 205.983 | 0.0932157 | 0.0988519 | 2(Loss) | true |
| Glaze | 9275.31 | 0.0704086 | 51.5126ms | 4743 | 320 | 37.7269 | 487.669 | 0.026921 | 0.252699 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3932.71 | 0.150858 | 129.612ms | 5312 | 40 | 151.054 | 1288.15 | 0.0349216 | 0.61634 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 3220.34 | 0.164596 | 160.3ms | 5312 | 80 | 536.344 | 1573.1 | 0.111122 | 0.754982 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3205.98 | 0.24834 | 160.723ms | 5312 | 2560 | 39421.3 | 1580.15 | 0.0326173 | 0.75955 | 2(Tie) | true |
| Jsonifier (two-stage) | 2891.74 | 0.111148 | 179.313ms | 5312 | 160 | 606.627 | 1751.86 | 0.119373 | 0.843163 | 4(Loss) | true |
| Glaze | 2457.01 | 0.0815259 | 213.252ms | 5312 | 40 | 113.02 | 2061.82 | 0.198843 | 0.995284 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5184.96 | 0.0623368 | 111.012ms | 5312 | 320 | 118.704 | 977.041 | 0.0687191 | 0.465181 | 1(Win) | true |
| simdjson (reflection) | 3777.81 | 0.268865 | 153.492ms | 5312 | 30 | 389.964 | 1340.97 | 0.099332 | 0.643443 | 2(Loss) | true |
| simdjson (ondemand) | 3566.04 | 0.112531 | 157.228ms | 5312 | 80 | 204.446 | 1420.6 | 0.0545247 | 0.681236 | 3(Loss) | true |
| Jsonifier (two-stage) | 3470.71 | 0.0913337 | 160.67ms | 5312 | 320 | 568.712 | 1459.62 | 0.24795 | 0.700496 | 4(Loss) | true |
| Glaze | 2874.12 | 0.0857447 | 189.663ms | 5312 | 30 | 68.5241 | 1762.6 | 0.0378086 | 0.848852 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22586.6 | 0.294635 | 27.5168ms | 5865 | 80 | 42.5884 | 247.637 | 0.166297 | 0.0988214 | 1(Win) | true |
| Glaze | 6066.26 | 0.0600368 | 95.7106ms | 5865 | 640 | 196.115 | 922.034 | 0.157849 | 0.396696 | 2(Loss) | true |
| simdjson (reflection) | 760.977 | 0.338154 | 736.651ms | 5865 | 1280 | 790739 | 7350.15 | 0.144551 | 3.24207 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24707.2 | 0.506483 | 24.8106ms | 5865 | 4890 | 6428.78 | 226.384 | 0.18551 | 0.0888492 | 1(Win) | true |
| Glaze | 7394.31 | 0.186817 | 76.7891ms | 5865 | 30 | 59.9092 | 756.433 | 0.00440645 | 0.323012 | 2(Loss) | true |
| simdjson (reflection) | 765.628 | 0.176611 | 738.784ms | 5865 | 1280 | 213082 | 7305.5 | 0.0666037 | 3.22234 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 27726.8 | 0.0891644 | 1620.02ms | 466906 | 4890 | 1.00266e+06 | 16059.4 | 0.190646 | 0.0891471 | 1(Win) | true |
| simdjson (ondemand) | 17816.4 | 0.136627 | 2516.06ms | 466906 | 1280 | 1.49245e+06 | 24992.5 | 0.00745168 | 0.138812 | 2(Loss) | true |
| Glaze | 2670.83 | 0.163947 | 8540.71ms | 466906 | 160 | 1.19535e+07 | 166718 | 0.0166626 | 0.926862 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 27858.2 | 0.11953 | 1606.47ms | 466906 | 4890 | 1.78489e+06 | 15983.7 | 0.0392827 | 0.0887297 | 1(Win) | true |
| simdjson (ondemand) | 16005.4 | 0.138859 | 2783.15ms | 466906 | 1280 | 1.91021e+06 | 27820.4 | 0.0755778 | 0.154525 | 2(Loss) | true |
| Glaze | 2685.97 | 0.121424 | 8554.06ms | 466906 | 320 | 1.29663e+07 | 165779 | 0.149188 | 0.921617 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5207.56 | 0.159556 | 6744.99ms | 699405 | 640 | 2.67298e+07 | 128084 | 0.0734091 | 0.475334 | 1(Win) | true |
| Glaze | 3449.29 | 0.0487976 | 9925.64ms | 699405 | 1280 | 1.13973e+07 | 193374 | 0.060194 | 0.717677 | 2(Loss) | true |
| simdjson (ondemand) | 2989.71 | 0.218823 | 6209.44ms | 767297 | 1280 | 3.67169e+08 | 244756 | 0.162398 | 0.827982 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5170.54 | 0.283342 | 6712.94ms | 699405 | 160 | 2.13761e+07 | 129001 | 0.150059 | 0.478741 | 1(Win) | true |
| Glaze | 3407.61 | 0.245976 | 5008.2ms | 699405 | 80 | 1.85453e+07 | 195740 | 0.12387 | 0.726471 | 2(Loss) | true |
| simdjson (ondemand) | 3032.45 | 0.0604239 | 6263.36ms | 767297 | 640 | 1.36062e+07 | 241307 | 0.0814216 | 0.816335 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5802.2 | 0.11521 | 5336.64ms | 631514 | 320 | 4.57624e+06 | 103798 | 0.055725 | 0.426603 | 1(Win) | true |
| Glaze | 2473.13 | 0.0810466 | 6267.22ms | 631514 | 160 | 6.23251e+06 | 243521 | 0.148977 | 1.00099 | 2(Loss) | true |
