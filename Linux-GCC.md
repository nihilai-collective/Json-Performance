# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.2.0 compiler).  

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
* **Sparse:** Same doc, only a few fields per record of the main arrays. Read only.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** The C++26 static reflection API (P2996). Minified serialization only, for now.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. On the Sparse tests that means skipping unwanted values straight from the bytes vs. walking the structural index.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5302.87 | 0.213977 | 19.8475ms | 905 | 160 | 19.4056 | 162.756 | 0.00384025 | 0.389517 | 1(Win) | true |
| Glaze | 3592.92 | 0.0680051 | 28.4376ms | 905 | 320 | 8.53957 | 240.216 | 0.0948767 | 0.609599 | 2(Loss) | true |
| simdjson (reflection) | 1606.28 | 0.100617 | 56.4179ms | 905 | 80 | 23.3821 | 537.312 | 0.00697869 | 1.46186 | 3(Loss) | true |
| simdjson (ondemand) | 573.497 | 0.0574295 | 158.162ms | 905 | 30 | 22.4092 | 1504.93 | 0.0464921 | 4.23753 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2540.28 | 0.0631603 | 36.8604ms | 905 | 160 | 7.36789 | 339.756 | 0.0349637 | 0.896609 | 1(Win) | true |
| simdjson (reflection) | 244.766 | 0.247008 | 355.204ms | 905 | 4890 | 370961 | 3526.13 | 0.256828 | 10.0366 | 2(Loss) | true |
| Glaze | 221.269 | 0.0886287 | 392.448ms | 905 | 30 | 358.53 | 3900.57 | 0.162106 | 11.1123 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6606.52 | 0.0393134 | 20.8428ms | 905 | 2560 | 6.75261 | 130.64 | 0.0525979 | 0.297516 | 1(Win) | true |
| simdjson (reflection) | 2472.51 | 0.0831314 | 43.2431ms | 905 | 160 | 13.4732 | 349.069 | 0.145239 | 0.923757 | 2(Loss) | true |
| Glaze | 1843.46 | 0.0842695 | 55.1396ms | 905 | 320 | 49.8103 | 468.181 | 0.0040047 | 1.26333 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1515.7 | 0.0548854 | 116.204ms | 1811 | 80 | 31.2905 | 1139.47 | 0.0898729 | 1.59446 | 1(Win) | true |
| Glaze | 1192.81 | 0.0857133 | 164.99ms | 1811 | 40 | 61.6096 | 1447.92 | 0.0856814 | 2.03611 | 2(Loss) | true |
| simdjson (ondemand) | 413.696 | 0.516877 | 425.336ms | 1811 | 320 | 149005 | 4174.82 | 0.0414517 | 5.94529 | 3(Loss) | true |
| simdjson (reflection) | 392.247 | 0.236783 | 451.992ms | 1811 | 40 | 4347.89 | 4403.1 | 0.163029 | 6.2749 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 445.367 | 0.145563 | 435.134ms | 1997 | 80 | 3099.67 | 4276.23 | 0.106516 | 5.52282 | 1(Win) | true |
| simdjson (reflection) | 309.881 | 0.229606 | 612.621ms | 1997 | 2560 | 509769 | 6145.87 | 0.187243 | 7.95349 | 2(Loss) | true |
| Glaze | 295.281 | 0.0466076 | 603.044ms | 1798 | 30 | 219.757 | 5807.03 | 0.213415 | 8.34655 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1109.61 | 0.0737058 | 180.895ms | 1997 | 80 | 128.028 | 1716.35 | 0.116662 | 2.19618 | 1(Win) | true |
| simdjson (reflection) | 691.881 | 0.0440098 | 286.146ms | 1997 | 40 | 58.7019 | 2752.62 | 0.335042 | 3.54258 | 2(Loss) | true |
| Glaze | 651.732 | 0.119708 | 271.164ms | 1798 | 30 | 297.586 | 2631 | 0.0519718 | 3.75775 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2289.9 | 0.100784 | 57.4015ms | 1313 | 80 | 24.2981 | 546.825 | 0.319008 | 1.02669 | 1(Win) | true |
| simdjson (reflection) | 1146.64 | 0.0450098 | 113.405ms | 1313 | 80 | 19.3277 | 1092.04 | 0.0125896 | 2.10537 | 2(Loss) | true |
| Glaze | 1010.44 | 0.0409174 | 125.819ms | 1313 | 160 | 41.1382 | 1239.24 | 0.0383447 | 2.38771 | 3(Loss) | true |
| simdjson (ondemand) | 343.004 | 0.163719 | 365.954ms | 1313 | 4890 | 174678 | 3650.61 | 0.248657 | 7.16106 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1591.04 | 0.0591547 | 80.7638ms | 1313 | 1280 | 277.433 | 787.018 | 0.0132043 | 1.50239 | 1(Win) | true |
| simdjson (reflection) | 366.831 | 0.0333817 | 346.168ms | 1313 | 80 | 103.873 | 3413.49 | 0.107911 | 6.69719 | 2(Loss) | true |
| Glaze | 316.926 | 0.0774662 | 403.548ms | 1313 | 30 | 281.034 | 3951 | 0.294415 | 7.759 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3402.24 | 0.0968855 | 45.5659ms | 1313 | 160 | 20.344 | 368.044 | 0.00509424 | 0.674058 | 1(Win) | true |
| simdjson (reflection) | 2458.86 | 0.112002 | 60.3393ms | 1313 | 40 | 13.0128 | 509.25 | 0.0229148 | 0.955369 | 2(Loss) | true |
| Glaze | 1749.45 | 0.0325821 | 80.3183ms | 1313 | 640 | 34.8067 | 715.752 | 0.0957428 | 1.36161 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1815.41 | 0.0506217 | 226.427ms | 4215 | 320 | 402.039 | 2214.23 | 0.277529 | 1.347 | 1(Win) | true |
| Glaze | 1190.23 | 0.243059 | 344.155ms | 4215 | 2560 | 172502 | 3377.27 | 0.0858493 | 2.06343 | 2(Loss) | true |
| simdjson (reflection) | 1112.32 | 0.175397 | 364.624ms | 4215 | 30 | 1205.32 | 3613.83 | 0.120054 | 2.20971 | 3(Loss) | true |
| simdjson (ondemand) | 762.097 | 0.260812 | 537.147ms | 4215 | 2560 | 484474 | 5274.57 | 0.0862335 | 3.23212 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3086.57 | 0.10723 | 131.56ms | 4215 | 30 | 58.5057 | 1302.33 | 0.0920575 | 0.785235 | 1(Win) | true |
| Glaze | 1610.13 | 0.0758511 | 253.168ms | 4215 | 40 | 143.435 | 2496.53 | 0.286214 | 1.5208 | 2(Loss) | true |
| simdjson (reflection) | 1344.62 | 0.11469 | 308.771ms | 4215 | 30 | 352.672 | 2989.5 | 0.201106 | 1.8244 | 3(Loss) | true |
| simdjson (ondemand) | 867.808 | 0.186334 | 467.192ms | 4215 | 4890 | 364284 | 4632.06 | 0.0682486 | 2.83606 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2631.41 | 0.0758234 | 141.242ms | 4215 | 30 | 40.2483 | 1527.6 | 0.176436 | 0.923416 | 1(Win) | true |
| simdjson (reflection) | 1320.42 | 0.349083 | 302.289ms | 4215 | 2560 | 289112 | 3044.28 | 0.285121 | 1.85821 | 2(Loss) | true |
| Glaze | 1042.16 | 0.129205 | 392.73ms | 4215 | 30 | 745.085 | 3857.13 | 0.165651 | 2.35901 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7405.22 | 0.313363 | 61.1776ms | 4215 | 40 | 115.738 | 542.825 | 0.61184 | 0.318102 | 1(Win) | true |
| simdjson (reflection) | 4362.64 | 0.116775 | 98.3474ms | 4215 | 30 | 34.731 | 921.4 | 0.718339 | 0.551048 | 2(Loss) | true |
| Glaze | 3649.5 | 0.0815908 | 118.929ms | 4215 | 40 | 32.3051 | 1101.45 | 0.0105932 | 0.660789 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1657.62 | 0.911793 | 74.7221ms | 1213 | 4890 | 197995 | 697.873 | 0.982447 | 1.42796 | 1(Win) | true |
| simdjson (reflection) | 1281.02 | 0.12148 | 93.916ms | 1213 | 30 | 36.1023 | 903.033 | 0.110615 | 1.87543 | 2(Loss) | true |
| Glaze | 1053.11 | 0.0761788 | 113.251ms | 1213 | 160 | 112.036 | 1098.46 | 0.0375666 | 2.27223 | 3(Loss) | true |
| simdjson (ondemand) | 328.891 | 0.034083 | 360.201ms | 1213 | 30 | 43.1138 | 3517.3 | 0.0946799 | 7.47192 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1728.51 | 0.105487 | 70.3466ms | 1213 | 40 | 19.9359 | 669.25 | 0.260805 | 1.37288 | 1(Win) | true |
| simdjson (reflection) | 319.5 | 0.318494 | 365.494ms | 1213 | 640 | 85106.8 | 3620.68 | 0.118298 | 7.69052 | 2(Loss) | true |
| Glaze | 292.809 | 0.0847482 | 400.362ms | 1213 | 40 | 448.41 | 3950.72 | 0.221334 | 8.39689 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3844.21 | 0.0709487 | 38.0662ms | 1213 | 320 | 14.5864 | 300.922 | 0.0114245 | 0.584901 | 1(Win) | true |
| simdjson (reflection) | 2421.17 | 0.0808137 | 55.8632ms | 1213 | 160 | 23.8539 | 477.788 | 0.0418421 | 0.964994 | 2(Loss) | true |
| Glaze | 1776.36 | 0.150523 | 75.2808ms | 1213 | 40 | 38.4353 | 651.225 | 0.0396846 | 1.34103 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1780.78 | 0.0528209 | 5162.47ms | 94653 | 4890 | 3.50567e+06 | 50690.3 | 0.412053 | 1.38954 | 1(Win) | true |
| Jsonifier (two-stage) | 1567.29 | 0.417716 | 5618.33ms | 94653 | 40 | 2.31522e+06 | 57595 | 0.25494 | 1.57896 | 2(Loss) | true |
| Glaze | 1485.28 | 0.139131 | 6091.63ms | 94653 | 4890 | 3.49634e+07 | 60775.4 | 0.0926671 | 1.66615 | 3(Loss) | true |
| simdjson (ondemand) | 1331.11 | 0.0495071 | 6767.76ms | 94653 | 4890 | 5.51167e+06 | 67814.1 | 0.224217 | 1.8592 | 4(Loss) | true |
| simdjson (reflection) | 1178.51 | 0.111759 | 7801ms | 94653 | 640 | 4.68975e+06 | 76595.1 | 0.171412 | 2.10005 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2598.1 | 0.169281 | 4699.14ms | 94653 | 640 | 2.21387e+06 | 34743.9 | 0.424005 | 0.952188 | 1(Win) | true |
| Jsonifier (two-stage) | 2339.9 | 0.24104 | 5203.19ms | 94653 | 80 | 691738 | 38577.8 | 0.327191 | 1.05732 | 2(Loss) | true |
| Glaze | 2016.67 | 0.0806014 | 5696.93ms | 94653 | 2560 | 3.33214e+06 | 44761 | 0.495349 | 1.22692 | 3(Loss) | true |
| simdjson (ondemand) | 1859.92 | 0.173559 | 6191.35ms | 94653 | 320 | 2.27053e+06 | 48533.4 | 0.0197068 | 1.33039 | 4(Loss) | true |
| simdjson (reflection) | 1763.16 | 0.180984 | 6492.68ms | 94653 | 640 | 5.49474e+06 | 51196.8 | 0.0811469 | 1.40344 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24948.1 | 0.454263 | 367.243ms | 94653 | 640 | 172898 | 3618.24 | 0.0348617 | 0.0984716 | 1(Win) | true |
| simdjson (reflection) | 16507.6 | 0.256582 | 556.331ms | 94653 | 30 | 5905.72 | 5468.27 | 0.0128028 | 0.149174 | 2(Loss) | true |
| Glaze | 5976.41 | 0.106181 | 1515.93ms | 94653 | 4890 | 1.25775e+06 | 15104.1 | 0.0388587 | 0.413503 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25134 | 0.287841 | 362.835ms | 94653 | 1280 | 136792 | 3591.47 | 0.0325312 | 0.0977378 | 1(Win) | true |
| simdjson (reflection) | 16310.8 | 0.174343 | 557.555ms | 94653 | 4890 | 455236 | 5534.26 | 0.132666 | 0.151053 | 2(Loss) | true |
| Glaze | 6605.54 | 0.214509 | 1357.32ms | 94653 | 1280 | 1.0999e+06 | 13665.5 | 0.420523 | 0.374021 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2089.46 | 0.0761982 | 5734.67ms | 124597 | 4890 | 9.18217e+06 | 56868.7 | 0.314722 | 1.18434 | 1(Win) | true |
| Jsonifier (two-stage) | 1770.31 | 0.075706 | 6715.52ms | 124597 | 2560 | 6.61026e+06 | 67121.1 | 0.19184 | 1.39793 | 2(Loss) | true |
| simdjson (reflection) | 1676.83 | 0.321825 | 6968.98ms | 124597 | 80 | 4.16068e+06 | 70862.7 | 0.144838 | 1.47588 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 1663.7 | 0.200922 | 7176.27ms | 124597 | 320 | 6.5898e+06 | 71422.3 | 0.443368 | 1.48756 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1662.89 | 0.38078 | 7434.78ms | 124597 | 160 | 1.18457e+07 | 71457 | 0.0161924 | 1.48828 | 4(Tie) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2946.67 | 0.0967472 | 5358.35ms | 124597 | 1280 | 1.94823e+06 | 40325.2 | 0.487936 | 0.839637 | 1(Win) | true |
| Jsonifier (two-stage) | 2361.58 | 0.137013 | 6304.14ms | 124597 | 1280 | 6.08338e+06 | 50315.9 | 0.120326 | 1.04778 | 2(Loss) | true |
| simdjson (ondemand) | 2243.59 | 0.0682705 | 6643.16ms | 124597 | 4890 | 6.39297e+06 | 52962 | 0.182805 | 1.10289 | 3(Loss) | true |
| simdjson (reflection) | 2176.57 | 0.21839 | 6583.33ms | 124597 | 320 | 4.54867e+06 | 54592.7 | 0.715178 | 1.13689 | 4(Loss) | true |
| Glaze | 2112.36 | 0.15735 | 6755.87ms | 124597 | 640 | 5.01411e+06 | 56252.2 | 0.157302 | 1.17148 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23534.1 | 0.094849 | 560.638ms | 136037 | 30 | 820.171 | 5512.63 | 0.0841201 | 0.104697 | 1(Win) | true |
| Glaze | 5945.64 | 0.112305 | 2208.26ms | 136076 | 2560 | 1.53816e+06 | 21826.5 | 0.326017 | 0.415901 | 2(Loss) | true |
| simdjson (reflection) | 570.482 | 0.235738 | 5690.91ms | 136037 | 80 | 2.29921e+07 | 227413 | 0.286356 | 4.33879 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23276 | 0.191532 | 571.175ms | 136037 | 2560 | 291757 | 5573.77 | 0.0719582 | 0.105846 | 1(Win) | true |
| Glaze | 6398.11 | 0.223068 | 2090.25ms | 136076 | 640 | 1.31013e+06 | 20282.9 | 0.477348 | 0.386441 | 2(Loss) | true |
| simdjson (reflection) | 579.081 | 0.218778 | 5687.88ms | 136037 | 160 | 3.8438e+07 | 224036 | 0.753609 | 4.27463 | 3(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2610.94 | 0.0595841 | 3512.33ms | 94653 | 4890 | 2.07513e+06 | 34573.1 | 0.224667 | 0.947478 | 1(Win) | true |
| Jsonifier | 2311.23 | 0.19752 | 3929.77ms | 94653 | 320 | 1.90438e+06 | 39056.3 | 0.0496871 | 1.07045 | 2(Loss) | true |
| Glaze | 2157.12 | 0.0880901 | 4235.89ms | 94653 | 4890 | 6.64481e+06 | 41846.6 | 0.00510394 | 1.14697 | 3(Loss) | true |
| simdjson (ondemand) | 2009.47 | 0.1027 | 4576.47ms | 94653 | 2560 | 5.44859e+06 | 44921.4 | 0.111182 | 1.23133 | 4(Loss) | true |
| simdjson (reflection) | 1734.53 | 0.0488504 | 5320.52ms | 94653 | 4890 | 3.16047e+06 | 52041.9 | 0.603555 | 1.42663 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3257.3 | 0.159077 | 3246.78ms | 94653 | 1280 | 2.4876e+06 | 27712.6 | 0.168885 | 0.759295 | 1(Win) | true |
| Jsonifier | 2850.31 | 0.129039 | 3679.31ms | 94653 | 1280 | 2.13766e+06 | 31669.6 | 0.114933 | 0.867848 | 2(Loss) | true |
| simdjson (reflection) | 2726.27 | 0.127482 | 3856.36ms | 94653 | 1280 | 2.28055e+06 | 33110.5 | 0.165807 | 0.907281 | 3(Loss) | true |
| Glaze | 2610.97 | 0.493206 | 4040.26ms | 94653 | 80 | 2.32601e+06 | 34572.7 | 0.0402937 | 0.947493 | 4(Loss) | true |
| simdjson (ondemand) | 2534.17 | 0.153941 | 4148.92ms | 94653 | 1280 | 3.84874e+06 | 35620.4 | 0.120125 | 0.976235 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 2868.75 | 0.0791827 | 4052.57ms | 124597 | 4890 | 5.26018e+06 | 41420.5 | 0.179938 | 0.862453 | 1(Win) | true |
| Jsonifier | 2816.05 | 0.0866963 | 4407.61ms | 124597 | 2560 | 3.42592e+06 | 42195.7 | 0.0758818 | 0.878619 | 2(Loss) | true |
| Jsonifier (two-stage) | 2738.7 | 0.37234 | 4313.42ms | 124597 | 80 | 2.08783e+06 | 43387.4 | 0.0182623 | 0.90343 | 3(Loss) | true |
| simdjson (ondemand) | 2682.1 | 0.191516 | 4640.41ms | 124597 | 320 | 2.30369e+06 | 44303 | 0.524862 | 0.922545 | 4(Loss) | true |
| Glaze | 2365.13 | 0.103726 | 5030.25ms | 124597 | 4890 | 1.32797e+07 | 50240.4 | 0.118455 | 1.04623 | 5(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3413.51 | 0.331648 | 3953.39ms | 124597 | 160 | 2.13249e+06 | 34810.2 | 0.113469 | 0.724739 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3383.9 | 0.155644 | 4039.98ms | 124597 | 640 | 1.91172e+06 | 35114.8 | 0.0921801 | 0.731046 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3383.45 | 0.162955 | 3912.54ms | 124597 | 640 | 2.0961e+06 | 35119.5 | 0.0982108 | 0.731171 | 2(Tie) | true |
| simdjson (ondemand) | 3190.07 | 0.309605 | 4344.63ms | 124597 | 160 | 2.1279e+06 | 37248.4 | 0.186522 | 0.775548 | 4(Loss) | true |
| Glaze | 2875.81 | 0.262836 | 4734.12ms | 124597 | 80 | 943529 | 41318.8 | 0.0267202 | 0.860342 | 5(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1000.89 | 0.0966752 | 6843.13ms | 2251027 | 80 | 3.43961e+08 | 2.14484e+06 | 1.74748 | 2.47355 | 1(Win) | true |
| Jsonifier (two-stage) | 917.279 | 0.0773993 | 7415.17ms | 2251027 | 80 | 2.62496e+08 | 2.34034e+06 | 1.18242 | 2.69902 | 2(Loss) | true |
| Glaze | 764.231 | 0.0922126 | 8855.69ms | 2251027 | 40 | 2.68381e+08 | 2.80903e+06 | 0.0887215 | 3.23956 | 3(Loss) | true |
| simdjson (ondemand) | 745.751 | 0.729909 | 8911.45ms | 2251027 | 80 | 3.53184e+10 | 2.87864e+06 | 0.0570652 | 3.31978 | 4(Loss) | true |
| simdjson (reflection) | 710.616 | 0.138723 | 9389.22ms | 2251027 | 40 | 7.025e+08 | 3.02097e+06 | 1.17702 | 3.48399 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1173.56 | 0.0709729 | 6937.61ms | 2251027 | 160 | 2.69687e+08 | 1.82927e+06 | 0.056259 | 2.10961 | 1(Win) | true |
| Jsonifier (two-stage) | 1094.39 | 0.0764052 | 7389.44ms | 2251027 | 80 | 1.79702e+08 | 1.96159e+06 | 0.473461 | 2.2622 | 2(Loss) | true |
| simdjson (ondemand) | 937.815 | 0.129765 | 8599.36ms | 2251027 | 40 | 3.52939e+08 | 2.28909e+06 | 0.424751 | 2.63993 | 3(Loss) | true |
| Glaze | 887.02 | 0.20428 | 8642.44ms | 2251027 | 30 | 7.33279e+08 | 2.42018e+06 | 0.0305518 | 2.7911 | 4(Loss) | true |
| simdjson (reflection) | 818.899 | 0.103162 | 9414.29ms | 2251027 | 30 | 2.19412e+08 | 2.6215e+06 | 0.175608 | 3.0233 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1519.65 | 0.08405 | 8232.73ms | 2090326 | 160 | 1.94509e+08 | 1.31181e+06 | 0.0853495 | 1.62915 | 1(Win) | true |
| Glaze | 1304.67 | 0.172357 | 9839.1ms | 2090234 | 30 | 2.08049e+08 | 1.52789e+06 | 0.454952 | 1.89758 | 2(Loss) | true |
| simdjson (reflection) | 1205.21 | 0.0542224 | 5238.55ms | 2090326 | 80 | 6.43507e+07 | 1.65407e+06 | 0.337744 | 2.0542 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1552.64 | 0.0792651 | 8226.33ms | 2090326 | 80 | 8.28593e+07 | 1.28394e+06 | 0.31974 | 1.59452 | 1(Win) | true |
| Glaze | 1346.71 | 0.130007 | 9567.78ms | 2090234 | 40 | 1.48127e+08 | 1.4802e+06 | 0.314743 | 1.83836 | 2(Loss) | true |
| simdjson (reflection) | 1166.32 | 0.185847 | 5280.79ms | 2090326 | 30 | 3.02709e+08 | 1.70921e+06 | 0.588587 | 2.12269 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1981.33 | 0.149271 | 8259.49ms | 5373214 | 30 | 4.47122e+08 | 2.58629e+06 | 1.10171 | 1.24955 | 1(Win) | true |
| Jsonifier | 1937.79 | 0.109704 | 8222.12ms | 5373214 | 160 | 1.34654e+09 | 2.64441e+06 | 0.203699 | 1.27758 | 2(Loss) | true |
| simdjson (ondemand) | 1632.12 | 0.16187 | 9633.34ms | 5373214 | 30 | 7.74855e+08 | 3.13966e+06 | 1.55836 | 1.51685 | 3(Loss) | true |
| simdjson (reflection) | 1593.22 | 0.076056 | 10071.6ms | 5373214 | 80 | 4.78708e+08 | 3.2163e+06 | 0.84301 | 1.55393 | 4(Loss) | true |
| Glaze | 1486.51 | 0.142045 | 5310.24ms | 5373214 | 40 | 9.59062e+08 | 3.4472e+06 | 0.101915 | 1.66549 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 2248.22 | 0.319653 | 8275.48ms | 5373214 | 30 | 1.59247e+09 | 2.27927e+06 | 0.692527 | 1.10117 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2244.79 | 0.228346 | 8358.67ms | 5373214 | 40 | 1.08683e+09 | 2.28275e+06 | 0.564099 | 1.10291 | 1(Tie) | true |
| simdjson (ondemand) | 1955.43 | 0.123163 | 9521.32ms | 5373214 | 30 | 3.1251e+08 | 2.62055e+06 | 0.243671 | 1.26609 | 3(Loss) | true |
| simdjson (reflection) | 1818.47 | 0.188995 | 9975.78ms | 5373214 | 160 | 4.5381e+09 | 2.81791e+06 | 0.278948 | 1.36144 | 4(Loss) | true |
| Glaze | 1693.36 | 0.226127 | 5193.18ms | 5373214 | 80 | 3.746e+09 | 3.02612e+06 | 0.0697816 | 1.46202 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4231.57 | 0.0815972 | 9501.12ms | 6661989 | 320 | 4.80292e+08 | 1.50142e+06 | 0.597332 | 0.585055 | 1(Win) | true |
| Glaze | 3046.48 | 0.160368 | 6737.59ms | 6661897 | 40 | 4.47399e+08 | 2.08545e+06 | 0.410092 | 0.812642 | 2(Loss) | true |
| simdjson (reflection) | 412.232 | 0.615097 | 10918.6ms | 6661989 | 30 | 2.69609e+11 | 1.54121e+07 | 0.839143 | 6.00566 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4344.22 | 0.13985 | 9363.64ms | 6661989 | 30 | 1.25497e+08 | 1.46249e+06 | 0.538033 | 0.569885 | 1(Win) | true |
| Glaze | 3258.08 | 0.288611 | 6081.37ms | 6661897 | 160 | 5.0678e+09 | 1.95001e+06 | 0.142406 | 0.759875 | 2(Loss) | true |
| simdjson (reflection) | 405.012 | 0.300187 | 11093.7ms | 6661989 | 40 | 8.86984e+10 | 1.56869e+07 | 0.928555 | 6.11279 | 3(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 44595.3 | 0.0683665 | 4830.16ms | 2251027 | 4890 | 5.29639e+06 | 48138.4 | 0.0657063 | 0.0554799 | 1(Win) | true |
| Glaze | 19898 | 0.173825 | 5535.06ms | 2251027 | 320 | 1.12542e+07 | 107887 | 0.374996 | 0.124392 | 2(Loss) | true |
| Jsonifier (two-stage) | 13661.5 | 0.161404 | 8146.65ms | 2251027 | 160 | 1.02924e+07 | 157138 | 0.114664 | 0.181177 | 3(Loss) | true |
| simdjson (reflection) | 8641.36 | 0.276272 | 6249.7ms | 2251027 | 40 | 1.88422e+07 | 248427 | 0.191493 | 0.286459 | 4(Loss) | true |
| simdjson (ondemand) | 8479.52 | 0.155008 | 6504.89ms | 2251027 | 160 | 2.46405e+07 | 253168 | 0.080578 | 0.291926 | 5(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 44891.3 | 0.0839422 | 4837.98ms | 2251027 | 2560 | 4.12513e+06 | 47820.9 | 0.0781848 | 0.0551134 | 1(Win) | true |
| Glaze | 19834 | 0.109659 | 5487.7ms | 2251027 | 1280 | 1.80317e+07 | 108235 | 0.871996 | 0.124787 | 2(Loss) | true |
| Jsonifier (two-stage) | 13427.8 | 0.136453 | 8153.06ms | 2251027 | 2560 | 1.21832e+08 | 159873 | 0.287705 | 0.184321 | 3(Loss) | true |
| simdjson (reflection) | 8726.59 | 0.0695628 | 6286.74ms | 2251027 | 1280 | 3.74832e+07 | 246001 | 0.146959 | 0.283648 | 4(Loss) | true |
| simdjson (ondemand) | 8674.05 | 0.264108 | 6384.47ms | 2251027 | 30 | 1.28175e+07 | 247491 | 0.351968 | 0.285374 | 5(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 50604.2 | 0.323553 | 5197.51ms | 5373214 | 80 | 8.58768e+06 | 101262 | 0.066567 | 0.0489111 | 1(Win) | true |
| Glaze | 19900.7 | 0.179774 | 6404ms | 5373214 | 80 | 1.71426e+07 | 257494 | 0.256777 | 0.124394 | 2(Loss) | true |
| Jsonifier (two-stage) | 18012.7 | 0.0617612 | 7371.34ms | 5373214 | 1280 | 3.95141e+07 | 284483 | 0.0238588 | 0.13743 | 3(Loss) | true |
| simdjson (reflection) | 12562 | 0.160178 | 5232.33ms | 5373214 | 80 | 3.41544e+07 | 407920 | 1.13555 | 0.197066 | 4(Loss) | true |
| simdjson (ondemand) | 12443.7 | 0.208704 | 5278.35ms | 5373214 | 640 | 4.72732e+08 | 411800 | 0.165117 | 0.198945 | 5(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 51507 | 0.133961 | 5154.21ms | 5373214 | 640 | 1.13676e+07 | 99487.3 | 0.0128928 | 0.0480527 | 1(Win) | true |
| Glaze | 20541.7 | 0.0519574 | 6456.38ms | 5373214 | 1280 | 2.15031e+07 | 249458 | 0.0559356 | 0.120511 | 2(Loss) | true |
| Jsonifier (two-stage) | 18090 | 0.130823 | 7279.17ms | 5373214 | 640 | 8.78903e+07 | 283266 | 0.397639 | 0.13684 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 12552.3 | 0.122904 | 5241.01ms | 5373214 | 160 | 4.02784e+07 | 408236 | 0.0103612 | 0.197219 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 12537.6 | 0.15705 | 5222.3ms | 5373214 | 80 | 3.29614e+07 | 408715 | 0.534635 | 0.197447 | 4(Tie) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2302.23 | 0.180728 | 5297.71ms | 500299 | 1280 | 1.79565e+08 | 207243 | 0.0644385 | 1.0752 | 1(Win) | true |
| Jsonifier (two-stage) | 2012.63 | 0.0815425 | 6083.02ms | 500299 | 640 | 2.39156e+07 | 237064 | 0.235224 | 1.22991 | 2(Loss) | true |
| simdjson (reflection) | 1652.36 | 0.220246 | 7659.12ms | 500299 | 160 | 6.4712e+07 | 288752 | 0.235657 | 1.49812 | 3(Loss) | true |
| Glaze | 1589.95 | 0.0729998 | 7759.2ms | 500299 | 640 | 3.07126e+07 | 300087 | 0.748781 | 1.55699 | 4(Loss) | true |
| simdjson (ondemand) | 1481.5 | 0.162278 | 8351.35ms | 500299 | 160 | 4.37013e+07 | 322052 | 0.115353 | 1.67091 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2938.09 | 0.250687 | 9972.1ms | 500299 | 80 | 1.32582e+07 | 162392 | 0.1342 | 0.842476 | 1(Win) | true |
| Jsonifier (two-stage) | 2464.46 | 0.12629 | 5840.61ms | 500299 | 320 | 1.91296e+07 | 193601 | 0.323609 | 1.0044 | 2(Loss) | true |
| simdjson (reflection) | 1940.75 | 0.14787 | 7303ms | 500299 | 160 | 2.11447e+07 | 245845 | 0.0254059 | 1.27551 | 3(Loss) | true |
| Glaze | 1850.64 | 0.139379 | 7547.26ms | 500299 | 320 | 4.13201e+07 | 257815 | 0.440338 | 1.33765 | 4(Loss) | true |
| simdjson (ondemand) | 1802.44 | 0.424392 | 7785.57ms | 500299 | 30 | 3.7861e+07 | 264709 | 0.0523238 | 1.37339 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9667.83 | 0.066871 | 5000.48ms | 500299 | 4890 | 5.32582e+06 | 49351.5 | 0.0757221 | 0.255911 | 1(Win) | true |
| simdjson (reflection) | 9627.28 | 0.14583 | 4959.62ms | 500299 | 4890 | 2.5542e+07 | 49559.4 | 0.0881764 | 0.257 | 2(Loss) | true |
| Glaze | 3713.43 | 0.338384 | 6813.86ms | 500299 | 40 | 7.56116e+06 | 128486 | 0.00926736 | 0.66653 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9629.13 | 0.0931867 | 4922.58ms | 500299 | 2560 | 5.45799e+06 | 49549.9 | 0.182076 | 0.256917 | 1(Win) | true |
| simdjson (reflection) | 9483.48 | 0.225852 | 5052.28ms | 500299 | 1280 | 1.65265e+07 | 50310.9 | 0.11498 | 0.26089 | 2(Loss) | true |
| Glaze | 4048.87 | 0.281293 | 6109.42ms | 500299 | 80 | 8.79023e+06 | 117841 | 0.521669 | 0.611304 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4018.52 | 0.0984434 | 7083.26ms | 1151920 | 640 | 4.63516e+07 | 273373 | 0.405313 | 0.615998 | 1(Win) | true |
| Jsonifier | 3930.67 | 0.519665 | 7137.45ms | 1151920 | 30 | 6.32819e+07 | 279483 | 0.0475388 | 0.62977 | 2(Loss) | true |
| simdjson (reflection) | 3354.63 | 0.105972 | 8476.82ms | 1151920 | 320 | 3.85374e+07 | 327474 | 0.0185345 | 0.73792 | 3(Loss) | true |
| simdjson (ondemand) | 3123.38 | 0.1345 | 9006.32ms | 1151920 | 1280 | 2.86449e+08 | 351720 | 0.0823404 | 0.792581 | 4(Loss) | true |
| Glaze | 2486.65 | 0.0717532 | 5718.48ms | 1151920 | 320 | 3.2155e+07 | 441782 | 0.44532 | 0.995546 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4754.52 | 0.113731 | 6778.34ms | 1151920 | 320 | 2.20975e+07 | 231055 | 0.287703 | 0.520632 | 1(Win) | true |
| Jsonifier | 4692.81 | 0.101397 | 7009.23ms | 1151920 | 320 | 1.80294e+07 | 234093 | 0.224237 | 0.527493 | 2(Loss) | true |
| simdjson (reflection) | 3970.61 | 0.086775 | 7962.37ms | 1151920 | 640 | 3.68893e+07 | 276672 | 0.215256 | 0.623449 | 3(Loss) | true |
| simdjson (ondemand) | 3693.69 | 0.16507 | 8626.33ms | 1151920 | 160 | 3.85638e+07 | 297414 | 0.0285353 | 0.670205 | 4(Loss) | true |
| Glaze | 2768.3 | 0.170236 | 5544.31ms | 1151920 | 160 | 7.30203e+07 | 396835 | 0.527133 | 0.894268 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14543.2 | 0.0862556 | 9511.24ms | 1439562 | 4890 | 3.2421e+07 | 94399.8 | 0.143018 | 0.170181 | 1(Win) | true |
| Glaze | 5165.03 | 0.234628 | 6933.75ms | 1439584 | 30 | 1.16684e+07 | 265806 | 0.160598 | 0.479254 | 2(Loss) | true |
| simdjson (reflection) | 567.279 | 0.0687165 | 7538.37ms | 1439562 | 80 | 2.21249e+08 | 2.4201e+06 | 0.687748 | 4.36425 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16714.5 | 0.362838 | 8289.22ms | 1439562 | 80 | 7.10544e+06 | 82136.8 | 0.708661 | 0.148067 | 1(Win) | true |
| Glaze | 6244.71 | 0.196695 | 5702.12ms | 1439584 | 80 | 1.49598e+07 | 219849 | 0.00435507 | 0.396404 | 2(Loss) | true |
| simdjson (reflection) | 566.971 | 0.11846 | 7470.13ms | 1439562 | 160 | 1.31644e+09 | 2.42142e+06 | 0.670774 | 4.36663 | 3(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9122.86 | 0.10135 | 5239.61ms | 500299 | 1280 | 3.59627e+06 | 52299.6 | 0.203628 | 0.27124 | 1(Win) | true |
| Jsonifier (two-stage) | 7096.66 | 0.522477 | 6616.7ms | 500299 | 30 | 3.70175e+06 | 67231.9 | 0.0198358 | 0.348708 | 2(Loss) | true |
| Glaze | 6127.18 | 0.213538 | 7708.41ms | 500299 | 160 | 4.42394e+06 | 77869.8 | 0.148409 | 0.40392 | 3(Loss) | true |
| simdjson (reflection) | 5519.4 | 0.136587 | 8698.96ms | 500299 | 1280 | 1.78444e+07 | 86444.5 | 0.100625 | 0.44838 | 4(Loss) | true |
| simdjson (ondemand) | 5382.5 | 0.167298 | 8953.69ms | 500299 | 320 | 7.03753e+06 | 88643.2 | 0.180012 | 0.45979 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9286.37 | 0.107124 | 5163.52ms | 500299 | 1280 | 3.87749e+06 | 51378.8 | 0.173207 | 0.266462 | 1(Win) | true |
| Jsonifier (two-stage) | 7316.8 | 0.233779 | 6565.92ms | 500299 | 320 | 7.43669e+06 | 65209.2 | 0.132259 | 0.338217 | 2(Loss) | true |
| Glaze | 6200.37 | 0.0859227 | 7730.42ms | 500299 | 1280 | 5.59564e+06 | 76950.7 | 0.047172 | 0.399157 | 3(Loss) | true |
| simdjson (reflection) | 5461.02 | 0.387752 | 8544.33ms | 500299 | 320 | 3.67258e+07 | 87368.8 | 0.122948 | 0.453176 | 4(Loss) | true |
| simdjson (ondemand) | 5414.88 | 0.0718789 | 8778.06ms | 500299 | 2560 | 1.02689e+07 | 88113.1 | 0.0678815 | 0.456984 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21188.6 | 0.19522 | 5251.17ms | 1151920 | 320 | 3.2782e+06 | 51846.5 | 0.191665 | 0.116774 | 1(Win) | true |
| Jsonifier (two-stage) | 11745.9 | 0.255871 | 9519.94ms | 1151920 | 160 | 9.16299e+06 | 93527.1 | 0.46241 | 0.210668 | 2(Loss) | true |
| Glaze | 10328.5 | 0.0688182 | 5444.16ms | 1151920 | 2560 | 1.37156e+07 | 106361 | 0.159505 | 0.239636 | 3(Loss) | true |
| simdjson (ondemand) | 9039.89 | 0.0635444 | 6226.18ms | 1151920 | 2560 | 1.52656e+07 | 121523 | 0.244552 | 0.273762 | 4(Loss) | true |
| simdjson (reflection) | 8856.67 | 0.449805 | 6054.69ms | 1151920 | 160 | 4.9805e+07 | 124037 | 2.47884 | 0.279421 | 5(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21260.3 | 0.0576756 | 5183.77ms | 1151920 | 4890 | 4.34311e+06 | 51671.8 | 0.0182246 | 0.116378 | 1(Win) | true |
| Jsonifier (two-stage) | 11936.5 | 0.298976 | 9402.79ms | 1151920 | 160 | 1.21138e+07 | 92033.4 | 0.181806 | 0.207308 | 2(Loss) | true |
| Glaze | 10430.2 | 0.202709 | 5531.01ms | 1151920 | 160 | 7.29341e+06 | 105325 | 0.24072 | 0.237306 | 3(Loss) | true |
| simdjson (reflection) | 9353.68 | 0.156133 | 5894.09ms | 1151920 | 320 | 1.07602e+07 | 117446 | 0.000710425 | 0.264576 | 4(Loss) | true |
| simdjson (ondemand) | 9203.53 | 0.187749 | 6143.61ms | 1151920 | 160 | 8.03545e+06 | 119363 | 0.230929 | 0.268909 | 5(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2472.05 | 0.370316 | 2196.41ms | 56369 | 320 | 2.07522e+06 | 21746.2 | 0.0790604 | 1.00028 | 1(Win) | true |
| Jsonifier (two-stage) | 2176.06 | 0.297427 | 2516.41ms | 56369 | 160 | 863814 | 24704.2 | 0.174414 | 1.13649 | 2(Loss) | true |
| Glaze | 1677.2 | 0.208046 | 3323.88ms | 56369 | 320 | 1.42292e+06 | 32052 | 0.0475856 | 1.47496 | 3(Loss) | true |
| simdjson (reflection) | 1638.55 | 0.118829 | 3276.95ms | 56369 | 1280 | 1.94543e+06 | 32808 | 0.0094123 | 1.50969 | 4(Loss) | true |
| simdjson (ondemand) | 1465.69 | 0.119258 | 3670.91ms | 56369 | 1280 | 2.44893e+06 | 36677.3 | 0.035668 | 1.68791 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3321.57 | 0.115582 | 1971.19ms | 56369 | 2560 | 895800 | 16184.4 | 0.291494 | 0.744091 | 1(Win) | true |
| Jsonifier (two-stage) | 2743.1 | 0.424781 | 2272.26ms | 56369 | 320 | 2.21757e+06 | 19597.4 | 0.102414 | 0.901229 | 2(Loss) | true |
| Glaze | 1979.08 | 0.206984 | 3041.45ms | 56369 | 640 | 2.02306e+06 | 27163 | 0.117393 | 1.24975 | 3(Loss) | true |
| simdjson (reflection) | 1891.23 | 0.0703528 | 3195.71ms | 56369 | 4890 | 1.95553e+06 | 28424.8 | 0.0733557 | 1.30783 | 4(Loss) | true |
| simdjson (ondemand) | 1843.18 | 0.41717 | 3308.41ms | 56369 | 80 | 1.1843e+06 | 29165.7 | 0.0946277 | 1.34197 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16459.8 | 0.232164 | 331.701ms | 56369 | 2560 | 147183 | 3265.99 | 0.211906 | 0.149186 | 1(Win) | true |
| simdjson (reflection) | 13972.7 | 0.0636564 | 389.439ms | 56369 | 40 | 239.917 | 3847.32 | 0.188146 | 0.175963 | 2(Loss) | true |
| Glaze | 5395.56 | 0.179163 | 992.433ms | 56369 | 1280 | 407865 | 9963.32 | 0.535933 | 0.457599 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16733.3 | 0.0374638 | 324.709ms | 56369 | 80 | 115.886 | 3212.61 | 0.0930794 | 0.146732 | 1(Win) | true |
| simdjson (reflection) | 14460.4 | 0.0462801 | 381.192ms | 56369 | 40 | 118.404 | 3717.57 | 0.0262337 | 0.169945 | 2(Loss) | true |
| Glaze | 6038.29 | 0.176055 | 925.546ms | 56369 | 30 | 7370.1 | 8902.8 | 0.0366791 | 0.408755 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2933.75 | 0.178599 | 2786.06ms | 83958 | 640 | 1.5206e+06 | 27292.2 | 0.435145 | 0.84306 | 1(Win) | true |
| Jsonifier (two-stage) | 2746.04 | 0.0766991 | 2961.78ms | 83958 | 4890 | 2.44568e+06 | 29157.8 | 0.194219 | 0.900699 | 2(Loss) | true |
| simdjson (reflection) | 2337.58 | 0.095484 | 3504.48ms | 83958 | 2560 | 2.73838e+06 | 34252.8 | 0.280128 | 1.05828 | 3(Loss) | true |
| simdjson (ondemand) | 2136.93 | 0.0680896 | 3801.57ms | 83958 | 4890 | 3.18285e+06 | 37469 | 0.078862 | 1.15764 | 4(Loss) | true |
| Glaze | 1882.41 | 0.0787354 | 4297.08ms | 83958 | 2560 | 2.87128e+06 | 42535.1 | 0.265766 | 1.31437 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3537.55 | 0.507428 | 2554.11ms | 83958 | 160 | 2.11052e+06 | 22633.9 | 0.17884 | 0.698996 | 1(Win) | true |
| Jsonifier (two-stage) | 3462.14 | 0.327601 | 2640.38ms | 83958 | 320 | 1.83685e+06 | 23126.9 | 0.174262 | 0.714234 | 2(Loss) | true |
| simdjson (reflection) | 2630.67 | 0.440025 | 3427.37ms | 83958 | 40 | 717475 | 30436.6 | 0.0775162 | 0.940246 | 3(Loss) | true |
| simdjson (ondemand) | 2480.43 | 0.155659 | 3666.06ms | 83958 | 640 | 1.61584e+06 | 32280.1 | 0.0402451 | 0.997285 | 4(Loss) | true |
| Glaze | 2132.57 | 0.491208 | 4025.35ms | 83958 | 40 | 1.36053e+06 | 37545.5 | 0.412664 | 1.16013 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16671.1 | 0.0474867 | 550.529ms | 94370 | 30 | 197.154 | 5398.47 | 0.012965 | 0.147756 | 1(Win) | true |
| Glaze | 5062.19 | 0.149982 | 1817.95ms | 94370 | 2560 | 1.82016e+06 | 17778.5 | 0.214478 | 0.488323 | 2(Loss) | true |
| simdjson (reflection) | 536.501 | 0.0515651 | 8578.86ms | 94370 | 2560 | 1.91549e+07 | 167750 | 0.0542902 | 4.6135 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17136.3 | 0.269545 | 532.982ms | 94370 | 1280 | 256512 | 5251.91 | 0.0668804 | 0.143728 | 1(Win) | true |
| Glaze | 5557.67 | 0.17205 | 1629.64ms | 94370 | 4890 | 3.79577e+06 | 16193.5 | 0.407459 | 0.444719 | 2(Loss) | true |
| simdjson (reflection) | 538.559 | 0.246649 | 8604.58ms | 94370 | 80 | 1.35909e+07 | 167109 | 0.0742131 | 4.59585 | 3(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2727.44 | 0.324207 | 1992.76ms | 56369 | 160 | 653334 | 19710 | 0.274423 | 0.906446 | 1(Win) | true |
| simdjson (reflection) | 2468.24 | 0.0731795 | 2196.82ms | 56369 | 4890 | 1.2422e+06 | 21779.7 | 0.0756829 | 1.00181 | 2(Loss) | true |
| simdjson (ondemand) | 2365.53 | 0.0965204 | 2290.64ms | 56369 | 2560 | 1.23169e+06 | 22725.4 | 0.191203 | 1.04537 | 3(Loss) | true |
| Jsonifier | 1613.96 | 0.128631 | 3330.82ms | 56369 | 2560 | 4.69928e+06 | 33308 | 0.270909 | 1.53272 | 4(Loss) | true |
| Glaze | 1193.02 | 0.131179 | 4592.15ms | 56369 | 640 | 2.23611e+06 | 45060 | 0.0448076 | 2.07401 | 5(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3345.41 | 0.195997 | 1907.89ms | 56369 | 1280 | 1.26968e+06 | 16069.1 | 0.264827 | 0.73878 | 1(Win) | true |
| simdjson (ondemand) | 2936.36 | 0.136907 | 2130.85ms | 56369 | 1280 | 804126 | 18307.6 | 0.0455235 | 0.841905 | 2(Loss) | true |
| simdjson (reflection) | 2899.96 | 0.144212 | 2163.94ms | 56369 | 1280 | 914763 | 18537.4 | 0.393932 | 0.852489 | 3(Loss) | true |
| Jsonifier | 1863.38 | 0.122542 | 3203.75ms | 56369 | 4890 | 6.11166e+06 | 28849.5 | 0.380302 | 1.32741 | 4(Loss) | true |
| Glaze | 1278.1 | 0.093544 | 4429.56ms | 56369 | 2560 | 3.96302e+06 | 42060.7 | 0.141464 | 1.93583 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3435.18 | 0.114971 | 2352.19ms | 83958 | 2560 | 1.83842e+06 | 23308.4 | 0.054233 | 0.719867 | 1(Win) | true |
| simdjson (reflection) | 3412.79 | 0.138949 | 2422.72ms | 83958 | 1280 | 1.36027e+06 | 23461.3 | 0.524644 | 0.724611 | 2(Loss) | true |
| simdjson (ondemand) | 3328.68 | 0.116626 | 2407.15ms | 83958 | 2560 | 2.0147e+06 | 24054.1 | 0.434671 | 0.74293 | 3(Loss) | true |
| Jsonifier | 2226.01 | 0.28498 | 3691.81ms | 83958 | 320 | 3.36242e+06 | 35969.6 | 0.0670285 | 1.11138 | 4(Loss) | true |
| Glaze | 1508.19 | 0.301669 | 5482.41ms | 83958 | 80 | 2.05194e+06 | 53089.2 | 0.0210539 | 1.64075 | 5(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4118.07 | 0.232249 | 2231.51ms | 83958 | 640 | 1.30505e+06 | 19443.2 | 0.505757 | 0.600311 | 1(Win) | true |
| simdjson (ondemand) | 4061.18 | 0.101101 | 2272.37ms | 83958 | 2560 | 1.01712e+06 | 19715.6 | 0.0751695 | 0.608782 | 2(Loss) | true |
| simdjson (reflection) | 3989.87 | 0.129676 | 2339.19ms | 83958 | 2560 | 1.73368e+06 | 20068 | 0.10308 | 0.619675 | 3(Loss) | true |
| Jsonifier | 2478.41 | 0.136541 | 3524.71ms | 83958 | 1280 | 2.49066e+06 | 32306.4 | 0.066781 | 0.998074 | 4(Loss) | true |
| Glaze | 1628.9 | 0.112911 | 5151.22ms | 83958 | 1280 | 3.94296e+06 | 49155.1 | 0.456764 | 1.51909 | 5(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2054.22 | 0.647899 | 2479.88ms | 53331 | 40 | 1.0293e+06 | 24759 | 0.0808778 | 1.20382 | 1(Win) | true |
| simdjson (reflection) | 1745.37 | 0.0937949 | 2990.99ms | 53331 | 4890 | 3.65301e+06 | 29140.2 | 0.156309 | 1.41714 | 2(Loss) | true |
| simdjson (ondemand) | 1601.2 | 0.19783 | 3260.94ms | 53331 | 1280 | 5.05434e+06 | 31764 | 0.000167249 | 1.5447 | 3(Loss) | true |
| Jsonifier (two-stage) | 1538.68 | 0.221872 | 3295.33ms | 53331 | 1280 | 6.88459e+06 | 33054.5 | 0.136869 | 1.60755 | 4(Loss) | true |
| Glaze | 1466.01 | 0.119318 | 3613.69ms | 53331 | 2560 | 4.38666e+06 | 34693 | 1.10276 | 1.68742 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2994.41 | 0.107192 | 2130.3ms | 53331 | 4890 | 1.62094e+06 | 16985.1 | 0.167952 | 0.825389 | 1(Win) | true |
| simdjson (reflection) | 1987.09 | 0.166016 | 3053.04ms | 53331 | 1280 | 2.3112e+06 | 25595.5 | 0.323746 | 1.24423 | 2(Loss) | true |
| Jsonifier (two-stage) | 1947.83 | 0.308729 | 3044.1ms | 53331 | 640 | 4.15906e+06 | 26111.4 | 0.171166 | 1.26964 | 3(Loss) | true |
| Glaze | 1831.58 | 0.302398 | 3315.48ms | 53331 | 640 | 4.51279e+06 | 27768.6 | 0.328802 | 1.3504 | 4(Loss) | true |
| simdjson (ondemand) | 1711.68 | 0.12137 | 3474.1ms | 53331 | 2560 | 3.32947e+06 | 29713.7 | 0.0589209 | 1.44499 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16000.6 | 0.0693354 | 359.787ms | 58581 | 80 | 468.857 | 3491.56 | 0.270278 | 0.153552 | 1(Win) | true |
| simdjson (reflection) | 11348.3 | 0.0715626 | 498.385ms | 58581 | 40 | 496.459 | 4922.95 | 0.00440096 | 0.216866 | 2(Loss) | true |
| Glaze | 6382.96 | 0.166613 | 880.106ms | 58581 | 2560 | 544413 | 8752.55 | 0.0648675 | 0.386667 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14813.2 | 0.0998979 | 384.46ms | 58581 | 40 | 567.792 | 3771.45 | 0.0763932 | 0.165847 | 1(Win) | true |
| simdjson (reflection) | 12290.6 | 0.0653614 | 461.343ms | 58581 | 30 | 264.809 | 4545.53 | 0.0454866 | 0.200314 | 2(Loss) | true |
| Glaze | 7493.13 | 0.15323 | 792.218ms | 58581 | 4890 | 638242 | 7455.79 | 0.566306 | 0.329218 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2308.85 | 0.142151 | 2728.55ms | 65103 | 1280 | 1.87036e+06 | 26891 | 0.121576 | 1.07121 | 1(Win) | true |
| simdjson (reflection) | 2251.52 | 0.207602 | 2817.32ms | 65103 | 640 | 2.09745e+06 | 27575.6 | 0.082721 | 1.09851 | 2(Loss) | true |
| simdjson (ondemand) | 1912.22 | 0.382531 | 3419.88ms | 65103 | 80 | 1.2341e+06 | 32468.6 | 0.295297 | 1.29361 | 3(Loss) | true |
| Jsonifier (two-stage) | 1782.81 | 0.401502 | 3573.35ms | 65103 | 320 | 6.25632e+06 | 34825.5 | 0.0277647 | 1.38755 | 4(Loss) | true |
| Glaze | 1586.81 | 0.139399 | 3950.19ms | 65103 | 1280 | 3.80785e+06 | 39126.8 | 0.0856483 | 1.55915 | 5(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2870.36 | 0.114047 | 2544.13ms | 65103 | 4890 | 2.97582e+06 | 21630.4 | 0.327316 | 0.86143 | 1(Win) | true |
| simdjson (reflection) | 2366.75 | 0.584335 | 3183.55ms | 65103 | 80 | 1.8798e+06 | 26233 | 0.685391 | 1.04481 | 2(Loss) | true |
| simdjson (ondemand) | 2197.39 | 0.182327 | 3420.48ms | 65103 | 320 | 849255 | 28254.9 | 0.135802 | 1.12561 | 3(Loss) | true |
| Jsonifier (two-stage) | 2126.8 | 0.16542 | 3336.8ms | 65103 | 1280 | 2.98494e+06 | 29192.8 | 0.0160839 | 1.16296 | 4(Loss) | true |
| Glaze | 1726.35 | 0.670407 | 3802.11ms | 65103 | 40 | 2.32532e+06 | 35964.4 | 0.177661 | 1.43292 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14453.7 | 0.100632 | 523.033ms | 78778 | 30 | 820.809 | 5197.87 | 0.0134689 | 0.170421 | 1(Win) | true |
| Glaze | 5155.83 | 0.0969078 | 1455.88ms | 78778 | 4890 | 975080 | 14571.6 | 0.354533 | 0.479247 | 2(Loss) | true |
| simdjson (reflection) | 694.54 | 0.167587 | 5716.78ms | 78778 | 320 | 1.05159e+07 | 108170 | 0.0692531 | 3.56327 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14628.5 | 0.0656013 | 524.8ms | 78778 | 40 | 454.038 | 5135.75 | 0.169438 | 0.168328 | 1(Win) | true |
| Glaze | 5918.38 | 0.141927 | 1308.63ms | 78778 | 2560 | 830947 | 12694.1 | 0.0613989 | 0.417383 | 2(Loss) | true |
| simdjson (reflection) | 685.892 | 0.0989334 | 5747.39ms | 78778 | 1280 | 1.50312e+07 | 109534 | 0.257811 | 3.60848 | 3(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10606.7 | 0.241577 | 482.494ms | 53331 | 2560 | 343520 | 4795.14 | 0.00215881 | 0.232092 | 1(Win) | true |
| Jsonifier | 9006.95 | 0.0167777 | 568.772ms | 53331 | 160 | 143.611 | 5646.79 | 0.1663 | 0.273558 | 2(Loss) | true |
| simdjson (reflection) | 8304.82 | 0.156356 | 621.042ms | 53331 | 4890 | 448370 | 6124.21 | 0.140801 | 0.296802 | 3(Loss) | true |
| simdjson (ondemand) | 7228.84 | 0.179082 | 708.84ms | 53331 | 4890 | 776311 | 7035.77 | 0.114524 | 0.341165 | 4(Loss) | true |
| Glaze | 6067.06 | 0.0567192 | 839.998ms | 53331 | 30 | 678.24 | 8383.03 | 0.161299 | 0.406753 | 5(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11194.9 | 0.0759712 | 475.149ms | 53331 | 30 | 357.385 | 4543.17 | 0.0352301 | 0.219885 | 1(Win) | true |
| Jsonifier | 9314.75 | 0.0375682 | 568.069ms | 53331 | 30 | 126.234 | 5460.2 | 0.227191 | 0.264494 | 2(Loss) | true |
| simdjson (reflection) | 8500.93 | 0.267645 | 619.184ms | 53331 | 640 | 164106 | 5982.92 | 0.00645023 | 0.28992 | 3(Loss) | true |
| simdjson (ondemand) | 7609.99 | 0.036077 | 697.617ms | 53331 | 40 | 232.548 | 6683.38 | 0.109978 | 0.323946 | 4(Loss) | true |
| Glaze | 6258.03 | 0.0426882 | 836.342ms | 53331 | 40 | 481.461 | 8127.23 | 0.0413391 | 0.394331 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10602.6 | 0.0540771 | 603.062ms | 65103 | 30 | 300.833 | 5855.83 | 0.228309 | 0.232417 | 1(Win) | true |
| Jsonifier | 9361.52 | 0.119603 | 668.312ms | 65103 | 4890 | 307680 | 6632.16 | 0.0777137 | 0.263349 | 2(Loss) | true |
| simdjson (reflection) | 9003.83 | 0.0455486 | 683.42ms | 65103 | 40 | 394.599 | 6895.62 | 0.174323 | 0.273865 | 3(Loss) | true |
| simdjson (ondemand) | 8240.15 | 0.0511063 | 757.627ms | 65103 | 30 | 444.838 | 7534.7 | 0.0447021 | 0.299365 | 4(Loss) | true |
| Glaze | 6124.19 | 0.0421684 | 1022.38ms | 65103 | 30 | 548.276 | 10138 | 0.0460526 | 0.403107 | 5(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10440.4 | 0.18361 | 605.416ms | 65103 | 1280 | 152606 | 5946.81 | 0.133743 | 0.235983 | 1(Win) | true |
| Jsonifier | 9659.15 | 0.0360859 | 666.788ms | 65103 | 30 | 161.407 | 6427.8 | 0.323079 | 0.255168 | 2(Loss) | true |
| simdjson (reflection) | 9434.65 | 0.0556199 | 688.832ms | 65103 | 40 | 535.885 | 6580.75 | 0.14996 | 0.261295 | 3(Loss) | true |
| simdjson (ondemand) | 8685.93 | 0.0362151 | 739.814ms | 65103 | 30 | 201.034 | 7148 | 0.0317206 | 0.283961 | 4(Loss) | true |
| Glaze | 6345.55 | 0.105008 | 998.712ms | 65103 | 4890 | 516198 | 9784.35 | 0.412254 | 0.38908 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2205.14 | 0.119353 | 507.804ms | 11812 | 30 | 1115.22 | 5108.43 | 0.0790168 | 1.11657 | 1(Win) | true |
| Jsonifier (two-stage) | 1892.7 | 0.285491 | 596.063ms | 11812 | 640 | 184777 | 5951.71 | 0.0726947 | 1.30165 | 2(Loss) | true |
| Glaze | 1683.73 | 0.182521 | 674.747ms | 11812 | 2560 | 381742 | 6690.39 | 0.0581653 | 1.46393 | 3(Loss) | true |
| simdjson (reflection) | 1475.21 | 0.0715539 | 769.918ms | 11812 | 40 | 1194.17 | 7636.07 | 0.376931 | 1.67227 | 4(Loss) | true |
| simdjson (ondemand) | 1296.44 | 0.120356 | 874.939ms | 11812 | 4890 | 534794 | 8689.04 | 0.0172999 | 1.90373 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2409.03 | 0.13509 | 504.75ms | 11812 | 30 | 1197.1 | 4676.07 | 0.0861805 | 1.0217 | 1(Win) | true |
| Jsonifier (two-stage) | 2053.4 | 0.103041 | 589.155ms | 11812 | 30 | 958.616 | 5485.93 | 0.232649 | 1.19911 | 2(Loss) | true |
| Glaze | 1826.81 | 0.124532 | 659.08ms | 11812 | 30 | 1769.07 | 6166.37 | 0.066534 | 1.34908 | 3(Loss) | true |
| simdjson (reflection) | 1587.77 | 0.0559779 | 790.434ms | 11812 | 80 | 1261.82 | 7094.74 | 0.0710538 | 1.55348 | 4(Loss) | true |
| simdjson (ondemand) | 1360.57 | 0.149976 | 909.233ms | 11812 | 2560 | 394723 | 8279.49 | 0.0777892 | 1.8137 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15106.3 | 0.167561 | 78.3374ms | 11812 | 30 | 46.8379 | 745.7 | 0.102706 | 0.15782 | 1(Win) | true |
| simdjson (reflection) | 12234 | 0.106416 | 95.6618ms | 11812 | 80 | 76.8095 | 920.775 | 0.143694 | 0.196284 | 2(Loss) | true |
| Glaze | 3824.44 | 0.0887151 | 303.417ms | 11812 | 40 | 273.128 | 2945.47 | 0.0800023 | 0.641403 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15738 | 0.128033 | 74.9895ms | 11812 | 320 | 268.743 | 715.769 | 0.0620347 | 0.151483 | 1(Win) | true |
| simdjson (reflection) | 12723.6 | 0.140595 | 93.28ms | 11812 | 40 | 61.9769 | 885.35 | 0.111191 | 0.188628 | 2(Loss) | true |
| Glaze | 4230.47 | 0.0791019 | 284.874ms | 11812 | 40 | 177.461 | 2662.78 | 0.077987 | 0.579119 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3507.78 | 0.254335 | 692.237ms | 25388 | 640 | 197236 | 6902.33 | 0.318659 | 0.703 | 1(Win) | true |
| Jsonifier (two-stage) | 3209.78 | 0.143811 | 766.733ms | 25388 | 4890 | 575440 | 7543.16 | 0.0146654 | 0.768547 | 2(Loss) | true |
| simdjson (reflection) | 2843.24 | 0.0633754 | 877.452ms | 25388 | 40 | 1165.02 | 8515.6 | 0.104405 | 0.867954 | 3(Loss) | true |
| simdjson (ondemand) | 2527.75 | 0.163415 | 1010.15ms | 25388 | 2560 | 627211 | 9578.44 | 0.0260527 | 0.976643 | 4(Loss) | true |
| Glaze | 2511.65 | 0.116039 | 990.96ms | 25388 | 4890 | 611869 | 9639.83 | 0.406386 | 0.982942 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3775.79 | 0.405159 | 681.515ms | 25388 | 320 | 215994 | 6412.4 | 0.187488 | 0.652855 | 1(Win) | true |
| Jsonifier (two-stage) | 3351.1 | 0.477393 | 814.149ms | 25388 | 320 | 380702 | 7225.07 | 0.710608 | 0.735984 | 2(Loss) | true |
| simdjson (reflection) | 2969.78 | 0.192622 | 861.787ms | 25388 | 2560 | 631335 | 8152.76 | 0.114917 | 0.830809 | 3(Loss) | true |
| Glaze | 2681.97 | 0.035059 | 994.432ms | 25388 | 30 | 300.516 | 9027.63 | 0.159395 | 0.92043 | 4(Loss) | true |
| simdjson (ondemand) | 2605.57 | 0.129701 | 966.281ms | 25388 | 4890 | 710309 | 9292.37 | 0.0079028 | 0.947321 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20934.7 | 0.0963749 | 147.345ms | 31235 | 40 | 75.2205 | 1422.9 | 0.366446 | 0.115849 | 1(Win) | true |
| Glaze | 5259.04 | 0.176437 | 571.13ms | 31235 | 2560 | 255677 | 5664.15 | 0.159707 | 0.468469 | 2(Loss) | true |
| simdjson (reflection) | 569.898 | 0.657659 | 5250.26ms | 31235 | 30 | 3.54496e+06 | 52269 | 0.233055 | 4.34212 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22648.6 | 0.0555205 | 134.222ms | 31235 | 80 | 42.6576 | 1315.22 | 0.0190045 | 0.106973 | 1(Win) | true |
| Glaze | 5737.46 | 0.17278 | 524.695ms | 31235 | 2560 | 206001 | 5191.84 | 0.269309 | 0.42926 | 2(Loss) | true |
| simdjson (reflection) | 560.789 | 0.138702 | 5288.1ms | 31235 | 4890 | 2.65435e+07 | 53118.1 | 0.157864 | 4.41258 | 3(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3584.09 | 0.0477251 | 327.061ms | 11812 | 40 | 90 | 3143 | 0.00318157 | 0.684941 | 1(Win) | true |
| simdjson (reflection) | 3100.21 | 0.362236 | 365.703ms | 11812 | 1280 | 221748 | 3633.56 | 0.0401369 | 0.79253 | 2(Loss) | true |
| simdjson (ondemand) | 2596.23 | 0.0479431 | 436.561ms | 11812 | 30 | 129.817 | 4338.9 | 0.0614973 | 0.947813 | 3(Loss) | true |
| Jsonifier | 2501.73 | 0.063968 | 457.052ms | 11812 | 40 | 331.856 | 4502.8 | 0.02962 | 0.983466 | 4(Loss) | true |
| Glaze | 2256.77 | 0.0771175 | 512.323ms | 11812 | 30 | 444.53 | 4991.57 | 0.034069 | 1.09103 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3671.71 | 0.0595092 | 321.24ms | 11812 | 30 | 100 | 3068 | 0.0325839 | 0.668337 | 1(Win) | true |
| simdjson (reflection) | 3186.33 | 0.0452317 | 371.893ms | 11812 | 40 | 102.285 | 3535.35 | 0.0946675 | 0.771163 | 2(Loss) | true |
| simdjson (ondemand) | 2762.61 | 0.0442622 | 421.469ms | 11812 | 40 | 130.297 | 4077.6 | 0.0375897 | 0.890084 | 3(Loss) | true |
| Jsonifier | 2490.01 | 0.182901 | 459.307ms | 11812 | 2560 | 175273 | 4524 | 0.0471998 | 0.988231 | 4(Loss) | true |
| Glaze | 2297.65 | 0.0593708 | 500.165ms | 11812 | 40 | 338.91 | 4902.75 | 0.318868 | 1.0719 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5753.98 | 0.0421922 | 428.529ms | 25388 | 40 | 126.079 | 4207.85 | 0.0979288 | 0.427587 | 1(Win) | true |
| simdjson (reflection) | 5511.78 | 0.260333 | 442.943ms | 25388 | 1280 | 167394 | 4392.75 | 0.0358239 | 0.446363 | 2(Loss) | true |
| simdjson (ondemand) | 4821.58 | 0.0407971 | 510.324ms | 25388 | 30 | 125.909 | 5021.57 | 0.119342 | 0.510614 | 3(Loss) | true |
| Jsonifier | 4432.25 | 0.261178 | 546.169ms | 25388 | 1280 | 260551 | 5462.66 | 0.0822019 | 0.555768 | 4(Loss) | true |
| Glaze | 3307.69 | 0.123224 | 735.949ms | 25388 | 4890 | 397841 | 7319.88 | 0.14901 | 0.745705 | 5(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5875.89 | 0.039649 | 422.572ms | 25388 | 40 | 106.767 | 4120.55 | 0.0190068 | 0.418625 | 1(Win) | true |
| simdjson (reflection) | 5704.62 | 0.0303251 | 438.299ms | 25388 | 80 | 132.525 | 4244.26 | 0.0397438 | 0.431288 | 2(Loss) | true |
| simdjson (ondemand) | 4986.61 | 0.0248745 | 507.223ms | 25388 | 80 | 116.693 | 4855.38 | 0.163468 | 0.493705 | 3(Loss) | true |
| Jsonifier | 4524.43 | 0.0634206 | 570.593ms | 25388 | 30 | 345.551 | 5351.37 | 0.218159 | 0.544345 | 4(Loss) | true |
| Glaze | 3349.77 | 0.0341475 | 730.301ms | 25388 | 30 | 182.754 | 7227.93 | 0.32526 | 0.73626 | 5(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2713.92 | 0.0735649 | 3830.73ms | 108313 | 4890 | 3.83369e+06 | 38061.3 | 0.245789 | 0.9116 | 1(Win) | true |
| Jsonifier (two-stage) | 2530.06 | 0.111311 | 4063.16ms | 108313 | 1280 | 2.64355e+06 | 40827.3 | 0.0828874 | 0.977884 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1679.18 | 0.173609 | 6186.65ms | 108313 | 640 | 7.29949e+06 | 61515.3 | 0.0613825 | 1.47375 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1677.03 | 0.185648 | 6194.14ms | 108313 | 320 | 4.1842e+06 | 61594.3 | 0.346504 | 1.47565 | 3(Tie) | true |
| simdjson (ondemand) | 1486.52 | 0.0974153 | 6999.59ms | 108313 | 1280 | 5.86519e+06 | 69487.8 | 0.0194106 | 1.66483 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2980.83 | 0.128134 | 3587.09ms | 108313 | 1280 | 2.52363e+06 | 34653.2 | 0.365826 | 0.829804 | 1(Win) | true |
| Jsonifier (two-stage) | 2853.27 | 0.255621 | 3860.95ms | 108313 | 640 | 5.48088e+06 | 36202.5 | 0.0196287 | 0.867034 | 2(Loss) | true |
| Glaze | 1769.92 | 0.0524084 | 6024.1ms | 108313 | 4890 | 4.5747e+06 | 58361.5 | 0.0162873 | 1.39817 | 3(Loss) | true |
| simdjson (reflection) | 1677.78 | 0.16637 | 6221.35ms | 108313 | 320 | 3.3573e+06 | 61566.7 | 0.0651649 | 1.47498 | 4(Loss) | true |
| simdjson (ondemand) | 1535.83 | 0.344023 | 6951.5ms | 108313 | 80 | 4.28295e+06 | 67257.2 | 0.277858 | 1.61136 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16760.8 | 0.0541543 | 624.982ms | 108313 | 30 | 334.162 | 6162.9 | 0.005409 | 0.147042 | 1(Win) | true |
| simdjson (reflection) | 16596.9 | 0.0273384 | 629.618ms | 108313 | 80 | 231.601 | 6223.76 | 0.0950891 | 0.148518 | 2(Loss) | true |
| Glaze | 2391.95 | 0.207512 | 4363.13ms | 108313 | 320 | 2.56978e+06 | 43184.6 | 0.0679468 | 1.03441 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16937.2 | 0.0285997 | 619.797ms | 108313 | 40 | 121.692 | 6098.73 | 0.0962389 | 0.145568 | 1(Win) | true |
| simdjson (reflection) | 16735.9 | 0.0315924 | 627.972ms | 108313 | 80 | 304.172 | 6172.07 | 0.0526288 | 0.147294 | 2(Loss) | true |
| Glaze | 2506.15 | 0.0758606 | 4188ms | 108313 | 2560 | 2.50277e+06 | 41216.8 | 0.323554 | 0.987229 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3810.09 | 0.279864 | 4736.24ms | 183677 | 160 | 2.64883e+06 | 45974.8 | 0.159059 | 0.649406 | 1(Win) | true |
| Jsonifier | 3640.55 | 0.139918 | 4780.33ms | 183677 | 640 | 2.9007e+06 | 48115.9 | 0.0853487 | 0.679655 | 2(Loss) | true |
| simdjson (reflection) | 2609.65 | 0.382346 | 6669.38ms | 183677 | 40 | 2.63462e+06 | 67123.2 | 0.278102 | 0.948315 | 3(Loss) | true |
| simdjson (ondemand) | 2436.26 | 0.393984 | 7308.41ms | 183677 | 30 | 2.40736e+06 | 71900.3 | 0.0885628 | 1.01586 | 4(Loss) | true |
| Glaze | 2209.35 | 0.149777 | 8281.77ms | 183677 | 320 | 4.51257e+06 | 79284.9 | 0.252244 | 1.12022 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4105.01 | 0.0706126 | 4449.66ms | 183677 | 4890 | 4.43972e+06 | 42671.8 | 0.0437577 | 0.602711 | 1(Win) | true |
| Jsonifier | 4070.97 | 0.0632568 | 4480.87ms | 183677 | 4890 | 3.62273e+06 | 43028.5 | 0.144573 | 0.607772 | 2(Loss) | true |
| simdjson (reflection) | 2630.4 | 0.0475962 | 6786.36ms | 183677 | 4890 | 4.91267e+06 | 66593.6 | 0.615681 | 0.940827 | 3(Loss) | true |
| simdjson (ondemand) | 2508.92 | 0.138764 | 7436.26ms | 183677 | 640 | 6.00718e+06 | 69818.1 | 0.322231 | 0.986413 | 4(Loss) | true |
| Glaze | 2316.24 | 0.182927 | 7887.36ms | 183677 | 320 | 6.12413e+06 | 75625.9 | 0.172813 | 1.06849 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17430.7 | 0.213587 | 1162.83ms | 213963 | 1280 | 800214 | 11706.4 | 0.699803 | 0.141637 | 1(Win) | true |
| Glaze | 3515.31 | 0.153077 | 5840.65ms | 213963 | 640 | 5.05301e+06 | 58046.3 | 0.043613 | 0.703899 | 2(Loss) | true |
| simdjson (reflection) | 501.131 | 0.139034 | 5200.84ms | 213963 | 160 | 5.12786e+07 | 407181 | 0.428769 | 4.9397 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18026.6 | 0.235381 | 1154.4ms | 213963 | 1280 | 908664 | 11319.4 | 0.0879999 | 0.137007 | 1(Win) | true |
| Glaze | 3815.23 | 0.177053 | 5452.04ms | 213963 | 320 | 2.86942e+06 | 53483.2 | 0.154174 | 0.648586 | 2(Loss) | true |
| simdjson (reflection) | 501.474 | 0.210678 | 5237.71ms | 213963 | 80 | 5.87909e+07 | 406902 | 0.18894 | 4.93649 | 3(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6304.19 | 0.250152 | 1659.92ms | 108313 | 640 | 1.0752e+06 | 16385.2 | 0.172279 | 0.392039 | 1(Win) | true |
| simdjson (reflection) | 5244.18 | 0.0343208 | 2010.74ms | 108313 | 30 | 1371.02 | 19697.1 | 0.244456 | 0.471432 | 2(Loss) | true |
| simdjson (ondemand) | 5086.41 | 0.191414 | 2031.34ms | 108313 | 1280 | 1.93417e+06 | 20308.1 | 0.0687506 | 0.486064 | 3(Loss) | true |
| Jsonifier | 4368.66 | 0.177125 | 2399.97ms | 108313 | 640 | 1.12255e+06 | 23644.6 | 0.0997051 | 0.566061 | 4(Loss) | true |
| Glaze | 2923.02 | 0.331696 | 3481.39ms | 108313 | 160 | 2.19835e+06 | 35338.5 | 0.356171 | 0.84632 | 5(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6551.53 | 0.222815 | 1602.4ms | 108313 | 640 | 789850 | 15766.6 | 0.149143 | 0.377194 | 1(Win) | true |
| simdjson (ondemand) | 5315.39 | 0.161379 | 1963.47ms | 108313 | 1280 | 1.2589e+06 | 19433.2 | 0.791845 | 0.46509 | 2(Loss) | true |
| simdjson (reflection) | 5087.76 | 0.318741 | 1998.71ms | 108313 | 160 | 670044 | 20302.7 | 0.346625 | 0.485925 | 3(Loss) | true |
| Jsonifier | 4493.57 | 0.15189 | 2348.8ms | 108313 | 1280 | 1.56043e+06 | 22987.4 | 0.229398 | 0.550293 | 4(Loss) | true |
| Glaze | 3056.04 | 0.0688393 | 3387.47ms | 108313 | 4890 | 2.64743e+06 | 33800.4 | 0.215418 | 0.809454 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8579.32 | 0.199864 | 2054.98ms | 183677 | 640 | 1.06575e+06 | 20417.5 | 0.0896482 | 0.288176 | 1(Win) | true |
| simdjson (reflection) | 7372.41 | 0.202762 | 2409.54ms | 183677 | 640 | 1.4854e+06 | 23760 | 0.0241682 | 0.335421 | 2(Loss) | true |
| simdjson (ondemand) | 7317.59 | 0.142378 | 2421.3ms | 183677 | 1280 | 1.48685e+06 | 23937.9 | 0.604308 | 0.337943 | 3(Loss) | true |
| Jsonifier | 6481.96 | 0.0975094 | 2727.15ms | 183677 | 2560 | 1.77758e+06 | 27023.9 | 0.394382 | 0.381563 | 4(Loss) | true |
| Glaze | 3852.36 | 0.341506 | 4619.77ms | 183677 | 80 | 1.92904e+06 | 45470.3 | 0.453097 | 0.642274 | 5(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8957.29 | 0.227006 | 1992.73ms | 183677 | 320 | 630637 | 19555.9 | 0.282172 | 0.276003 | 1(Win) | true |
| simdjson (ondemand) | 7630.58 | 0.112754 | 2330.49ms | 183677 | 2560 | 1.71513e+06 | 22956.1 | 0.0680038 | 0.324062 | 2(Loss) | true |
| simdjson (reflection) | 7347.97 | 0.0732407 | 2390.52ms | 183677 | 4890 | 1.4907e+06 | 23839 | 0.114958 | 0.336533 | 3(Loss) | true |
| Jsonifier | 6599.23 | 0.0661006 | 2703.32ms | 183677 | 4890 | 1.50537e+06 | 26543.7 | 0.20194 | 0.37475 | 4(Loss) | true |
| Glaze | 3918.89 | 0.0719046 | 4516.76ms | 183677 | 2560 | 2.64445e+06 | 44698.3 | 0.497042 | 0.631362 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 802.604 | 0.185535 | 6753.91ms | 1834197 | 30 | 4.90523e+08 | 2.17944e+06 | 0.384085 | 3.08464 | 1(Win) | true |
| Jsonifier (two-stage) | 727.081 | 0.114685 | 7566.05ms | 1834197 | 160 | 1.21804e+09 | 2.40582e+06 | 1.81437 | 3.40503 | 2(Loss) | true |
| simdjson (reflection) | 645.834 | 0.117227 | 8644.38ms | 1834197 | 80 | 8.06485e+08 | 2.70848e+06 | 0.76465 | 3.83342 | 3(Loss) | true |
| Glaze | 618.41 | 0.0880776 | 8875.91ms | 1834197 | 160 | 9.93094e+08 | 2.82859e+06 | 0.748984 | 4.00341 | 4(Loss) | true |
| simdjson (ondemand) | 575.433 | 0.148103 | 9477.41ms | 1834197 | 160 | 3.243e+09 | 3.03984e+06 | 1.44443 | 4.30234 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 931.472 | 0.194094 | 6630.57ms | 1834197 | 30 | 3.98565e+08 | 1.87792e+06 | 1.14992 | 2.65786 | 1(Win) | true |
| Jsonifier (two-stage) | 796.778 | 0.129582 | 7624.27ms | 1834197 | 80 | 6.47434e+08 | 2.19537e+06 | 0.0763864 | 3.10719 | 2(Loss) | true |
| simdjson (reflection) | 724.129 | 0.219777 | 8411.62ms | 1834197 | 30 | 8.45561e+08 | 2.41563e+06 | 0.926086 | 3.41894 | 3(Loss) | true |
| Glaze | 682.616 | 0.183418 | 8998.68ms | 1834197 | 30 | 6.6274e+08 | 2.56253e+06 | 1.37236 | 3.62686 | 4(Loss) | true |
| simdjson (ondemand) | 651.158 | 0.205939 | 9041.25ms | 1834197 | 30 | 9.1816e+08 | 2.68633e+06 | 0.258642 | 3.80201 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1783.95 | 0.119351 | 6560.69ms | 1922245 | 80 | 1.20335e+08 | 1.0276e+06 | 0.11767 | 1.38777 | 1(Win) | true |
| simdjson (reflection) | 1032.81 | 0.129387 | 5611.89ms | 1922245 | 160 | 8.43873e+08 | 1.77496e+06 | 0.447065 | 2.39711 | 2(Loss) | true |
| Glaze | 846.202 | 0.135859 | 6447.83ms | 1833577 | 40 | 3.15273e+08 | 2.06645e+06 | 0.227507 | 2.9257 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1735.99 | 0.195334 | 6660.51ms | 1922245 | 320 | 1.36153e+09 | 1.05599e+06 | 0.294309 | 1.42608 | 1(Win) | true |
| simdjson (reflection) | 1000.62 | 0.0610512 | 5642.22ms | 1922245 | 80 | 1.00083e+08 | 1.83207e+06 | 0.289116 | 2.47421 | 2(Loss) | true |
| Glaze | 872.635 | 0.143574 | 6287.5ms | 1833577 | 160 | 1.32436e+09 | 2.00386e+06 | 0.25926 | 2.83708 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2651.67 | 0.0792516 | 8211.12ms | 7351818 | 40 | 1.75641e+08 | 2.64408e+06 | 0.733909 | 0.933648 | 1(Win) | true |
| Jsonifier (two-stage) | 2586.47 | 0.0982589 | 8510.42ms | 7351818 | 80 | 5.67555e+08 | 2.71074e+06 | 0.172259 | 0.957193 | 2(Loss) | true |
| simdjson (reflection) | 2302.96 | 0.177732 | 9549.85ms | 7351818 | 160 | 4.68455e+09 | 3.04445e+06 | 0.0270278 | 1.07501 | 3(Loss) | true |
| simdjson (ondemand) | 2116.47 | 0.0718045 | 10346.8ms | 7351818 | 160 | 9.0529e+08 | 3.3127e+06 | 0.619717 | 1.16975 | 4(Loss) | true |
| Glaze | 1917.38 | 0.109327 | 5515.93ms | 7351818 | 40 | 6.39277e+08 | 3.65668e+06 | 0.225784 | 1.29123 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2881 | 0.0611242 | 8284.72ms | 7351818 | 160 | 3.54037e+08 | 2.43361e+06 | 0.604474 | 0.859337 | 1(Win) | true |
| Jsonifier (two-stage) | 2805.61 | 0.520029 | 8671.99ms | 7351818 | 40 | 6.75541e+09 | 2.49901e+06 | 0.0757063 | 0.882425 | 2(Loss) | true |
| simdjson (reflection) | 2517.48 | 0.18761 | 9295.94ms | 7351818 | 80 | 2.18403e+09 | 2.78502e+06 | 0.0962817 | 0.983418 | 3(Loss) | true |
| simdjson (ondemand) | 2354.05 | 0.0959978 | 10130.8ms | 7351818 | 40 | 3.26994e+08 | 2.97837e+06 | 0.476147 | 1.05169 | 4(Loss) | true |
| Glaze | 2005.42 | 0.456472 | 5539.44ms | 7351818 | 40 | 1.01874e+10 | 3.49614e+06 | 0.751563 | 1.23454 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6832.02 | 0.0772733 | 8919.21ms | 10018896 | 160 | 1.86862e+08 | 1.39853e+06 | 0.558463 | 0.362371 | 1(Win) | true |
| Glaze | 2835.13 | 0.205329 | 10220.8ms | 9930228 | 160 | 7.52652e+09 | 3.3403e+06 | 0.27235 | 0.873167 | 2(Loss) | true |
| simdjson (reflection) | 375.627 | 0.148835 | 7802.31ms | 10018896 | 30 | 4.29991e+10 | 2.54368e+07 | 1.1348 | 6.59101 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6847.01 | 0.0873751 | 8834.31ms | 10018896 | 320 | 4.75734e+08 | 1.39547e+06 | 0.344835 | 0.361573 | 1(Win) | true |
| Glaze | 3649.87 | 0.0772622 | 8299.24ms | 9930228 | 80 | 3.21504e+08 | 2.59467e+06 | 0.762234 | 0.678308 | 2(Loss) | true |
| simdjson (reflection) | 362.247 | 0.167743 | 7799.87ms | 10018896 | 30 | 5.87274e+10 | 2.63764e+07 | 1.50879 | 6.8345 | 3(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 40822.9 | 0.0981066 | 4363.77ms | 1834197 | 4890 | 8.64151e+06 | 42849.2 | 0.187744 | 0.0606047 | 1(Win) | true |
| Glaze | 19211 | 0.0841729 | 9211.85ms | 1834197 | 1280 | 7.51877e+06 | 91053.4 | 0.0522116 | 0.128817 | 2(Loss) | true |
| Jsonifier (two-stage) | 6883.81 | 0.339458 | 6452.91ms | 1834197 | 30 | 2.23217e+07 | 254107 | 0.0473515 | 0.359579 | 3(Loss) | true |
| simdjson (reflection) | 4968.25 | 0.107173 | 8961.78ms | 1834197 | 320 | 4.55626e+07 | 352081 | 0.221479 | 0.498261 | 4(Loss) | true |
| simdjson (ondemand) | 4894.71 | 0.137388 | 9153.55ms | 1834197 | 1280 | 3.08566e+08 | 357371 | 0.0270149 | 0.505747 | 5(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 40150.7 | 0.389914 | 4355.34ms | 1834197 | 160 | 4.61706e+06 | 43566.6 | 0.101773 | 0.0616152 | 1(Win) | true |
| Glaze | 19262.8 | 0.19209 | 9166.43ms | 1834197 | 320 | 9.73673e+06 | 90808.5 | 0.158136 | 0.128476 | 2(Loss) | true |
| Jsonifier (two-stage) | 6913.5 | 0.217902 | 6495ms | 1834197 | 1280 | 3.89071e+08 | 253016 | 0.44036 | 0.358037 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 4901.87 | 0.395224 | 9025.03ms | 1834197 | 40 | 7.95637e+07 | 356849 | 0.28708 | 0.505006 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4855.98 | 0.26753 | 9109.93ms | 1834197 | 320 | 2.9719e+08 | 360221 | 0.183173 | 0.509772 | 4(Tie) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 40600.4 | 0.276821 | 8952.85ms | 7351818 | 80 | 1.82817e+07 | 172689 | 0.103157 | 0.060969 | 1(Win) | true |
| Glaze | 18428.1 | 0.137133 | 9738.07ms | 7351818 | 640 | 1.74218e+08 | 380464 | 0.100111 | 0.134336 | 2(Loss) | true |
| Jsonifier (two-stage) | 15075.2 | 0.157928 | 5965.57ms | 7351818 | 80 | 4.31591e+07 | 465085 | 0.264134 | 0.164212 | 3(Loss) | true |
| simdjson (ondemand) | 11085.7 | 0.201111 | 7969.57ms | 7351818 | 40 | 6.47141e+07 | 632460 | 0.12637 | 0.223315 | 4(Loss) | true |
| simdjson (reflection) | 10894.8 | 0.268126 | 8447.05ms | 7351818 | 30 | 8.93208e+07 | 643540 | 0.506234 | 0.227221 | 5(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 40521 | 0.129987 | 8925.18ms | 7351818 | 320 | 1.61874e+07 | 173027 | 0.0397828 | 0.0610881 | 1(Win) | true |
| Glaze | 19134.9 | 0.296548 | 9505.58ms | 7351818 | 30 | 3.54199e+07 | 366411 | 0.0447294 | 0.129376 | 2(Loss) | true |
| Jsonifier (two-stage) | 15103.8 | 0.177372 | 5997.13ms | 7351818 | 640 | 4.3388e+08 | 464204 | 0.174994 | 0.163902 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 11141.7 | 0.210004 | 8151.02ms | 7351818 | 80 | 1.39712e+08 | 629282 | 0.322079 | 0.222193 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 11140.4 | 0.127586 | 8128.47ms | 7351818 | 160 | 1.03159e+08 | 629350 | 0.177647 | 0.222216 | 4(Tie) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1469.33 | 0.150576 | 5395.17ms | 650573 | 80 | 3.23409e+07 | 422256 | 0.450642 | 1.68483 | 1(Win) | true |
| Jsonifier (two-stage) | 1272.84 | 0.0750073 | 6216.72ms | 650573 | 640 | 8.55521e+07 | 487441 | 0.302692 | 1.94492 | 2(Loss) | true |
| Glaze | 1168.32 | 0.0896447 | 6857.72ms | 650573 | 320 | 7.25217e+07 | 531048 | 0.0185936 | 2.11893 | 3(Loss) | true |
| simdjson (ondemand) | 1109.1 | 0.196967 | 6996.89ms | 650573 | 30 | 3.64216e+07 | 559403 | 0.135046 | 2.23206 | 4(Loss) | true |
| simdjson (reflection) | 1086.58 | 0.0522145 | 7403.73ms | 650573 | 640 | 5.68893e+07 | 570997 | 0.213358 | 2.27836 | 5(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1593.77 | 0.238332 | 5357.49ms | 650573 | 30 | 2.58242e+07 | 389287 | 0.339033 | 1.55328 | 1(Win) | true |
| Jsonifier (two-stage) | 1400.49 | 0.211033 | 6174.19ms | 650573 | 40 | 3.49615e+07 | 443012 | 0.676258 | 1.76768 | 2(Loss) | true |
| Glaze | 1304.26 | 0.0703976 | 6540.75ms | 650573 | 640 | 7.17727e+07 | 475699 | 1.09889 | 1.89812 | 3(Loss) | true |
| simdjson (ondemand) | 1280.9 | 0.0725257 | 6627.5ms | 650573 | 320 | 3.94908e+07 | 484374 | 0.0481118 | 1.93272 | 4(Loss) | true |
| simdjson (reflection) | 1101.94 | 0.139163 | 7460.26ms | 650573 | 160 | 9.82303e+07 | 563039 | 0.060233 | 2.24658 | 5(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1669.05 | 0.137523 | 9756.9ms | 657773 | 160 | 4.27445e+07 | 375842 | 0.0469583 | 1.48325 | 1(Win) | true |
| simdjson (reflection) | 1404.54 | 0.057466 | 5614.72ms | 657773 | 640 | 4.21584e+07 | 446623 | 0.161305 | 1.76254 | 2(Loss) | true |
| Glaze | 1331.72 | 0.188219 | 5979.22ms | 642692 | 40 | 3.0017e+07 | 460247 | 0.441116 | 1.85896 | 3(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1661.07 | 0.119297 | 9694.19ms | 657773 | 1280 | 2.59805e+08 | 377650 | 0.133786 | 1.49037 | 1(Win) | true |
| simdjson (reflection) | 1438.11 | 0.279394 | 5502.03ms | 657773 | 30 | 4.45578e+07 | 436199 | 0.00819896 | 1.72145 | 2(Loss) | true |
| Glaze | 1336.91 | 0.177545 | 5804.75ms | 642692 | 80 | 5.30038e+07 | 458458 | 0.158942 | 1.85176 | 3(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1962.22 | 0.152411 | 6576.89ms | 1066167 | 40 | 2.49488e+07 | 518177 | 0.0229366 | 1.26166 | 1(Win) | true |
| Jsonifier (two-stage) | 1943.71 | 0.194183 | 6452.52ms | 1066167 | 40 | 4.12733e+07 | 523111 | 0.215622 | 1.27365 | 2(Loss) | true |
| simdjson (ondemand) | 1770.23 | 0.101263 | 7375.71ms | 1066167 | 640 | 2.16509e+08 | 574375 | 0.154173 | 1.39841 | 3(Loss) | true |
| simdjson (reflection) | 1636.01 | 0.0945293 | 7920.78ms | 1066167 | 160 | 5.52246e+07 | 621498 | 0.102831 | 1.51321 | 4(Loss) | true |
| Glaze | 1621.1 | 0.0768948 | 8035.38ms | 1066167 | 320 | 7.4435e+07 | 627215 | 0.314224 | 1.52712 | 5(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2110.33 | 0.143957 | 6476.73ms | 1066167 | 80 | 3.8486e+07 | 481809 | 0.219525 | 1.17309 | 1(Win) | true |
| Jsonifier | 2061.5 | 0.0695636 | 6626.82ms | 1066167 | 640 | 7.53403e+07 | 493221 | 0.423611 | 1.20089 | 2(Loss) | true |
| simdjson (ondemand) | 1912.34 | 0.126682 | 7134.08ms | 1066167 | 640 | 2.90354e+08 | 531692 | 0.0562343 | 1.29454 | 3(Loss) | true |
| Glaze | 1771.54 | 0.13383 | 7714.16ms | 1066167 | 80 | 4.72005e+07 | 573951 | 0.234207 | 1.39745 | 4(Loss) | true |
| simdjson (reflection) | 1741.17 | 0.150085 | 7798.54ms | 1066167 | 40 | 3.07255e+07 | 583960 | 0.187305 | 1.4218 | 5(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3040.3 | 0.195188 | 5099.21ms | 1241040 | 30 | 1.73207e+07 | 389286 | 0.386026 | 0.814272 | 1(Win) | true |
| Glaze | 2228.61 | 0.0780995 | 6668.53ms | 1225970 | 320 | 5.37202e+07 | 524621 | 0.0115296 | 1.11081 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 314.509 | 0.327051 | 5603.2ms | 1241040 | 80 | 1.21178e+10 | 3.76316e+06 | 2.83268 | 7.87155 | -(Loss) | false |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2994 | 0.293023 | 5215.14ms | 1241040 | 30 | 4.02526e+07 | 395307 | 0.304034 | 0.826848 | 1(Win) | true |
| Glaze | 2387.64 | 0.102774 | 6289.46ms | 1225970 | 160 | 4.05236e+07 | 489678 | 0.424436 | 1.03685 | 2(Loss) | true |
| simdjson (reflection) | 320.796 | 0.164983 | 5868.29ms | 1241040 | 40 | 1.48203e+09 | 3.68942e+06 | 1.27975 | 7.71707 | 3(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3380.09 | 0.221561 | 9654.17ms | 650573 | 40 | 6.61581e+06 | 183556 | 0.09605 | 0.732314 | 1(Win) | true |
| Glaze | 2761.11 | 0.243182 | 5720.03ms | 650573 | 80 | 2.38878e+07 | 224704 | 0.218786 | 0.896512 | 2(Loss) | true |
| Jsonifier (two-stage) | 2552.53 | 0.089379 | 6206.53ms | 650573 | 640 | 3.02066e+07 | 243067 | 0.436306 | 0.96976 | 3(Loss) | true |
| simdjson (ondemand) | 2169.85 | 0.229728 | 7564.53ms | 650573 | 30 | 1.29445e+07 | 285935 | 0.120791 | 1.14082 | 4(Loss) | true |
| simdjson (reflection) | 1995.37 | 0.112892 | 7840.94ms | 650573 | 320 | 3.94296e+07 | 310938 | 1.19244 | 1.24058 | 5(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3339.06 | 0.166096 | 9583.72ms | 650573 | 320 | 3.04799e+07 | 185811 | 0.0237332 | 0.741337 | 1(Win) | true |
| Glaze | 2856.99 | 0.263023 | 5440.37ms | 650573 | 80 | 2.61007e+07 | 217163 | 0.0141158 | 0.866454 | 2(Loss) | true |
| Jsonifier (two-stage) | 2558.93 | 0.233804 | 6304.87ms | 650573 | 30 | 9.64054e+06 | 242459 | 0.0578045 | 0.967346 | 3(Loss) | true |
| simdjson (ondemand) | 2144.31 | 0.127118 | 7542.81ms | 650573 | 160 | 2.16445e+07 | 289340 | 0.208275 | 1.15441 | 4(Loss) | true |
| simdjson (reflection) | 1949.12 | 0.0913118 | 8015.12ms | 650573 | 640 | 5.40693e+07 | 318316 | 0.202735 | 1.27002 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4330.02 | 0.0597116 | 6035.35ms | 1066167 | 1280 | 2.51651e+07 | 234820 | 0.315755 | 0.571694 | 1(Win) | true |
| Jsonifier (two-stage) | 3916.66 | 0.45828 | 6617.45ms | 1066167 | 30 | 4.2462e+07 | 259603 | 0.764822 | 0.632009 | 2(Loss) | true |
| Glaze | 3518.27 | 0.11183 | 7410.12ms | 1066167 | 320 | 3.34244e+07 | 288999 | 0.392985 | 0.703584 | 3(Loss) | true |
| simdjson (ondemand) | 3284.09 | 0.289807 | 8325.95ms | 1066167 | 30 | 2.41523e+07 | 309606 | 0.729486 | 0.753785 | 4(Loss) | true |
| simdjson (reflection) | 3013.4 | 0.426714 | 8561.85ms | 1066167 | 40 | 8.29221e+07 | 337418 | 0.0239778 | 0.821479 | 5(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4397.85 | 0.225164 | 5981.67ms | 1066167 | 80 | 2.16799e+07 | 231198 | 0.0785061 | 0.56288 | 1(Win) | true |
| Jsonifier (two-stage) | 3864.8 | 0.566882 | 6600.7ms | 1066167 | 30 | 6.67271e+07 | 263086 | 0.297809 | 0.640509 | 2(Loss) | true |
| Glaze | 3699.94 | 0.191321 | 7084.07ms | 1066167 | 80 | 2.21145e+07 | 274809 | 0.0912984 | 0.669075 | 3(Loss) | true |
| simdjson (ondemand) | 3429.07 | 0.211072 | 7893.97ms | 1066167 | 40 | 1.56683e+07 | 296517 | 0.141775 | 0.721878 | 4(Loss) | true |
| simdjson (reflection) | 3109.48 | 0.193741 | 8534.76ms | 1066167 | 80 | 3.21076e+07 | 326992 | 0.203375 | 0.796082 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1390.22 | 0.614011 | 8674.9ms | 8588350 | 30 | 3.92579e+10 | 5.89151e+06 | 2.92568 | 1.78083 | -(Win) | false |
| Jsonifier (two-stage) DID NOT CONVERGE | 1175.78 | 0.805011 | 5040.92ms | 8588350 | 40 | 1.25786e+11 | 6.96602e+06 | 2.939 | 2.10554 | -(Loss) | false |
| simdjson (reflection) | 1135.28 | 0.660847 | 5081.45ms | 8588350 | 30 | 6.81922e+10 | 7.21449e+06 | 0.030049 | 2.18067 | 3(Loss) | true |
| Glaze | 1094.84 | 0.29994 | 5245.36ms | 8588350 | 30 | 1.51046e+10 | 7.48101e+06 | 2.34355 | 2.26125 | 4(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1016.44 | 2.07251 | 5623.98ms | 8588350 | 40 | 1.11559e+12 | 8.05799e+06 | 9.3244 | 2.43564 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2225.02 | 0.232749 | 8340.47ms | 8588350 | 40 | 2.93622e+09 | 3.68108e+06 | 0.419669 | 1.11266 | 1(Win) | true |
| Jsonifier (two-stage) | 1853.51 | 0.216368 | 10405.5ms | 8588350 | 40 | 3.65658e+09 | 4.4189e+06 | 1.9709 | 1.33567 | 2(Loss) | true |
| simdjson (reflection) | 1669.16 | 0.200795 | 10752.1ms | 8588350 | 80 | 7.76646e+09 | 4.90696e+06 | 0.25402 | 1.48319 | 3(Loss) | true |
| simdjson (ondemand) | 1590.59 | 0.602354 | 5199.01ms | 8588350 | 40 | 3.8483e+10 | 5.14935e+06 | 2.39263 | 1.55647 | 4(Loss) | true |
| Glaze | 1543.63 | 0.0685639 | 10492.8ms | 8588350 | 80 | 1.05881e+09 | 5.306e+06 | 0.216486 | 1.60384 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8941.34 | 0.413562 | 6230.09ms | 8588566 | 80 | 1.14817e+09 | 916047 | 1.40964 | 0.276871 | 1(Win) | true |
| Glaze | 3084.56 | 0.215534 | 8240.74ms | 8588562 | 160 | 5.24088e+09 | 2.65538e+06 | 0.878575 | 0.802531 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 1863.25 | 0.308156 | 6973.36ms | 8588566 | 80 | 1.46802e+10 | 4.39592e+06 | 5.15255 | 1.32871 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8846.15 | 0.469692 | 6705.79ms | 8588566 | 30 | 5.67388e+08 | 925905 | 0.795042 | 0.279852 | 1(Win) | true |
| simdjson (reflection) | 7354.57 | 0.699671 | 7661.5ms | 8588566 | 30 | 1.82153e+09 | 1.11369e+06 | 0.310205 | 0.3366 | 2(Loss) | true |
| Glaze | 4465.95 | 0.156014 | 5526.83ms | 8588562 | 40 | 3.27493e+08 | 1.83403e+06 | 1.18629 | 0.554315 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 1515.04 | 0.447936 | 10041ms | 10377903 | 80 | 6.85005e+10 | 6.5326e+06 | 3.98886 | 1.63407 | -(Win) | false |
| simdjson (ondemand) | 1199.19 | 0.784887 | 5924.36ms | 10377903 | 30 | 1.25886e+11 | 8.25318e+06 | 1.35086 | 2.06447 | 2(Loss) | true |
| Glaze | 1175.06 | 0.440951 | 5958ms | 10377903 | 40 | 5.51748e+10 | 8.42268e+06 | 1.5461 | 2.10691 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1151.59 | 0.884629 | 5982.29ms | 10377903 | 30 | 1.73406e+11 | 8.5943e+06 | 0.5847 | 2.14977 | 4(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1134.72 | 0.655397 | 6103.28ms | 10377903 | 30 | 9.80331e+10 | 8.7221e+06 | 1.47351 | 2.18177 | 4(Tie) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2301.51 | 0.301904 | 10005.6ms | 10377903 | 80 | 1.34841e+10 | 4.30028e+06 | 0.510755 | 1.07568 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1970.58 | 0.245245 | 5163.5ms | 10377903 | 30 | 4.55149e+09 | 5.02245e+06 | 0.540122 | 1.25631 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1964.47 | 0.369362 | 5550.07ms | 10377903 | 30 | 1.03885e+10 | 5.03807e+06 | 2.36703 | 1.26024 | 2(Tie) | true |
| Jsonifier (two-stage) | 1906.34 | 0.723869 | 5699.91ms | 10377903 | 40 | 5.64933e+10 | 5.19169e+06 | 0.353734 | 1.29867 | 4(Loss) | true |
| Glaze DID NOT CONVERGE | 1658.22 | 0.293595 | 5779.31ms | 10377903 | 40 | 1.22826e+10 | 5.96852e+06 | 3.35719 | 1.49301 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3837.31 | 0.390604 | 8920.63ms | 11078530 | 80 | 9.25279e+09 | 2.75331e+06 | 2.41228 | 0.645164 | 1(Win) | true |
| Glaze | 2968.1 | 0.559279 | 5177.11ms | 11078526 | 30 | 1.18901e+10 | 3.55962e+06 | 0.103111 | 0.834042 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 196.754 | 2.22052 | 15297.3ms | 11078530 | 30 | 4.26527e+13 | 5.3698e+07 | 7.59271 | 12.583 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 7732.23 | 0.26047 | 9250.97ms | 11078530 | 80 | 1.01335e+09 | 1.3664e+06 | 4.74363 | 0.320169 | -(Win) | false |
| Glaze | 4242.84 | 0.167989 | 7860.79ms | 11078526 | 160 | 2.79982e+09 | 2.49015e+06 | 0.53771 | 0.583491 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 276.279 | 1.38668 | 11584.9ms | 11078530 | 30 | 8.43609e+12 | 3.82415e+07 | 5.43056 | 8.96108 | -(Loss) | false |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6179.54 | 0.0771471 | 8350.81ms | 8588350 | 320 | 3.34578e+08 | 1.32542e+06 | 0.0322237 | 0.400634 | 1(Win) | true |
| simdjson (ondemand) | 5466.29 | 0.121773 | 9493.34ms | 8588350 | 160 | 5.32664e+08 | 1.49836e+06 | 0.77963 | 0.45291 | 2(Loss) | true |
| simdjson (reflection) | 5393.79 | 0.117628 | 9733.1ms | 8588350 | 40 | 1.27619e+08 | 1.5185e+06 | 0.0979174 | 0.458993 | 3(Loss) | true |
| Jsonifier DID NOT CONVERGE | 5131.82 | 0.292634 | 5139.52ms | 8588350 | 40 | 8.7254e+08 | 1.59602e+06 | 2.52004 | 0.482427 | -(Loss) | false |
| Glaze | 3490.89 | 0.164987 | 7387.6ms | 8588350 | 30 | 4.49541e+08 | 2.34625e+06 | 0.333363 | 0.709186 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6770.36 | 0.127351 | 8267ms | 8588350 | 320 | 7.59542e+08 | 1.20976e+06 | 0.779815 | 0.365668 | 1(Win) | true |
| simdjson (ondemand) | 6050.79 | 0.0700169 | 9043.31ms | 8588350 | 320 | 2.87443e+08 | 1.35362e+06 | 0.230172 | 0.40916 | 2(Loss) | true |
| simdjson (reflection) | 5776.82 | 0.084923 | 9605.09ms | 8588350 | 160 | 2.31959e+08 | 1.41782e+06 | 0.10617 | 0.428556 | 3(Loss) | true |
| Jsonifier | 5505.96 | 0.154125 | 5070.98ms | 8588350 | 40 | 2.10262e+08 | 1.48757e+06 | 2.49315 | 0.449637 | 4(Loss) | true |
| Glaze | 3707.5 | 0.211861 | 7169.72ms | 8588350 | 30 | 6.57174e+08 | 2.20917e+06 | 0.15888 | 0.667767 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6709.04 | 0.175755 | 9104.82ms | 10377903 | 320 | 2.15112e+09 | 1.47519e+06 | 0.107727 | 0.369004 | 1(Win) | true |
| simdjson (ondemand) | 6415.33 | 0.117971 | 10005.8ms | 10377903 | 160 | 5.29968e+08 | 1.54273e+06 | 0.201753 | 0.385908 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 6184.02 | 0.149721 | 5089.71ms | 10377903 | 160 | 9.18681e+08 | 1.60044e+06 | 18.4065 | 0.40034 | -(Loss) | false |
| Jsonifier | 5618.85 | 0.100461 | 5585.01ms | 10377903 | 40 | 1.2525e+08 | 1.76142e+06 | 0.620582 | 0.44061 | 4(Loss) | true |
| Glaze | 3757.82 | 0.0887478 | 8237.56ms | 10377903 | 80 | 4.37071e+08 | 2.63374e+06 | 0.163737 | 0.658824 | 5(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7357.19 | 0.320931 | 9116.1ms | 10377903 | 30 | 5.59163e+08 | 1.34523e+06 | 0.677833 | 0.336494 | 1(Win) | true |
| simdjson (ondemand) | 6940.43 | 0.215141 | 9509.31ms | 10377903 | 30 | 2.82366e+08 | 1.42601e+06 | 0.219786 | 0.356712 | 2(Loss) | true |
| simdjson (reflection) | 6785.77 | 0.159443 | 10010.8ms | 10377903 | 320 | 1.73054e+09 | 1.45851e+06 | 0.817098 | 0.364835 | 3(Loss) | true |
| Jsonifier | 5867.12 | 0.123285 | 5548.7ms | 10377903 | 30 | 1.29752e+08 | 1.68688e+06 | 0.102574 | 0.421966 | 4(Loss) | true |
| Glaze | 3772 | 0.135876 | 8252.23ms | 10377903 | 40 | 5.08421e+08 | 2.62384e+06 | 1.62899 | 0.65635 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1994.03 | 0.728756 | 5769.87ms | 466906 | 40 | 1.05931e+08 | 223305 | 0.242256 | 1.24131 | 1(Win) | true |
| simdjson (reflection) | 1679.17 | 0.115106 | 6819.82ms | 466906 | 320 | 2.98135e+07 | 265177 | 0.291433 | 1.47415 | 2(Loss) | true |
| Jsonifier (two-stage) | 1661.49 | 0.339487 | 7089.07ms | 466906 | 40 | 3.31108e+07 | 267998 | 0.88156 | 1.48983 | 3(Loss) | true |
| simdjson (ondemand) | 1532.51 | 0.247243 | 7858.73ms | 466906 | 40 | 2.06425e+07 | 290554 | 0.380597 | 1.61527 | 4(Loss) | true |
| Glaze | 1486.08 | 0.100864 | 7705.6ms | 466906 | 320 | 2.92275e+07 | 299631 | 0.311619 | 1.66557 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2586.88 | 0.138167 | 5331.77ms | 466906 | 320 | 1.80995e+07 | 172129 | 1.01409 | 0.956832 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 2015.85 | 0.312821 | 6461.59ms | 466906 | 40 | 1.90982e+07 | 220888 | 0.724072 | 1.22793 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2014.42 | 0.373387 | 6504.35ms | 466906 | 30 | 2.04361e+07 | 221044 | 0.253063 | 1.22877 | 2(Tie) | true |
| Glaze | 1792.02 | 0.278774 | 7054.72ms | 466906 | 40 | 1.91928e+07 | 248477 | 0.2492 | 1.38137 | 4(Loss) | true |
| simdjson (ondemand) | 1755.98 | 0.184614 | 7269.02ms | 466906 | 40 | 8.76613e+06 | 253577 | 0.151053 | 1.40968 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16684 | 0.460634 | 2795.72ms | 475954 | 80 | 1.25641e+06 | 27206 | 0.453371 | 0.148221 | 1(Win) | true |
| simdjson (reflection) | 12238.5 | 0.114696 | 3848.26ms | 475954 | 2560 | 4.63249e+06 | 37088.3 | 0.184176 | 0.202121 | 2(Loss) | true |
| Glaze | 5842.55 | 0.0892671 | 7833.08ms | 475954 | 1280 | 6.15627e+06 | 77689.5 | 0.0243285 | 0.423547 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16697.7 | 0.169085 | 2745.86ms | 475954 | 1280 | 2.7042e+06 | 27183.7 | 0.217133 | 0.148072 | 1(Win) | true |
| simdjson (reflection) | 12166.7 | 0.411064 | 3802.28ms | 475954 | 80 | 1.88144e+06 | 37307 | 0.0785321 | 0.203299 | 2(Loss) | true |
| Glaze | 6841.07 | 0.228608 | 6542.5ms | 475954 | 320 | 7.36231e+06 | 66350 | 0.0840146 | 0.361744 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2455.71 | 0.365007 | 6508.29ms | 631514 | 40 | 3.20533e+07 | 245248 | 0.956955 | 1.00797 | 1(Win) | true |
| simdjson (reflection) | 2196.28 | 0.184921 | 7217.65ms | 631514 | 80 | 2.05708e+07 | 274217 | 0.133348 | 1.12709 | 2(Loss) | true |
| Jsonifier (two-stage) | 2112.23 | 0.423488 | 7298.11ms | 631514 | 40 | 5.83212e+07 | 285130 | 0.287372 | 1.17188 | 3(Loss) | true |
| simdjson (ondemand) | 1931.02 | 0.199053 | 8147.24ms | 631514 | 80 | 3.08332e+07 | 311886 | 0.234202 | 1.28195 | 4(Loss) | true |
| Glaze | 1732.74 | 0.257621 | 8843.5ms | 631514 | 40 | 3.20714e+07 | 347575 | 0.0532982 | 1.42865 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2847.44 | 0.0943188 | 6239.25ms | 631514 | 640 | 2.54702e+07 | 211509 | 0.100253 | 0.869338 | 1(Win) | true |
| simdjson (reflection) | 2620.92 | 0.310184 | 6842.49ms | 631514 | 30 | 1.52413e+07 | 229789 | 0.0162784 | 0.944459 | 2(Loss) | true |
| Jsonifier (two-stage) | 2515.91 | 0.172995 | 6864.76ms | 631514 | 160 | 2.74387e+07 | 239380 | 0.311342 | 0.983875 | 3(Loss) | true |
| simdjson (ondemand) | 2281.15 | 0.122447 | 7566.52ms | 631514 | 160 | 1.67214e+07 | 264015 | 0.00548767 | 1.08517 | 4(Loss) | true |
| Glaze | 2022.3 | 0.104959 | 8069.19ms | 631514 | 320 | 3.12657e+07 | 297809 | 0.0832716 | 1.22411 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7742.67 | 0.0689611 | 8917.02ms | 716365 | 4890 | 1.81053e+07 | 88235.6 | 0.355763 | 0.319634 | 1(Win) | true |
| Glaze | 4257.57 | 0.125275 | 8299.96ms | 716365 | 640 | 2.58615e+07 | 160462 | 0.378844 | 0.581333 | 2(Loss) | true |
| simdjson (reflection) | 589.368 | 0.183177 | 7464.84ms | 716365 | 30 | 1.35257e+08 | 1.15917e+06 | 0.880666 | 4.20076 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7719.69 | 0.09835 | 8938.75ms | 716365 | 1280 | 9.69679e+06 | 88498.2 | 0.210387 | 0.320584 | 1(Win) | true |
| Glaze | 4889.56 | 0.157323 | 7068.04ms | 716365 | 2560 | 1.23696e+08 | 139722 | 0.0768188 | 0.50623 | 2(Loss) | true |
| simdjson (reflection) | 588.551 | 0.0750119 | 7509.1ms | 716365 | 320 | 2.42611e+08 | 1.16078e+06 | 1.94066 | 4.20644 | 3(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10766 | 0.216916 | 4144.49ms | 466906 | 640 | 5.15127e+06 | 41359.6 | 0.324439 | 0.229787 | 1(Win) | true |
| simdjson (reflection) | 7950.78 | 0.169819 | 5662.04ms | 466906 | 640 | 5.78883e+06 | 56004.1 | 0.00748494 | 0.311227 | 2(Loss) | true |
| simdjson (ondemand) | 7421.99 | 0.0839155 | 5920.65ms | 466906 | 2560 | 6.48849e+06 | 59994.2 | 0.170882 | 0.333389 | 3(Loss) | true |
| Jsonifier | 6804.8 | 0.104569 | 6609.95ms | 466906 | 2560 | 1.19859e+07 | 65435.6 | 0.152942 | 0.363671 | 4(Loss) | true |
| Glaze | 2750.48 | 0.0879768 | 8278.23ms | 466906 | 640 | 1.29825e+07 | 161890 | 0.0529669 | 0.89998 | 5(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11025.5 | 0.156419 | 4188.94ms | 466906 | 1280 | 5.10796e+06 | 40386 | 0.0252228 | 0.224388 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 7869.66 | 0.245235 | 5812.25ms | 466906 | 160 | 3.08057e+06 | 56581.4 | 0.552185 | 0.314431 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 7835.92 | 0.234179 | 5749.46ms | 466906 | 320 | 5.66663e+06 | 56825 | 0.119539 | 0.315795 | 2(Tie) | true |
| Jsonifier | 6910.5 | 0.373043 | 6543.7ms | 466906 | 160 | 9.24439e+06 | 64434.7 | 0.300057 | 0.358111 | 4(Loss) | true |
| Glaze | 2796.63 | 0.0547757 | 8316.89ms | 466906 | 1280 | 9.73584e+06 | 159219 | 0.251182 | 0.885122 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11747.5 | 0.0950801 | 5235.27ms | 631514 | 4890 | 1.16189e+07 | 51267 | 0.209824 | 0.210613 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 8995.8 | 0.444833 | 6501.45ms | 631514 | 30 | 2.66073e+06 | 66948.9 | 0.040313 | 0.275045 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8943.48 | 0.46207 | 6916.93ms | 631514 | 640 | 6.19651e+07 | 67340.5 | 0.0831683 | 0.276664 | 2(Tie) | true |
| Jsonifier | 8366.8 | 0.63974 | 7353.38ms | 631514 | 80 | 1.69646e+07 | 71981.9 | 0.0273084 | 0.295764 | 4(Loss) | true |
| Glaze | 3244.04 | 0.0560132 | 9619.66ms | 631514 | 2560 | 2.76832e+07 | 185651 | 0.0511575 | 0.763078 | 5(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11927.5 | 0.203172 | 5199.94ms | 631514 | 640 | 6.73561e+06 | 50493.4 | 0.0494467 | 0.207402 | 1(Win) | true |
| simdjson (reflection) | 9322.49 | 0.0760519 | 6524.26ms | 631514 | 2560 | 6.17962e+06 | 64602.7 | 0.13907 | 0.265391 | 2(Loss) | true |
| simdjson (ondemand) | 9199.89 | 0.0996724 | 6727.41ms | 631514 | 2560 | 1.08991e+07 | 65463.7 | 0.136645 | 0.268963 | 3(Loss) | true |
| Jsonifier | 8438.72 | 0.0701098 | 7233.04ms | 631514 | 2560 | 6.4093e+06 | 71368.5 | 0.00517806 | 0.293272 | 4(Loss) | true |
| Glaze | 3230.28 | 0.0730121 | 9581.71ms | 631514 | 640 | 1.18592e+07 | 186442 | 0.200102 | 0.766321 | 5(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1118.79 | 0.150202 | 5881.71ms | 532959 | 80 | 3.72506e+07 | 454302 | 0.272628 | 2.21269 | 1(Win) | true |
| simdjson (reflection) | 927.965 | 0.196176 | 7009.49ms | 532959 | 160 | 1.84729e+08 | 547725 | 0.0594334 | 2.66775 | 2(Loss) | true |
| Jsonifier (two-stage) | 907.371 | 0.151909 | 7236.8ms | 532959 | 320 | 2.31705e+08 | 560156 | 0.154495 | 2.72834 | 3(Loss) | true |
| simdjson (ondemand) | 875.512 | 0.0963074 | 7465.13ms | 532959 | 640 | 2.00061e+08 | 580540 | 0.412743 | 2.82758 | 4(Loss) | true |
| Glaze | 811.472 | 0.204283 | 7997.56ms | 532959 | 320 | 5.23909e+08 | 626355 | 0.37936 | 3.05077 | 5(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1619.92 | 0.118026 | 5659.82ms | 532959 | 320 | 4.38837e+07 | 313762 | 0.147337 | 1.52812 | 1(Win) | true |
| simdjson (reflection) | 1404.9 | 0.140085 | 6106.5ms | 532959 | 320 | 8.21918e+07 | 361782 | 0.558275 | 1.76207 | 2(Loss) | true |
| simdjson (ondemand) | 1284.9 | 0.108709 | 6611.8ms | 532959 | 640 | 1.18348e+08 | 395572 | 1.04241 | 1.92662 | 3(Loss) | true |
| Jsonifier (two-stage) | 1233.69 | 0.145454 | 7003.67ms | 532959 | 320 | 1.14916e+08 | 411993 | 0.2266 | 2.0066 | 4(Loss) | true |
| Glaze | 1051.21 | 0.0932031 | 7962.14ms | 532959 | 160 | 3.24928e+07 | 483507 | 0.0269365 | 2.35496 | 5(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12618.3 | 0.768629 | 4271.67ms | 565748 | 40 | 4.32051e+06 | 42758.4 | 0.63754 | 0.196047 | 1(Win) | true |
| simdjson (reflection) | 10244.1 | 0.272076 | 5233.83ms | 565748 | 160 | 3.28551e+06 | 52668.5 | 0.439029 | 0.241522 | 2(Loss) | true |
| Glaze | 4069.5 | 0.154133 | 6707.85ms | 565748 | 640 | 2.6726e+07 | 132581 | 0.309212 | 0.608139 | 3(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12457 | 0.20029 | 4362.03ms | 565748 | 2560 | 1.92653e+07 | 43312.1 | 0.139246 | 0.19859 | 1(Win) | true |
| simdjson (reflection) | 10544.6 | 0.291323 | 5260.99ms | 565748 | 320 | 7.1103e+06 | 51167.4 | 0.286074 | 0.234639 | 2(Loss) | true |
| Glaze | 5076.8 | 0.321029 | 5320.46ms | 565748 | 40 | 4.65601e+06 | 106276 | 0.148027 | 0.487427 | 3(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1342.99 | 0.121105 | 6485.77ms | 704785 | 640 | 2.35111e+08 | 500476 | 0.372372 | 1.84331 | 1(Win) | true |
| simdjson (reflection) | 1216.64 | 0.126384 | 7056.82ms | 704785 | 640 | 3.12e+08 | 552451 | 0.106222 | 2.03477 | 2(Loss) | true |
| simdjson (ondemand) | 1126.16 | 0.102137 | 7552.55ms | 704785 | 640 | 2.37829e+08 | 596839 | 1.24792 | 2.19825 | 3(Loss) | true |
| Jsonifier (two-stage) | 1110.67 | 0.338517 | 7729.98ms | 704785 | 320 | 1.34293e+09 | 605163 | 0.056014 | 2.22893 | 4(Loss) | true |
| Glaze | 966.956 | 0.298222 | 8740.71ms | 704785 | 160 | 6.87544e+08 | 695105 | 0.152561 | 2.56024 | 5(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1930.67 | 0.423466 | 6091.26ms | 704785 | 30 | 6.52015e+07 | 348136 | 0.274977 | 1.28218 | 1(Win) | true |
| simdjson (reflection) | 1812.4 | 0.187838 | 6193.78ms | 704785 | 160 | 7.76412e+07 | 370853 | 0.291389 | 1.36589 | 2(Loss) | true |
| simdjson (ondemand) | 1663.5 | 0.22951 | 6878.37ms | 704785 | 160 | 1.37591e+08 | 404048 | 0.892772 | 1.48813 | 3(Loss) | true |
| Jsonifier (two-stage) | 1488.3 | 0.141735 | 7575.91ms | 704785 | 640 | 2.62222e+08 | 451614 | 0.115754 | 1.66333 | 4(Loss) | true |
| Glaze | 1242.39 | 0.200962 | 8461.6ms | 704785 | 160 | 1.89125e+08 | 541003 | 0.887092 | 1.99262 | 5(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5703.72 | 0.124106 | 6990.53ms | 824646 | 1280 | 3.74813e+07 | 137883 | 0.355161 | 0.433961 | 1(Win) | true |
| Glaze | 4091.95 | 0.469595 | 9829.74ms | 824646 | 80 | 6.51644e+07 | 192193 | 0.195048 | 0.604857 | 2(Loss) | true |
| simdjson (reflection) | 492.442 | 0.228022 | 5239.8ms | 824646 | 40 | 5.30445e+08 | 1.59703e+06 | 0.353859 | 5.02747 | 3(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5768.55 | 0.121638 | 7108.73ms | 824646 | 640 | 1.76004e+07 | 136333 | 0.398356 | 0.429065 | 1(Win) | true |
| Glaze | 4801.82 | 0.13526 | 8557.23ms | 824646 | 2560 | 1.25633e+08 | 163780 | 0.0200724 | 0.515456 | 2(Loss) | true |
| simdjson (reflection) | 482.828 | 0.360602 | 5107.78ms | 824646 | 40 | 1.37996e+09 | 1.62883e+06 | 1.87097 | 5.12743 | 3(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4930.52 | 0.140775 | 5442.85ms | 532959 | 640 | 1.34783e+07 | 103086 | 0.130726 | 0.501956 | 1(Win) | true |
| simdjson (reflection) | 4263.83 | 0.270003 | 6210.13ms | 532959 | 320 | 3.31494e+07 | 119205 | 0.113792 | 0.58046 | 2(Loss) | true |
| simdjson (ondemand) | 3876.51 | 0.138982 | 6724.61ms | 532959 | 640 | 2.12522e+07 | 131115 | 0.168736 | 0.63839 | 3(Loss) | true |
| Jsonifier | 3000.46 | 0.21808 | 8551.58ms | 532959 | 160 | 2.18355e+07 | 169397 | 0.0940688 | 0.824993 | 4(Loss) | true |
| Glaze | 2655.35 | 0.0971601 | 9808.49ms | 532959 | 2560 | 8.85442e+07 | 191413 | 0.216159 | 0.932225 | 5(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5785.63 | 0.324351 | 5247.92ms | 532959 | 160 | 1.29908e+07 | 87850.2 | 0.206686 | 0.427772 | 1(Win) | true |
| simdjson (reflection) | 5273.86 | 0.13702 | 5648.55ms | 532959 | 1280 | 2.23208e+07 | 96375.3 | 0.380094 | 0.469235 | 2(Loss) | true |
| simdjson (ondemand) | 4772.17 | 0.225241 | 6265.2ms | 532959 | 320 | 1.84163e+07 | 106507 | 0.0615016 | 0.518623 | 3(Loss) | true |
| Jsonifier | 3373.12 | 0.326011 | 8215.25ms | 532959 | 320 | 7.7222e+07 | 150682 | 0.607189 | 0.733843 | 4(Loss) | true |
| Glaze | 3044.9 | 0.0762719 | 9260.75ms | 532959 | 1280 | 2.07483e+07 | 166925 | 0.308402 | 0.81296 | 5(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) | 5405.35 | 0.233124 | 6528.76ms | 704785 | 160 | 1.3445e+07 | 124346 | 0.176623 | 0.457863 | 1(Win) | true |
| Jsonifier (two-stage) | 5275.34 | 0.199496 | 6538.78ms | 704785 | 320 | 2.06743e+07 | 127411 | 0.276082 | 0.469147 | 2(Loss) | true |
| simdjson (ondemand) | 4942.99 | 0.700045 | 6871.79ms | 704785 | 40 | 3.62448e+07 | 135978 | 0.0995885 | 0.500707 | 3(Loss) | true |
| Jsonifier | 3625.02 | 0.203775 | 9204.48ms | 704785 | 320 | 4.56819e+07 | 185416 | 0.303497 | 0.682862 | 4(Loss) | true |
| Glaze | 2899.05 | 0.42688 | 5894.75ms | 704785 | 40 | 3.91807e+07 | 231846 | 0.0401288 | 0.853887 | 5(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (reflection) STATISTICAL TIE | 6408.87 | 0.259728 | 6154.73ms | 704785 | 160 | 1.18716e+07 | 104876 | 0.487372 | 0.386154 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 6404.38 | 0.152844 | 6121.67ms | 704785 | 640 | 1.64678e+07 | 104949 | 1.87707 | 0.386447 | 1(Tie) | true |
| simdjson (ondemand) | 6247.99 | 0.127957 | 6279.58ms | 704785 | 640 | 1.21266e+07 | 107576 | 0.123271 | 0.396126 | 3(Loss) | true |
| Jsonifier | 4130.39 | 0.171981 | 9175.18ms | 704785 | 160 | 1.25318e+07 | 162729 | 0.16633 | 0.599304 | 4(Loss) | true |
| Glaze | 3202.86 | 0.364649 | 5546.03ms | 704785 | 40 | 2.34234e+07 | 209855 | 0.00531291 | 0.772893 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2659.75 | 0.287726 | 101.746ms | 2632 | 40 | 294.922 | 943.725 | 0.101651 | 0.905053 | 1(Win) | true |
| Jsonifier (two-stage) | 2395.51 | 0.216116 | 105.929ms | 2632 | 40 | 205.122 | 1047.83 | 0.279931 | 1.00562 | 2(Loss) | true |
| simdjson (ondemand) | 2043.97 | 0.253465 | 125.704ms | 2632 | 4890 | 47376.9 | 1228.04 | 0.117233 | 1.18455 | 3(Loss) | true |
| simdjson (reflection) | 2020.67 | 0.147047 | 129.223ms | 2632 | 30 | 100.097 | 1242.2 | 0.323642 | 1.19891 | 4(Loss) | true |
| Glaze | 1933.71 | 0.0445706 | 132.013ms | 2632 | 320 | 107.112 | 1298.06 | 0.0865926 | 1.25384 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2951.4 | 0.125496 | 94.6661ms | 2632 | 160 | 182.263 | 850.469 | 0.0801671 | 0.811434 | 1(Win) | true |
| Jsonifier (two-stage) | 2808.2 | 0.184231 | 97.9436ms | 2632 | 160 | 433.873 | 893.837 | 0.0573699 | 0.854023 | 2(Loss) | true |
| simdjson (ondemand) | 2292.2 | 0.124367 | 122.114ms | 2632 | 80 | 148.377 | 1095.05 | 0.0639649 | 1.05276 | 3(Loss) | true |
| Glaze | 2230.53 | 0.115299 | 117.342ms | 2632 | 80 | 134.678 | 1125.33 | 0.0133277 | 1.08399 | 4(Loss) | true |
| simdjson (reflection) | 2067.58 | 0.116052 | 135.068ms | 2632 | 80 | 158.797 | 1214.01 | 0.368939 | 1.16997 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13770.7 | 0.0901393 | 20.767ms | 2632 | 640 | 17.2771 | 182.277 | 0.117301 | 0.154311 | 1(Win) | true |
| simdjson (reflection) | 10501.6 | 0.0859897 | 26.4737ms | 2632 | 640 | 27.0356 | 239.019 | 0.164465 | 0.210752 | 2(Loss) | true |
| Glaze | 4412.92 | 0.226247 | 61.2467ms | 2632 | 30 | 49.6828 | 568.8 | 0.0997243 | 0.53536 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15276.7 | 0.0664983 | 18.9933ms | 2632 | 2560 | 30.5614 | 164.307 | 0.154294 | 0.135303 | 1(Win) | true |
| simdjson (reflection) | 11075.5 | 0.451015 | 25.2335ms | 2632 | 30 | 31.3437 | 226.633 | 0.0294074 | 0.196555 | 2(Loss) | true |
| Glaze | 4591.75 | 0.0276945 | 57.1998ms | 2632 | 1280 | 29.3368 | 546.648 | 0.124183 | 0.511948 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3156.9 | 0.154955 | 105.814ms | 3370 | 80 | 199.086 | 1018.05 | 0.127858 | 0.763594 | 1(Win) | true |
| Jsonifier (two-stage) | 2708.37 | 0.209898 | 121.518ms | 3370 | 80 | 496.306 | 1186.65 | 0.177283 | 0.892908 | 2(Loss) | true |
| simdjson (ondemand) | 2566.23 | 0.139762 | 129.783ms | 3370 | 40 | 122.548 | 1252.38 | 0.040606 | 0.944102 | 3(Loss) | true |
| simdjson (reflection) | 2448.26 | 0.0775758 | 134.656ms | 3370 | 160 | 165.927 | 1312.72 | 0.0861019 | 0.990265 | 4(Loss) | true |
| Glaze | 2305.7 | 0.0594919 | 141.44ms | 3370 | 80 | 55.0125 | 1393.89 | 0.02063 | 1.05365 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3443.94 | 0.178825 | 101.741ms | 3370 | 40 | 111.395 | 933.2 | 0.0963494 | 0.698004 | 1(Win) | true |
| Jsonifier (two-stage) | 3054.91 | 0.138491 | 114.52ms | 3370 | 160 | 339.646 | 1052.04 | 0.0510652 | 0.788223 | 2(Loss) | true |
| simdjson (ondemand) | 2770.59 | 0.275305 | 130.44ms | 3370 | 40 | 407.949 | 1160 | 0.0574383 | 0.872552 | 3(Loss) | true |
| Glaze | 2641.98 | 0.133296 | 133.924ms | 3370 | 30 | 78.8782 | 1216.47 | 0.0547735 | 0.915776 | 4(Loss) | true |
| simdjson (reflection) | 2519.54 | 0.0631988 | 139.495ms | 3370 | 320 | 207.962 | 1275.58 | 0.0171461 | 0.961414 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15773.2 | 0.120797 | 24.7009ms | 3643 | 160 | 11.3269 | 220.262 | 0.0340387 | 0.137545 | 1(Win) | true |
| Glaze | 4432.5 | 0.127156 | 82.7611ms | 3682 | 30 | 30.4414 | 792.2 | 0.0798823 | 0.53967 | 2(Loss) | true |
| simdjson (reflection) | 582.046 | 0.0909735 | 608.954ms | 3643 | 40 | 1179.49 | 5969 | 0.0391061 | 4.23466 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16912.4 | 0.195404 | 23.1418ms | 3643 | 160 | 25.7805 | 205.425 | 0.0729661 | 0.126932 | 1(Win) | true |
| Glaze | 4675.81 | 0.041481 | 79.3436ms | 3682 | 640 | 62.1059 | 750.978 | 0.0403803 | 0.510267 | 2(Loss) | true |
| simdjson (reflection) | 568.096 | 0.522496 | 609.827ms | 3643 | 320 | 326731 | 6115.58 | 0.20576 | 4.3385 | 3(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4464.63 | 0.0771869 | 58.9689ms | 2632 | 160 | 30.1307 | 562.212 | 0.00222341 | 0.52651 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 3192.46 | 0.163498 | 82.4331ms | 2632 | 160 | 264.403 | 786.25 | 0.186356 | 0.748879 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3177.96 | 0.39913 | 82.6361ms | 2632 | 80 | 795.049 | 789.837 | 0.147399 | 0.750869 | 2(Tie) | true |
| Jsonifier | 3168.03 | 0.105277 | 81.688ms | 2632 | 80 | 55.6606 | 792.312 | 0.0773652 | 0.754569 | 4(Loss) | true |
| Glaze | 2819.51 | 0.0381746 | 97.7227ms | 2632 | 320 | 36.9592 | 890.25 | 0.0105319 | 0.851295 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4748.98 | 0.181805 | 57.2441ms | 2632 | 80 | 73.8709 | 528.55 | 0 | 0.494515 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 3575.34 | 0.367033 | 75.6575ms | 2632 | 40 | 265.587 | 702.05 | 0.0498292 | 0.664789 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 3565.73 | 0.165713 | 75.5817ms | 2632 | 320 | 435.451 | 703.944 | 0.816334 | 0.666796 | 2(Tie) | true |
| Jsonifier | 3360.15 | 0.0459666 | 80.2882ms | 2632 | 320 | 37.7303 | 747.013 | 0.0167305 | 0.709246 | 4(Loss) | true |
| Glaze | 3234.8 | 0.0298849 | 81.8204ms | 2632 | 640 | 34.4161 | 775.958 | 0.148626 | 0.738627 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4572.72 | 0.0472704 | 73.3905ms | 3370 | 320 | 35.3215 | 702.837 | 0.0248929 | 0.520406 | 1(Win) | true |
| simdjson (reflection) | 4172.1 | 0.129796 | 80.8389ms | 3370 | 320 | 319.908 | 770.328 | 0.19394 | 0.572727 | 2(Loss) | true |
| simdjson (ondemand) | 3851.18 | 0.128472 | 86.8311ms | 3370 | 160 | 183.912 | 834.519 | 0.208517 | 0.621825 | 3(Loss) | true |
| Jsonifier | 3610.65 | 0.112753 | 91.808ms | 3370 | 80 | 80.5821 | 890.112 | 0.0547384 | 0.66378 | 4(Loss) | true |
| Glaze | 2838.74 | 0.158654 | 115.426ms | 3370 | 40 | 129.054 | 1132.15 | 0.00736117 | 0.851128 | 5(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4790.85 | 0.0655536 | 70.9731ms | 3370 | 160 | 30.942 | 670.837 | 0.0484704 | 0.495477 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 4347.64 | 0.120816 | 79.4959ms | 3370 | 160 | 127.622 | 739.225 | 0.0236678 | 0.547912 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 4329.19 | 0.182687 | 78.9059ms | 3370 | 40 | 73.5737 | 742.375 | 0.0415506 | 0.550074 | 2(Tie) | true |
| Jsonifier | 3742.29 | 0.0825552 | 90.9935ms | 3370 | 80 | 40.2127 | 858.8 | 0.0291019 | 0.640612 | 4(Loss) | true |
| Glaze | 3281.23 | 0.138382 | 103.3ms | 3370 | 40 | 73.4865 | 979.475 | 0.135094 | 0.732537 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1001.36 | 0.0500936 | 493.514ms | 4953 | 80 | 446.693 | 4717.12 | 0.111952 | 2.45914 | 1(Win) | true |
| Jsonifier (two-stage) | 939.687 | 0.0361957 | 509.435ms | 4953 | 80 | 264.835 | 5026.73 | 0.156908 | 2.62014 | 2(Loss) | true |
| simdjson (ondemand) | 732.7 | 0.0721311 | 655.502ms | 4953 | 40 | 864.948 | 6446.77 | 0.0453509 | 3.36469 | 3(Loss) | true |
| Glaze | 716.478 | 0.212667 | 664.862ms | 4953 | 2560 | 503234 | 6592.74 | 0.610808 | 3.44111 | 4(Loss) | true |
| simdjson (reflection) | 694.84 | 0.168384 | 692.475ms | 4953 | 2560 | 335434 | 6798.04 | 0.150936 | 3.54859 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1168.65 | 0.0485388 | 493.09ms | 4953 | 40 | 153.958 | 4041.88 | 0.04476 | 2.10406 | 1(Win) | true |
| Jsonifier (two-stage) | 1113.75 | 0.0294799 | 505.25ms | 4953 | 80 | 125.057 | 4241.14 | 0.00677838 | 2.20859 | 2(Loss) | true |
| Glaze | 833.472 | 0.0496341 | 662.602ms | 4953 | 80 | 633.002 | 5667.31 | 0.176799 | 2.9559 | 3(Loss) | true |
| simdjson (ondemand) | 810.877 | 0.102237 | 691.932ms | 4953 | 30 | 1064.05 | 5825.23 | 0.429286 | 3.03832 | 4(Loss) | true |
| simdjson (reflection) | 783.11 | 0.118811 | 687.486ms | 4953 | 4890 | 251136 | 6031.78 | 0.436944 | 3.14716 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1700.79 | 0.0493346 | 268.5ms | 4630 | 40 | 65.6179 | 2596.15 | 0.216815 | 1.44133 | 1(Win) | true |
| Glaze | 1378.19 | 0.0861088 | 333.576ms | 4630 | 40 | 304.438 | 3203.85 | 0.114055 | 1.77998 | 2(Loss) | true |
| simdjson (reflection) | 1278.78 | 0.0476457 | 350.185ms | 4630 | 30 | 81.1966 | 3452.9 | 0.405734 | 1.92215 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1685.16 | 0.0380692 | 267.353ms | 4630 | 80 | 79.6011 | 2620.24 | 0.20994 | 1.45406 | 1(Win) | true |
| Glaze | 1489.49 | 0.0963621 | 302.376ms | 4630 | 40 | 326.408 | 2964.45 | 0.125218 | 1.64675 | 2(Loss) | true |
| simdjson (reflection) | 1299.51 | 0.0583869 | 349.671ms | 4630 | 30 | 118.075 | 3397.83 | 0.0980056 | 1.89091 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2076.35 | 0.046464 | 572.602ms | 11902 | 30 | 193.551 | 5466.63 | 0.184487 | 1.18675 | 1(Win) | true |
| Jsonifier (two-stage) | 2020.13 | 0.0535398 | 569.159ms | 11902 | 40 | 361.987 | 5618.75 | 0.0697557 | 1.21966 | 2(Loss) | true |
| simdjson (ondemand) | 1619.1 | 0.170447 | 703.569ms | 11902 | 2560 | 365520 | 7010.44 | 0.754585 | 1.52303 | 3(Loss) | true |
| simdjson (reflection) | 1593.18 | 0.0565254 | 720.498ms | 11902 | 40 | 648.718 | 7124.5 | 0.0285482 | 1.54805 | 4(Loss) | true |
| Glaze | 1424.62 | 0.0420974 | 800.108ms | 11902 | 30 | 337.499 | 7967.47 | 0.0250958 | 1.73166 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2413.66 | 0.178281 | 566.089ms | 11902 | 2560 | 179944 | 4702.67 | 0.460646 | 1.01967 | 1(Win) | true |
| Jsonifier | 2344.54 | 0.135492 | 576.7ms | 11902 | 30 | 1290.84 | 4841.3 | 0.130648 | 1.05023 | 2(Loss) | true |
| simdjson (ondemand) | 1835.19 | 0.0888445 | 713.504ms | 11902 | 30 | 905.862 | 6185 | 0.0803663 | 1.34296 | 3(Loss) | true |
| simdjson (reflection) | 1751.34 | 0.272773 | 727.225ms | 11902 | 1280 | 400046 | 6481.1 | 0.119664 | 1.40763 | 4(Loss) | true |
| Glaze | 1669.14 | 0.0322184 | 803.041ms | 11902 | 40 | 192.01 | 6800.3 | 0.00833227 | 1.47786 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4698.34 | 0.0294206 | 305.821ms | 14795 | 160 | 124.901 | 3003.11 | 0.0685177 | 0.522375 | 1(Win) | true |
| Glaze | 3204.98 | 0.0555188 | 450.467ms | 14795 | 80 | 477.914 | 4402.4 | 0.0561877 | 0.767673 | 2(Loss) | true |
| simdjson (reflection) | 469.509 | 0.219608 | 3033.29ms | 14795 | 160 | 696883 | 30051.9 | 0.435279 | 5.26849 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4721.46 | 0.0291417 | 299.048ms | 14795 | 80 | 60.6734 | 2988.4 | 0.20454 | 0.519791 | 1(Win) | true |
| Glaze | 3619.52 | 0.0753134 | 399.983ms | 14795 | 30 | 258.579 | 3898.2 | 0.0504761 | 0.679671 | 2(Loss) | true |
| simdjson (reflection) | 466.721 | 0.145502 | 3063.69ms | 14795 | 1280 | 2.47664e+06 | 30231.4 | 0.24774 | 5.29986 | 3(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22711 | 0.0676652 | 23.679ms | 4953 | 1280 | 25.3516 | 207.985 | 0.206543 | 0.0943995 | 1(Win) | true |
| Glaze | 13482.5 | 0.0606736 | 37.6562ms | 4953 | 320 | 14.4592 | 350.347 | 0.108045 | 0.169281 | 2(Loss) | true |
| Jsonifier (two-stage) | 11283.1 | 0.111721 | 44.7343ms | 4953 | 160 | 34.9998 | 418.637 | 0.0268657 | 0.204684 | 3(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 7172.58 | 0.134729 | 68.7683ms | 4953 | 160 | 125.959 | 658.556 | 0.391585 | 0.330763 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 7158.25 | 0.111132 | 69.1319ms | 4953 | 80 | 43.0222 | 659.875 | 0.0189466 | 0.331279 | 4(Tie) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23560.3 | 0.0696252 | 23.1264ms | 4953 | 1280 | 24.9412 | 200.488 | 0.00935133 | 0.0907263 | 1(Win) | true |
| Glaze | 14095.4 | 0.0595271 | 35.9871ms | 4953 | 640 | 25.4678 | 335.113 | 0.0111915 | 0.160932 | 2(Loss) | true |
| Jsonifier (two-stage) | 11780.4 | 0.0394858 | 43.4599ms | 4953 | 640 | 16.0426 | 400.966 | 0.00311757 | 0.195776 | 3(Loss) | true |
| simdjson (ondemand) | 7239.42 | 0.0609648 | 68.7817ms | 4953 | 640 | 101.267 | 652.477 | 0.317249 | 0.327718 | 4(Loss) | true |
| simdjson (reflection) | 7205.92 | 0.0565269 | 68.7432ms | 4953 | 640 | 87.8716 | 655.509 | 0.128405 | 0.329107 | 5(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 33798.6 | 0.265221 | 36.6836ms | 11902 | 160 | 126.934 | 335.831 | 0.0539997 | 0.0673038 | 1(Win) | true |
| Glaze | 18418.9 | 0.0691521 | 65.0197ms | 11902 | 160 | 29.0566 | 616.25 | 0.0527662 | 0.128631 | 2(Loss) | true |
| Jsonifier (two-stage) | 16718.8 | 0.0735163 | 71.5034ms | 11902 | 80 | 19.929 | 678.913 | 0.0202489 | 0.141802 | 3(Loss) | true |
| simdjson (reflection) | 11274.2 | 0.0798022 | 103.588ms | 11902 | 40 | 25.8199 | 1006.77 | 0.101707 | 0.213582 | 4(Loss) | true |
| simdjson (ondemand) | 10999.7 | 0.0852145 | 106.671ms | 11902 | 30 | 23.1966 | 1031.9 | 0.26234 | 0.218885 | 5(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 34378.5 | 0.491835 | 36.5142ms | 11902 | 30 | 79.1092 | 330.167 | 0.101061 | 0.0661822 | 1(Win) | true |
| Glaze | 17945.7 | 0.291692 | 65.4937ms | 11902 | 40 | 136.154 | 632.5 | 0.0263574 | 0.13232 | 2(Loss) | true |
| Jsonifier (two-stage) | 16507.5 | 0.0415211 | 71.6627ms | 11902 | 320 | 26.0834 | 687.603 | 0.154737 | 0.143791 | 3(Loss) | true |
| simdjson (reflection) | 11603.3 | 0.0934544 | 102.094ms | 11902 | 80 | 66.8601 | 978.225 | 0.179216 | 0.207332 | 4(Loss) | true |
| simdjson (ondemand) | 11215.8 | 0.0829885 | 102.941ms | 11902 | 80 | 56.4297 | 1012.02 | 0.0692161 | 0.214782 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2092.44 | 0.179417 | 148.858ms | 3223 | 40 | 277.844 | 1468.95 | 0.109935 | 1.1612 | 1(Win) | true |
| Jsonifier (two-stage) | 1697.52 | 0.103514 | 184.515ms | 3223 | 40 | 140.523 | 1810.7 | 0.112169 | 1.4355 | 2(Loss) | true |
| Glaze | 1365.22 | 0.0585858 | 228.576ms | 3223 | 80 | 139.184 | 2251.43 | 0.0766769 | 1.79214 | 3(Loss) | true |
| simdjson (reflection) | 1313.59 | 0.114392 | 237.254ms | 3223 | 80 | 573.169 | 2339.91 | 0.230775 | 1.86227 | 4(Loss) | true |
| simdjson (ondemand) | 1287.01 | 0.0675838 | 246.091ms | 3223 | 80 | 208.418 | 2388.25 | 0.299228 | 1.90077 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2559.59 | 0.288913 | 137.408ms | 3223 | 4890 | 58860.4 | 1200.85 | 0.0111555 | 0.944482 | 1(Win) | true |
| Jsonifier (two-stage) | 2003.75 | 0.131369 | 174.437ms | 3223 | 30 | 121.826 | 1533.97 | 0.108769 | 1.21299 | 2(Loss) | true |
| Glaze | 1581.19 | 0.0815959 | 225.124ms | 3223 | 80 | 201.271 | 1943.91 | 0.0225112 | 1.5444 | 3(Loss) | true |
| simdjson (reflection) | 1542.44 | 0.143167 | 225.925ms | 3223 | 40 | 325.577 | 1992.75 | 0.0125439 | 1.58293 | 4(Loss) | true |
| simdjson (ondemand) | 1502.24 | 0.115988 | 234.957ms | 3223 | 30 | 168.961 | 2046.07 | 0.649046 | 1.62709 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8471.34 | 0.103896 | 38.8576ms | 3223 | 320 | 45.474 | 362.834 | 0.0629126 | 0.270457 | 1(Win) | true |
| simdjson (reflection) | 8056.86 | 0.139738 | 40.6957ms | 3223 | 160 | 45.4717 | 381.5 | 0.0196554 | 0.284783 | 2(Loss) | true |
| Glaze | 2641.71 | 0.321255 | 123.161ms | 3223 | 40 | 558.871 | 1163.53 | 0.126609 | 0.915545 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 10011.5 | 0.0512576 | 33.4515ms | 3223 | 1280 | 31.6995 | 307.017 | 0.26688 | 0.225132 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 9988.34 | 0.118007 | 33.5905ms | 3223 | 320 | 42.1986 | 307.728 | 0.0538508 | 0.226425 | 1(Tie) | true |
| Glaze | 2932.13 | 0.151627 | 108.835ms | 3223 | 160 | 404.229 | 1048.28 | 0.0196789 | 0.821667 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2826.69 | 0.0949234 | 203.71ms | 5839 | 40 | 139.871 | 1969.97 | 0.203901 | 0.8635 | 1(Win) | true |
| Jsonifier (two-stage) | 2794.97 | 0.138106 | 199.378ms | 5839 | 30 | 227.126 | 1992.33 | 0.035147 | 0.873329 | 2(Loss) | true |
| simdjson (ondemand) | 2357.74 | 0.0884279 | 244.178ms | 5839 | 40 | 174.472 | 2361.8 | 0.033861 | 1.03838 | 3(Loss) | true |
| simdjson (reflection) | 2309.31 | 0.153096 | 246.327ms | 5839 | 30 | 408.851 | 2411.33 | 0.136667 | 1.0599 | 4(Loss) | true |
| Glaze | 1750.31 | 0.325879 | 320.737ms | 5839 | 1280 | 137584 | 3181.43 | 0.180595 | 1.40238 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3326.42 | 0.0975134 | 188.104ms | 5839 | 40 | 106.589 | 1674.03 | 0.0681524 | 0.732257 | 1(Win) | true |
| Jsonifier (two-stage) | 3163.32 | 0.12297 | 195.581ms | 5839 | 30 | 140.575 | 1760.33 | 0.123234 | 0.770469 | 2(Loss) | true |
| simdjson (ondemand) | 2725.02 | 0.047242 | 230.335ms | 5839 | 80 | 74.5563 | 2043.47 | 0.0819011 | 0.897538 | 3(Loss) | true |
| simdjson (reflection) | 2582.45 | 0.0954016 | 239.616ms | 5839 | 160 | 677.087 | 2156.29 | 0.0974846 | 0.946761 | 4(Loss) | true |
| Glaze | 1957.12 | 0.0508058 | 306.534ms | 5839 | 160 | 334.34 | 2845.25 | 0.0689271 | 1.25243 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11358.3 | 0.0616494 | 61.3521ms | 6938 | 320 | 41.2715 | 582.534 | 0.0810695 | 0.207876 | 1(Win) | true |
| Glaze | 3565.07 | 0.187516 | 195.439ms | 6960 | 30 | 365.661 | 1861.83 | 0.200922 | 0.684713 | 2(Loss) | true |
| simdjson (reflection) | 546.827 | 0.0647317 | 1252.34ms | 6938 | 30 | 1840.45 | 12100 | 0.371071 | 4.51671 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11708.9 | 0.0441738 | 59.3333ms | 6938 | 640 | 39.8791 | 565.091 | 0.049746 | 0.201295 | 1(Win) | true |
| Glaze | 3941.16 | 0.231231 | 195.148ms | 6960 | 30 | 454.971 | 1684.17 | 0.178448 | 0.617735 | 2(Loss) | true |
| simdjson (reflection) | 536.941 | 0.0468989 | 1249.14ms | 6938 | 80 | 2671.96 | 12322.8 | 0.0899553 | 4.60039 | 3(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6663.24 | 0.0625184 | 49.7809ms | 3223 | 320 | 26.6143 | 461.291 | 0.0047419 | 0.349249 | 1(Win) | true |
| Jsonifier | 6430.11 | 0.0385953 | 50.7681ms | 3223 | 640 | 21.7838 | 478.016 | 0.0608352 | 0.362614 | 2(Loss) | true |
| simdjson (reflection) | 5926.48 | 0.115619 | 55.7034ms | 3223 | 80 | 28.7657 | 518.638 | 0.0265188 | 0.395664 | 3(Loss) | true |
| simdjson (ondemand) | 5550.06 | 0.0926016 | 59.8103ms | 3223 | 80 | 21.0403 | 553.812 | 0.0518859 | 0.424806 | 4(Loss) | true |
| Glaze | 3869.57 | 0.0630607 | 82.4476ms | 3223 | 160 | 40.1453 | 794.325 | 0.0173073 | 0.618956 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6792.13 | 0.0812081 | 48.5265ms | 3223 | 160 | 21.6086 | 452.538 | 0.030375 | 0.342119 | 1(Win) | true |
| Jsonifier | 6453.71 | 0.0417162 | 50.5101ms | 3223 | 640 | 25.2634 | 476.267 | 0.181749 | 0.359854 | 2(Loss) | true |
| simdjson (ondemand) | 5893.38 | 0.095619 | 55.4294ms | 3223 | 80 | 19.8962 | 521.55 | 0 | 0.397692 | 3(Loss) | true |
| simdjson (reflection) | 5789.18 | 0.112995 | 55.9393ms | 3223 | 80 | 28.7935 | 530.938 | 0.0682289 | 0.40505 | 4(Loss) | true |
| Glaze | 3904.5 | 0.0468155 | 80.2391ms | 3223 | 320 | 43.463 | 787.219 | 0.0301604 | 0.61163 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10794.5 | 0.0427991 | 54.4376ms | 5839 | 640 | 31.1975 | 515.864 | 0.0839709 | 0.21805 | 1(Win) | true |
| Jsonifier (two-stage) | 10194.3 | 0.0451005 | 58.0024ms | 5839 | 640 | 38.8426 | 546.239 | 0.325145 | 0.231188 | 2(Loss) | true |
| simdjson (reflection) | 8386.3 | 0.1471 | 68.5169ms | 5839 | 30 | 28.6207 | 664 | 0 | 0.2826 | 3(Loss) | true |
| simdjson (ondemand) | 8188.68 | 0.115537 | 70.5307ms | 5839 | 40 | 24.6917 | 680.025 | 0.00122543 | 0.290418 | 4(Loss) | true |
| Glaze | 5597.89 | 0.154767 | 102.482ms | 5839 | 40 | 94.8077 | 994.75 | 0.11213 | 0.430241 | 5(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10431 | 0.334867 | 61.742ms | 5839 | 4890 | 15627.1 | 533.84 | 0.115942 | 0.225485 | 1(Win) | true |
| Jsonifier (two-stage) | 10115.1 | 0.0874039 | 57.8279ms | 5839 | 160 | 37.0439 | 550.513 | 0.0340476 | 0.232895 | 2(Loss) | true |
| simdjson (ondemand) | 8766.71 | 0.066172 | 66.776ms | 5839 | 160 | 28.2665 | 635.188 | 0.088635 | 0.27058 | 3(Loss) | true |
| simdjson (reflection) | 8652.04 | 0.0654647 | 67.8754ms | 5839 | 160 | 28.4037 | 643.606 | 0.0533815 | 0.274145 | 4(Loss) | true |
| Glaze | 5795.54 | 0.0659709 | 99.3026ms | 5839 | 320 | 128.571 | 960.825 | 0.271164 | 0.414946 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2251.33 | 0.251526 | 210.541ms | 4857 | 2560 | 68559.3 | 2057.45 | 0.252896 | 1.08501 | 1(Win) | true |
| Jsonifier (two-stage) | 1806.74 | 0.234972 | 278.961ms | 4857 | 2560 | 92900.4 | 2563.73 | 0.217716 | 1.35574 | 2(Loss) | true |
| Glaze | 1702.24 | 0.110383 | 306.103ms | 4857 | 40 | 360.881 | 2721.12 | 0.230073 | 1.43983 | 3(Loss) | true |
| simdjson (reflection) | 1600.25 | 0.223371 | 293.309ms | 4857 | 2560 | 107017 | 2894.54 | 0.715689 | 1.5325 | 4(Loss) | true |
| simdjson (ondemand) | 1365.5 | 0.260699 | 352.231ms | 4857 | 4890 | 382422 | 3392.17 | 0.0669684 | 1.79868 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2859.43 | 0.0793827 | 185.053ms | 4857 | 40 | 66.1436 | 1619.9 | 0.240177 | 0.848852 | 1(Win) | true |
| Jsonifier (two-stage) | 2254.33 | 0.101414 | 257.293ms | 4857 | 320 | 1389.45 | 2054.71 | 0.614597 | 1.08328 | 2(Loss) | true |
| Glaze | 2195.13 | 0.106608 | 239.343ms | 4857 | 40 | 202.42 | 2110.12 | 0.32926 | 1.11303 | 3(Loss) | true |
| simdjson (reflection) | 1824.37 | 0.0710785 | 277.707ms | 4857 | 80 | 260.543 | 2538.96 | 0.0645365 | 1.34208 | 4(Loss) | true |
| simdjson (ondemand) | 1553.94 | 0.105396 | 327.331ms | 4857 | 30 | 296.097 | 2980.8 | 0.0469452 | 1.57878 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9546.39 | 0.1183 | 51.5299ms | 4857 | 320 | 105.433 | 485.209 | 0.398965 | 0.244593 | 1(Win) | true |
| simdjson (reflection) | 8676.32 | 0.183777 | 57.0837ms | 4857 | 30 | 28.8782 | 533.867 | 0.332018 | 0.270668 | 2(Loss) | true |
| Glaze | 3799.72 | 0.169394 | 129.875ms | 4857 | 160 | 682.263 | 1219.04 | 0.075822 | 0.636875 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14136 | 0.0610706 | 36.1037ms | 4857 | 640 | 25.6287 | 327.673 | 0.126205 | 0.160178 | 1(Win) | true |
| simdjson (reflection) | 9925.46 | 0.0846642 | 49.6233ms | 4857 | 320 | 49.9556 | 466.678 | 0.0876442 | 0.234704 | 2(Loss) | true |
| Glaze | 4565.68 | 0.333739 | 105.523ms | 4857 | 40 | 458.563 | 1014.52 | 0.395006 | 0.527666 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2512.58 | 0.0909683 | 260.876ms | 6701 | 30 | 160.599 | 2543.43 | 0.0288241 | 0.974909 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 2206.87 | 0.0935116 | 288.215ms | 6701 | 30 | 219.978 | 2895.77 | 0.0897057 | 1.11046 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2205.28 | 0.16397 | 296.116ms | 6701 | 40 | 903.105 | 2897.85 | 0.0892261 | 1.11142 | 2(Tie) | true |
| simdjson (ondemand) | 1826.61 | 0.0882804 | 347.315ms | 6701 | 30 | 286.179 | 3498.6 | 0.13452 | 1.3448 | 4(Loss) | true |
| Glaze | 1808.8 | 0.228263 | 353.285ms | 6701 | 40 | 2601.54 | 3533.05 | 0.0730656 | 1.35809 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3009.7 | 0.0897772 | 235.725ms | 6701 | 40 | 145.353 | 2123.32 | 0.0938875 | 0.811495 | 1(Win) | true |
| Jsonifier (two-stage) | 2643.65 | 0.211922 | 263.457ms | 6701 | 80 | 2099.49 | 2417.32 | 0.0973095 | 0.925765 | 2(Loss) | true |
| simdjson (reflection) | 2418.15 | 0.0625597 | 290.059ms | 6701 | 80 | 218.671 | 2642.75 | 0.0567913 | 1.01292 | 3(Loss) | true |
| Glaze | 2300.86 | 0.304844 | 302.101ms | 6701 | 2560 | 183524 | 2777.47 | 0.0411626 | 1.06556 | 4(Loss) | true |
| simdjson (ondemand) | 2177.69 | 0.134563 | 321.882ms | 6701 | 80 | 1247.46 | 2934.56 | 0.21295 | 1.12607 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11008.3 | 0.230048 | 67.9124ms | 7376 | 30 | 64.8276 | 639 | 0.062637 | 0.215365 | 1(Win) | true |
| Glaze | 3939.3 | 0.0932237 | 194.72ms | 7376 | 80 | 221.691 | 1785.67 | 0.0280085 | 0.618796 | 2(Loss) | true |
| simdjson (reflection) | 548.818 | 0.289688 | 1333.28ms | 7376 | 640 | 882322 | 12817.2 | 0.00323042 | 4.50158 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14044 | 0.156004 | 53.1378ms | 7376 | 80 | 48.8449 | 500.875 | 0.0698289 | 0.167064 | 1(Win) | true |
| Glaze | 4412.57 | 0.101302 | 160.792ms | 7376 | 80 | 208.635 | 1594.15 | 0 | 0.551507 | 2(Loss) | true |
| simdjson (reflection) | 539.432 | 0.213482 | 1399.28ms | 7376 | 640 | 495987 | 13040.2 | 0.170918 | 4.58017 | 3(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5542.45 | 0.0970702 | 87.9451ms | 4857 | 320 | 210.598 | 835.731 | 0.215845 | 0.432177 | 1(Win) | true |
| simdjson (reflection) | 4958.32 | 0.0581259 | 99.8255ms | 4857 | 320 | 94.3534 | 934.188 | 0.0795513 | 0.484773 | 2(Loss) | true |
| simdjson (ondemand) | 4796.89 | 0.068792 | 100.334ms | 4857 | 80 | 35.3006 | 965.625 | 0.194553 | 0.501977 | 3(Loss) | true |
| Jsonifier | 3382.5 | 0.0926083 | 139.825ms | 4857 | 30 | 48.2483 | 1369.4 | 0.170101 | 0.71748 | 4(Loss) | true |
| Glaze | 2047.68 | 0.131567 | 226.897ms | 4857 | 30 | 265.72 | 2262.07 | 0.282248 | 1.19442 | 5(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5729.48 | 0.229449 | 86.7442ms | 4857 | 40 | 137.638 | 808.45 | 0.100914 | 0.417655 | 1(Win) | true |
| simdjson (ondemand) | 5338.19 | 0.399913 | 92.7979ms | 4857 | 2560 | 30826.1 | 867.709 | 0.405766 | 0.449206 | 2(Loss) | true |
| simdjson (reflection) | 5241.79 | 0.176514 | 94.8247ms | 4857 | 30 | 72.9885 | 883.667 | 0.525328 | 0.458562 | 3(Loss) | true |
| Jsonifier | 3516.5 | 0.0268984 | 144.473ms | 4857 | 320 | 40.1714 | 1317.22 | 0.146874 | 0.689908 | 4(Loss) | true |
| Glaze | 2223.15 | 0.0958201 | 250.292ms | 4857 | 80 | 318.86 | 2083.53 | 0.415683 | 1.09877 | 5(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6372.93 | 0.0702974 | 103.594ms | 6701 | 320 | 159.012 | 1002.77 | 0.106466 | 0.37798 | 1(Win) | true |
| simdjson (reflection) | 6088.68 | 0.541411 | 109.124ms | 6701 | 1280 | 41333 | 1049.58 | 0.0408067 | 0.395857 | 2(Loss) | true |
| simdjson (ondemand) | 5966.22 | 0.0667296 | 109.019ms | 6701 | 80 | 40.8703 | 1071.12 | 0.093447 | 0.404432 | 3(Loss) | true |
| Jsonifier | 4161.88 | 0.0445976 | 155.633ms | 6701 | 160 | 75.0314 | 1535.5 | 0.166346 | 0.584221 | 4(Loss) | true |
| Glaze | 2440.78 | 0.0502848 | 277.213ms | 6701 | 80 | 138.671 | 2618.25 | 0.0994017 | 1.0038 | 5(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6766.09 | 0.123075 | 101.668ms | 6701 | 80 | 108.101 | 944.5 | 0.0132363 | 0.355538 | 1(Win) | true |
| simdjson (ondemand) | 6683.3 | 0.098945 | 104.913ms | 6701 | 40 | 35.8051 | 956.2 | 0.0243962 | 0.360155 | 2(Loss) | true |
| simdjson (reflection) | 6465.35 | 0.332468 | 105.421ms | 6701 | 30 | 323.978 | 988.433 | 0.812538 | 0.372069 | 3(Loss) | true |
| Jsonifier | 4340.41 | 0.0268996 | 152.49ms | 6701 | 320 | 50.1949 | 1472.34 | 0.145813 | 0.560043 | 4(Loss) | true |
| Glaze | 2514.05 | 0.25 | 258.979ms | 6701 | 4890 | 197479 | 2541.94 | 0.0967444 | 0.974206 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2394.02 | 0.306757 | 67.3657ms | 1691 | 320 | 1366.38 | 673.622 | 1.17291 | 0.990623 | 1(Win) | true |
| Glaze | 1967.6 | 0.264029 | 85.5516ms | 1691 | 4890 | 22899.6 | 819.609 | 0.764506 | 1.21667 | 2(Loss) | true |
| simdjson (reflection) | 1895.47 | 0.250933 | 87.5002ms | 1691 | 40 | 182.318 | 850.8 | 0.175994 | 1.26268 | 3(Loss) | true |
| Jsonifier (two-stage) | 1872.58 | 0.209653 | 90.7892ms | 1691 | 80 | 260.795 | 861.2 | 0.478357 | 1.28188 | 4(Loss) | true |
| simdjson (ondemand) | 1659.12 | 0.0999076 | 99.6464ms | 1691 | 80 | 75.443 | 972 | 0.257865 | 1.45176 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3224.04 | 0.718087 | 57.5882ms | 1691 | 40 | 516.062 | 500.2 | 0.444503 | 0.72568 | 1(Win) | true |
| Jsonifier (two-stage) | 2413.17 | 0.215119 | 76.6508ms | 1691 | 40 | 82.666 | 668.275 | 0.113348 | 0.987463 | 2(Loss) | true |
| Glaze | 2372.78 | 0.124653 | 76.8099ms | 1691 | 80 | 57.4203 | 679.65 | 0.124908 | 1.00203 | 3(Loss) | true |
| simdjson (ondemand) | 2133.81 | 0.148547 | 84.6932ms | 1691 | 160 | 201.663 | 755.769 | 0.589782 | 1.11888 | 4(Loss) | true |
| simdjson (reflection) | 2092.15 | 0.263545 | 83.9018ms | 1691 | 4890 | 20179.9 | 770.816 | 0.729139 | 1.14159 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15098.9 | 0.122807 | 15.2885ms | 1996 | 1280 | 30.6822 | 126.071 | 0.313199 | 0.129394 | 1(Win) | true |
| simdjson (reflection) | 12612.7 | 0.162808 | 17.6934ms | 1996 | 320 | 19.3199 | 150.922 | 0.0724188 | 0.160947 | 2(Loss) | true |
| Glaze | 5817.26 | 0.0949554 | 35.621ms | 1996 | 640 | 61.7879 | 327.222 | 0.133523 | 0.38983 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16100.3 | 0.163551 | 14.4472ms | 1996 | 640 | 23.9299 | 118.23 | 0.104514 | 0.118698 | 1(Win) | true |
| simdjson (reflection) | 13336.9 | 0.135374 | 16.7564ms | 1996 | 640 | 23.8923 | 142.727 | 0.0514798 | 0.150585 | 2(Loss) | true |
| Glaze | 6545.85 | 0.114673 | 31.9999ms | 1996 | 80 | 8.8962 | 290.8 | 0.0601426 | 0.342854 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2496.9 | 0.18548 | 86.7736ms | 2158 | 30 | 70.1161 | 824.233 | 0.450926 | 0.959422 | 1(Win) | true |
| simdjson (reflection) | 2362.82 | 0.587865 | 92.1107ms | 2158 | 4890 | 128206 | 871.007 | 0.778134 | 1.0141 | 2(Loss) | true |
| Jsonifier (two-stage) | 2135.25 | 0.229428 | 99.2323ms | 2158 | 30 | 146.695 | 963.833 | 0.306854 | 1.12766 | 3(Loss) | true |
| simdjson (ondemand) | 2061.12 | 0.225929 | 102.114ms | 2158 | 30 | 152.672 | 998.5 | 0.739869 | 1.16982 | 4(Loss) | true |
| Glaze | 1997.7 | 0.150694 | 105.892ms | 2158 | 30 | 72.3034 | 1030.2 | 0.0971628 | 1.20601 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3384.29 | 0.103501 | 69.4749ms | 2158 | 160 | 63.3835 | 608.112 | 0.572258 | 0.700443 | 1(Win) | true |
| Jsonifier (two-stage) | 2787.29 | 0.125103 | 82.7059ms | 2158 | 80 | 68.2593 | 738.362 | 0.0694586 | 0.85702 | 2(Loss) | true |
| simdjson (reflection) | 2638.67 | 0.1639 | 89.8008ms | 2158 | 80 | 130.732 | 779.95 | 0.0576627 | 0.905381 | 3(Loss) | true |
| simdjson (ondemand) | 2594.66 | 0.309795 | 87.8487ms | 2158 | 4890 | 29525.6 | 793.179 | 1.86983 | 0.921065 | 4(Loss) | true |
| Glaze | 2515.74 | 0.120924 | 90.4843ms | 2158 | 80 | 78.2872 | 818.062 | 0.0106971 | 0.951604 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15860 | 0.0535901 | 20.6638ms | 2866 | 2560 | 21.835 | 172.334 | 0.377556 | 0.131673 | 1(Win) | true |
| Glaze | 4480.38 | 0.0600377 | 66.1031ms | 2866 | 320 | 42.926 | 610.044 | 0.133365 | 0.528282 | 2(Loss) | true |
| simdjson (reflection) | 609.682 | 0.365075 | 474.528ms | 2866 | 320 | 85715.7 | 4483.04 | 0.408191 | 4.03643 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18331.5 | 0.265878 | 18.3399ms | 2866 | 80 | 12.5722 | 149.1 | 0.250878 | 0.110987 | 1(Win) | true |
| Glaze | 5438.72 | 0.126242 | 55.5396ms | 2866 | 80 | 32.2 | 502.55 | 0.0993937 | 0.430522 | 2(Loss) | true |
| simdjson (reflection) | 590.136 | 0.588246 | 473.263ms | 2866 | 640 | 475058 | 4631.52 | 0.0560381 | 4.17054 | 3(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6866.41 | 0.293229 | 26.4896ms | 1691 | 80 | 37.9429 | 234.863 | 0.551215 | 0.318606 | 1(Win) | true |
| simdjson (reflection) | 5696.33 | 0.091809 | 31.353ms | 1691 | 2560 | 172.945 | 283.106 | 0.252826 | 0.394665 | 2(Loss) | true |
| simdjson (ondemand) | 5500.57 | 0.18777 | 34.0072ms | 1691 | 160 | 48.489 | 293.181 | 0.0405204 | 0.410275 | 3(Loss) | true |
| Jsonifier | 4989.1 | 0.122994 | 35.3347ms | 1691 | 160 | 25.2892 | 323.238 | 0 | 0.454018 | 4(Loss) | true |
| Glaze | 3525.86 | 0.105946 | 48.4848ms | 1691 | 160 | 37.5707 | 457.381 | 0.0478495 | 0.659654 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7377.81 | 0.122555 | 25.3694ms | 1691 | 640 | 45.9274 | 218.583 | 0.0436238 | 0.294876 | 1(Win) | true |
| simdjson (reflection) | 5860.23 | 0.176765 | 30.9901ms | 1691 | 640 | 151.436 | 275.188 | 0.392503 | 0.379976 | 2(Loss) | true |
| simdjson (ondemand) | 5833.83 | 0.0599 | 30.8069ms | 1691 | 1280 | 35.0948 | 276.433 | 0.122506 | 0.384323 | 3(Loss) | true |
| Jsonifier | 5233.09 | 0.249463 | 33.8813ms | 1691 | 30 | 17.7299 | 308.167 | 0 | 0.43148 | 4(Loss) | true |
| Glaze | 3785.76 | 0.0891923 | 46.4011ms | 1691 | 320 | 46.194 | 425.981 | 0.183064 | 0.611938 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7227.85 | 0.120853 | 33.4287ms | 2158 | 640 | 75.7846 | 284.736 | 0.264348 | 0.309435 | 1(Win) | true |
| simdjson (reflection) | 6457.58 | 0.177138 | 35.1199ms | 2158 | 320 | 101.985 | 318.7 | 0.172279 | 0.3512 | 2(Loss) | true |
| simdjson (ondemand) | 6041.37 | 0.164575 | 37.1888ms | 2158 | 160 | 50.2899 | 340.656 | 0.440215 | 0.376906 | 3(Loss) | true |
| Jsonifier | 5933.91 | 0.269191 | 37.7801ms | 2158 | 40 | 34.866 | 346.825 | 0.108007 | 0.384314 | 4(Loss) | true |
| Glaze | 3830.42 | 0.0776641 | 57.3366ms | 2158 | 640 | 111.438 | 537.286 | 0.00261739 | 0.613658 | 5(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7445.79 | 0.126149 | 31.0452ms | 2158 | 640 | 77.8088 | 276.402 | 0.00621792 | 0.299618 | 1(Win) | true |
| simdjson (reflection) | 6875.85 | 0.168675 | 33.474ms | 2158 | 160 | 40.7822 | 299.312 | 0.104297 | 0.327302 | 2(Loss) | true |
| simdjson (ondemand) | 6700.57 | 0.0859102 | 34.2141ms | 2158 | 640 | 44.5603 | 307.142 | 0.150299 | 0.336892 | 3(Loss) | true |
| Jsonifier | 6022.48 | 0.31913 | 37.7147ms | 2158 | 4890 | 5815.62 | 341.725 | 0.106156 | 0.378854 | 4(Loss) | true |
| Glaze | 4044.6 | 0.176808 | 55.4475ms | 2158 | 30 | 24.2816 | 508.833 | 0.00655136 | 0.579101 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2478.37 | 0.269069 | 189.372ms | 4390 | 30 | 619.789 | 1689.27 | 0.217529 | 0.9835 | 1(Win) | true |
| Jsonifier (two-stage) | 1982.7 | 0.136174 | 218.576ms | 4390 | 80 | 661.437 | 2111.57 | 0.359806 | 1.23262 | 2(Loss) | true |
| Glaze | 1630.7 | 0.22028 | 260.979ms | 4390 | 4890 | 156402 | 2567.39 | 0.944484 | 1.50217 | 3(Loss) | true |
| simdjson (reflection) | 1491.5 | 0.127335 | 295.222ms | 4390 | 40 | 511.026 | 2807 | 0.692241 | 1.64526 | 4(Loss) | true |
| simdjson (ondemand) | 1325.38 | 0.396323 | 318.098ms | 4390 | 640 | 100305 | 3158.81 | 1.19656 | 1.85201 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2676.82 | 0.216843 | 176.063ms | 4390 | 30 | 345.068 | 1564.03 | 0.282118 | 0.908884 | 1(Win) | true |
| Jsonifier (two-stage) | 2163.25 | 0.279802 | 211.189ms | 4390 | 4890 | 143392 | 1935.34 | 0.355766 | 1.12793 | 2(Loss) | true |
| Glaze | 1819.35 | 0.305063 | 253.184ms | 4390 | 30 | 1478.42 | 2301.17 | 0.287431 | 1.34422 | 3(Loss) | true |
| simdjson (reflection) | 1555.21 | 0.0783424 | 279.152ms | 4390 | 80 | 355.823 | 2692 | 0.261203 | 1.57524 | 4(Loss) | true |
| simdjson (ondemand) | 1387.42 | 0.124426 | 320.727ms | 4390 | 40 | 563.892 | 3017.57 | 0.338801 | 1.76786 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13753.5 | 0.0716077 | 33.0588ms | 4390 | 1280 | 60.8183 | 304.405 | 0.00590255 | 0.164791 | 1(Win) | true |
| simdjson (reflection) | 11889.5 | 0.0527004 | 38.3135ms | 4390 | 640 | 22.0399 | 352.128 | 0.089714 | 0.193095 | 2(Loss) | true |
| Glaze | 3780 | 0.0535378 | 114.813ms | 4390 | 160 | 56.2585 | 1107.58 | 0.0383574 | 0.640038 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13983.8 | 0.0393022 | 32.5385ms | 4390 | 1280 | 17.7224 | 299.391 | 0.0237405 | 0.161206 | 1(Win) | true |
| simdjson (reflection) | 12743.4 | 0.0614046 | 35.452ms | 4390 | 640 | 26.0459 | 328.533 | 0.105218 | 0.179003 | 2(Loss) | true |
| Glaze | 4161.58 | 0.0454258 | 104.332ms | 4390 | 160 | 33.4147 | 1006.02 | 0.0354244 | 0.579614 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3913.04 | 0.0723582 | 233.286ms | 9378 | 80 | 218.804 | 2285.57 | 0.0590312 | 0.625351 | 1(Win) | true |
| Jsonifier (two-stage) | 3474.84 | 0.582442 | 263.328ms | 9378 | 320 | 71912.8 | 2573.81 | 1.29715 | 0.705253 | 2(Loss) | true |
| simdjson (reflection) | 2943.32 | 0.0920241 | 308.611ms | 9378 | 40 | 312.759 | 3038.6 | 0.241923 | 0.834152 | 3(Loss) | true |
| Glaze | 2756.11 | 0.164776 | 329.835ms | 9378 | 4890 | 139807 | 3245 | 0.395682 | 0.891164 | 4(Loss) | true |
| simdjson (ondemand) | 2730.54 | 0.276864 | 333.603ms | 9378 | 1280 | 105261 | 3275.38 | 0.242607 | 0.89956 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4069.63 | 0.0889567 | 235.86ms | 9378 | 30 | 114.654 | 2197.63 | 0.981804 | 0.601237 | 1(Win) | true |
| Jsonifier (two-stage) | 3693.14 | 0.127289 | 258.537ms | 9378 | 30 | 285.057 | 2421.67 | 0.0137627 | 0.663251 | 2(Loss) | true |
| simdjson (reflection) | 3130.37 | 0.0452743 | 306.293ms | 9378 | 160 | 267.703 | 2857.03 | 0.00809472 | 0.783606 | 3(Loss) | true |
| Glaze | 2984.49 | 0.0536104 | 324.339ms | 9378 | 80 | 206.475 | 2996.68 | 0.0876739 | 0.822264 | 4(Loss) | true |
| simdjson (ondemand) | 2877.22 | 0.161413 | 330.906ms | 9378 | 30 | 755.214 | 3108.4 | 0.0472062 | 0.852897 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21301.3 | 0.0584881 | 54.7521ms | 11521 | 320 | 29.1241 | 515.803 | 0.0296779 | 0.110122 | 1(Win) | true |
| Glaze | 5371.62 | 0.143787 | 218.833ms | 11521 | 30 | 259.495 | 2045.43 | 0.13381 | 0.455611 | 2(Loss) | true |
| simdjson (reflection) | 557.944 | 0.220482 | 1940.99ms | 11521 | 1280 | 2.41298e+06 | 19692.4 | 0.178556 | 4.43133 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22443.2 | 0.0464422 | 51.9219ms | 11521 | 320 | 16.5419 | 489.559 | 0.0720792 | 0.104185 | 1(Win) | true |
| Glaze | 5809.89 | 0.274467 | 192.616ms | 11521 | 4890 | 131745 | 1891.13 | 0.0213534 | 0.419979 | 2(Loss) | true |
| simdjson (reflection) | 591.178 | 0.203613 | 1992.24ms | 11521 | 640 | 916504 | 18585.4 | 0.204647 | 4.18216 | 3(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3518.42 | 0.0408169 | 123.101ms | 4390 | 320 | 75.4855 | 1189.92 | 0.0257437 | 0.687918 | 1(Win) | true |
| simdjson (reflection) | 3140.46 | 0.0639868 | 143.931ms | 4390 | 80 | 58.212 | 1333.12 | 0.384824 | 0.773673 | 2(Loss) | true |
| simdjson (ondemand) | 2654.54 | 0.241162 | 166.032ms | 4390 | 160 | 2314.66 | 1577.16 | 0.337678 | 0.916498 | 3(Loss) | true |
| Jsonifier | 2622.46 | 0.0662662 | 163.379ms | 4390 | 40 | 44.7667 | 1596.45 | 0.00104399 | 0.927432 | 4(Loss) | true |
| Glaze | 2314.33 | 0.117348 | 180.473ms | 4390 | 40 | 180.256 | 1809 | 0.315933 | 1.0542 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3640.55 | 0.425488 | 124.773ms | 4390 | 30 | 718.276 | 1150 | 0.240002 | 0.664108 | 1(Win) | true |
| simdjson (reflection) | 3131.28 | 0.308491 | 144.091ms | 4390 | 30 | 510.378 | 1337.03 | 0.717804 | 0.773865 | 2(Loss) | true |
| simdjson (ondemand) | 2857.64 | 0.413335 | 152.912ms | 4390 | 1280 | 46938.5 | 1465.07 | 0.0692748 | 0.850844 | 3(Loss) | true |
| Jsonifier | 2723.37 | 0.0872809 | 163.851ms | 4390 | 30 | 54.0103 | 1537.3 | 0.188999 | 0.89369 | 4(Loss) | true |
| Glaze | 2329.11 | 0.0706852 | 186.08ms | 4390 | 160 | 258.301 | 1797.53 | 0.05079 | 1.04683 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5736.85 | 0.062765 | 159.967ms | 9378 | 30 | 28.723 | 1558.97 | 0.0620454 | 0.424255 | 1(Win) | true |
| simdjson (reflection) | 5582.53 | 0.053453 | 171.578ms | 9378 | 80 | 58.6669 | 1602.06 | 0.178357 | 0.436364 | 2(Loss) | true |
| simdjson (ondemand) | 4815.05 | 0.448791 | 191.797ms | 9378 | 640 | 44472.1 | 1857.42 | 0.464652 | 0.506511 | 3(Loss) | true |
| Jsonifier | 4438.93 | 0.0537918 | 205.02ms | 9378 | 40 | 46.9846 | 2014.8 | 0.0446495 | 0.549568 | 4(Loss) | true |
| Glaze | 3228.32 | 0.613198 | 280.801ms | 9378 | 1280 | 369386 | 2770.35 | 0.696433 | 0.759406 | 5(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5818.04 | 0.0682348 | 160.493ms | 9378 | 80 | 88.0176 | 1537.21 | 0.0284687 | 0.417734 | 1(Win) | true |
| simdjson (reflection) | 5313.48 | 0.310806 | 174ms | 9378 | 4890 | 133829 | 1683.18 | 0.222243 | 0.458301 | 2(Loss) | true |
| simdjson (ondemand) | 4699.88 | 0.985872 | 183.689ms | 9378 | 30 | 10558.7 | 1902.93 | 0.353332 | 0.518995 | 3(Loss) | true |
| Jsonifier | 4588.79 | 0.169725 | 202.99ms | 9378 | 30 | 328.276 | 1949 | 0.0512821 | 0.531837 | 4(Loss) | true |
| Glaze | 3322.25 | 0.303083 | 275.601ms | 9378 | 4890 | 325527 | 2692.02 | 0.157155 | 0.73774 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2948.88 | 0.191903 | 158.164ms | 4669 | 30 | 251.895 | 1509.97 | 0.0220804 | 0.824159 | 1(Win) | true |
| Jsonifier (two-stage) | 2493.5 | 0.0987807 | 182.971ms | 4669 | 40 | 124.461 | 1785.72 | 0.186546 | 0.977822 | 2(Loss) | true |
| Glaze | 1626.78 | 0.196404 | 277.542ms | 4669 | 4890 | 141319 | 2737.13 | 0.319788 | 1.50681 | 3(Loss) | true |
| simdjson (reflection) | 1594.11 | 0.075647 | 281.649ms | 4669 | 40 | 178.589 | 2793.22 | 0.0474587 | 1.53845 | 4(Loss) | true |
| simdjson (ondemand) | 1310.85 | 0.0906386 | 341.048ms | 4669 | 30 | 284.372 | 3396.8 | 0.156764 | 1.87366 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3060.56 | 0.0937785 | 151.797ms | 4669 | 30 | 55.8437 | 1454.87 | 0.0894352 | 0.793874 | 1(Win) | true |
| Jsonifier (two-stage) | 2758 | 0.119374 | 173.231ms | 4669 | 30 | 111.43 | 1614.47 | 0.62326 | 0.883166 | 2(Loss) | true |
| Glaze | 1739.63 | 0.303468 | 306.507ms | 4669 | 80 | 4826.7 | 2559.57 | 0.352862 | 1.40821 | 3(Loss) | true |
| simdjson (reflection) | 1674.89 | 0.0980052 | 279.802ms | 4669 | 40 | 271.538 | 2658.5 | 0.0438651 | 1.46286 | 4(Loss) | true |
| simdjson (ondemand) | 1501.33 | 0.108532 | 311.712ms | 4669 | 30 | 310.833 | 2965.83 | 0.0438133 | 1.63529 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15823.4 | 0.284179 | 30.8339ms | 4669 | 40 | 25.5795 | 281.4 | 0 | 0.141551 | 1(Win) | true |
| simdjson (reflection) | 10667.1 | 0.238161 | 44.9933ms | 4669 | 40 | 39.5327 | 417.425 | 0.0578611 | 0.216749 | 2(Loss) | true |
| Glaze | 1970.94 | 0.221467 | 233.171ms | 4669 | 40 | 1001.33 | 2259.18 | 0.0638546 | 1.24094 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16846 | 0.151821 | 29.0598ms | 4669 | 160 | 25.7657 | 264.319 | 0.0591492 | 0.13137 | 1(Win) | true |
| simdjson (reflection) | 12662.3 | 0.0768586 | 38.3453ms | 4669 | 640 | 46.7505 | 351.65 | 0.237839 | 0.180737 | 2(Loss) | true |
| Glaze | 2089.05 | 0.0981449 | 220.184ms | 4669 | 160 | 700.174 | 2131.45 | 0.0351997 | 1.16996 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 3747.03 | 0.0367254 | 205.761ms | 7932 | 160 | 87.952 | 2018.81 | 0.00123837 | 0.651989 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3744.48 | 0.0997657 | 205.696ms | 7932 | 80 | 324.964 | 2020.19 | 0.166722 | 0.652525 | 1(Tie) | true |
| simdjson (reflection) | 2574.48 | 0.542708 | 305.351ms | 7932 | 320 | 81370.6 | 2938.28 | 0.00978561 | 0.952898 | 3(Loss) | true |
| Glaze | 2128.85 | 0.0650902 | 361.634ms | 7932 | 40 | 213.977 | 3553.35 | 0.00797306 | 1.1542 | 4(Loss) | true |
| simdjson (ondemand) | 2113.77 | 0.0878252 | 409.439ms | 7932 | 40 | 395.138 | 3578.7 | 0.586144 | 1.16216 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3933.21 | 0.0842678 | 199.987ms | 7932 | 40 | 105.064 | 1923.25 | 0.02166 | 0.620162 | 1(Win) | true |
| Jsonifier (two-stage) | 3897.87 | 0.0468767 | 202.206ms | 7932 | 160 | 132.417 | 1940.69 | 0.212103 | 0.626125 | 2(Loss) | true |
| simdjson (reflection) | 2659.91 | 0.140634 | 293.709ms | 7932 | 4890 | 78219.9 | 2843.91 | 0.0591538 | 0.921982 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 2367.06 | 0.170727 | 451.061ms | 7932 | 4890 | 145565 | 3195.75 | 4.70704 | 1.03746 | -(Loss) | false |
| Glaze | 2242.55 | 0.167411 | 347.226ms | 7932 | 4890 | 155940 | 3373.19 | 1.08914 | 1.09518 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13059.7 | 0.204131 | 70.0218ms | 9249 | 80 | 152.066 | 675.4 | 0.0222041 | 0.18219 | 1(Win) | true |
| Glaze | 3410.71 | 0.0543595 | 263.703ms | 9249 | 320 | 632.413 | 2586.13 | 0.0644476 | 0.718494 | 2(Loss) | true |
| simdjson (reflection) | 529.251 | 0.1024 | 1684.35ms | 9249 | 4890 | 1.42422e+06 | 16666.1 | 0.186002 | 4.66998 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15448.4 | 0.0893752 | 60.7577ms | 9249 | 160 | 41.6657 | 570.969 | 0.332751 | 0.152679 | 1(Win) | true |
| Glaze | 3618.88 | 0.127856 | 264.761ms | 9249 | 30 | 291.344 | 2437.37 | 0.151573 | 0.676531 | 2(Loss) | true |
| simdjson (reflection) | 521.752 | 0.334659 | 1689.01ms | 9249 | 320 | 1.02427e+06 | 16905.6 | 0.461062 | 4.73755 | 3(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 6647.6 | 0.0519469 | 70.2952ms | 4669 | 320 | 38.7425 | 669.822 | 0.0751697 | 0.356769 | 1(Win) | true |
| simdjson (reflection) | 5556.68 | 0.137813 | 83.057ms | 4669 | 80 | 97.5639 | 801.325 | 0.106187 | 0.430518 | 2(Loss) | true |
| simdjson (ondemand) | 5415.27 | 0.105211 | 85.3995ms | 4669 | 40 | 29.9359 | 822.25 | 0.0750538 | 0.442129 | 3(Loss) | true |
| Jsonifier | 5138.28 | 0.0639755 | 89.7589ms | 4669 | 160 | 49.1767 | 866.575 | 0.0173125 | 0.467148 | 4(Loss) | true |
| Glaze | 3443.92 | 0.0739219 | 133.844ms | 4669 | 320 | 292.307 | 1292.92 | 0.0164384 | 0.704818 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7401.52 | 0.0824473 | 66.3213ms | 4669 | 160 | 39.3622 | 601.594 | 0.0280584 | 0.319971 | 1(Win) | true |
| simdjson (ondemand) | 5815.87 | 0.0558055 | 80.0586ms | 4669 | 160 | 29.2074 | 765.612 | 0.209421 | 0.410667 | 2(Loss) | true |
| simdjson (reflection) | 5667.99 | 0.0840196 | 81.3339ms | 4669 | 80 | 34.853 | 785.587 | 0.084403 | 0.421661 | 3(Loss) | true |
| Jsonifier | 5101.96 | 0.0486302 | 102.016ms | 4669 | 160 | 28.8207 | 872.744 | 0.0365361 | 0.470253 | 4(Loss) | true |
| Glaze | 3579.74 | 0.12031 | 129.622ms | 4669 | 80 | 179.158 | 1243.86 | 0.163536 | 0.677592 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9388.35 | 0.0701475 | 82.2792ms | 7932 | 160 | 51.1131 | 805.737 | 0.187365 | 0.2548 | 1(Win) | true |
| simdjson (reflection) | 7793.88 | 0.210082 | 101.681ms | 7932 | 40 | 166.302 | 970.575 | 0.00772798 | 0.309172 | 2(Loss) | true |
| simdjson (ondemand) | 7639.03 | 0.0976106 | 102.687ms | 7932 | 40 | 37.3718 | 990.25 | 0.278481 | 0.315239 | 3(Loss) | true |
| Jsonifier | 7513.17 | 0.040821 | 106.725ms | 7932 | 320 | 54.055 | 1006.84 | 0.0882251 | 0.320787 | 4(Loss) | true |
| Glaze | 4448.85 | 0.270633 | 172.804ms | 7932 | 4890 | 103548 | 1700.34 | 0.103645 | 0.547958 | 5(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9533.74 | 0.116279 | 82.1567ms | 7932 | 40 | 34.0487 | 793.45 | 0.0105016 | 0.250589 | 1(Win) | true |
| simdjson (ondemand) | 8029.88 | 0.0741739 | 96.9557ms | 7932 | 80 | 39.0608 | 942.05 | 0.0345111 | 0.299344 | 2(Loss) | true |
| simdjson (reflection) | 7789.49 | 0.0409637 | 129.001ms | 7932 | 320 | 50.6403 | 971.122 | 0.030561 | 0.308835 | 3(Loss) | true |
| Jsonifier | 7512.96 | 0.124334 | 104.259ms | 7932 | 30 | 47.0161 | 1006.87 | 0.169126 | 0.320558 | 4(Loss) | true |
| Glaze | 4611.7 | 0.0582078 | 169.961ms | 7932 | 160 | 145.857 | 1640.29 | 0.170031 | 0.528089 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 972.861 | 0.067836 | 459.352ms | 4604 | 80 | 749.858 | 4513.2 | 0.28942 | 2.5291 | 1(Win) | true |
| Jsonifier (two-stage) | 863.006 | 0.114776 | 512.445ms | 4604 | 30 | 1022.98 | 5087.7 | 0.156995 | 2.85336 | 2(Loss) | true |
| simdjson (reflection) | 666.562 | 0.18164 | 664.882ms | 4604 | 2560 | 366484 | 6587.11 | 0.366976 | 3.69909 | 3(Loss) | true |
| Glaze | 623.962 | 0.123726 | 707.978ms | 4604 | 4890 | 370669 | 7036.84 | 0.166486 | 3.95209 | 4(Loss) | true |
| simdjson (ondemand) | 593.466 | 0.0753818 | 753.897ms | 4604 | 40 | 1244.15 | 7398.43 | 0.216165 | 4.15649 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1171.81 | 0.0675393 | 459.011ms | 4604 | 80 | 512.338 | 3746.94 | 0.174781 | 2.09723 | 1(Win) | true |
| Jsonifier (two-stage) | 1036.53 | 0.157509 | 501.516ms | 4604 | 30 | 1335.48 | 4235.97 | 0.117113 | 2.3726 | 2(Loss) | true |
| Glaze | 726.773 | 0.224725 | 690.112ms | 4604 | 1280 | 235931 | 6041.38 | 0.0291653 | 3.39117 | 3(Loss) | true |
| simdjson (reflection) | 715.956 | 0.238183 | 708.15ms | 4604 | 30 | 6400.92 | 6132.67 | 0.232635 | 3.44275 | 4(Loss) | true |
| simdjson (ondemand) | 632.277 | 0.330824 | 784.262ms | 4604 | 640 | 337777 | 6944.29 | 0.337654 | 3.90056 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2625.05 | 0.0889972 | 187.34ms | 4918 | 40 | 101.138 | 1786.7 | 0.128563 | 0.928996 | 1(Win) | true |
| simdjson (reflection) | 1479.42 | 0.038928 | 322.474ms | 4918 | 40 | 60.9224 | 3170.28 | 0.0596333 | 1.65947 | 2(Loss) | true |
| Glaze | 997.732 | 0.322435 | 484.319ms | 4604 | 1280 | 257714 | 4400.7 | 0.152088 | 2.46582 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2706.31 | 0.0355226 | 189.466ms | 4918 | 160 | 60.639 | 1733.05 | 0.183587 | 0.900732 | 1(Win) | true |
| simdjson (reflection) | 1497.99 | 0.0205628 | 318.266ms | 4918 | 160 | 66.3198 | 3130.97 | 0.0569237 | 1.63852 | 2(Loss) | true |
| Glaze | 1060.31 | 0.0485522 | 421.748ms | 4604 | 80 | 323.378 | 4140.96 | 0.218372 | 2.31947 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3126.51 | 0.296809 | 573.265ms | 18245 | 640 | 174624 | 5565.25 | 0.390773 | 0.788118 | 1(Win) | true |
| Jsonifier | 2844.83 | 0.400385 | 622.549ms | 18245 | 320 | 191902 | 6116.28 | 0.00434311 | 0.866545 | 2(Loss) | true |
| simdjson (reflection) | 2297.73 | 0.105301 | 791.73ms | 18245 | 80 | 5086.85 | 7572.61 | 0.520707 | 1.07354 | 3(Loss) | true |
| simdjson (ondemand) | 2214.78 | 0.0881188 | 802.701ms | 18245 | 30 | 1437.75 | 7856.2 | 0.0932575 | 1.11443 | 4(Loss) | true |
| Glaze | 1822.18 | 0.131917 | 955.964ms | 18245 | 4890 | 775920 | 9548.91 | 0.088076 | 1.3548 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3662.66 | 0.148646 | 563.898ms | 18245 | 4890 | 243843 | 4750.59 | 0.0260888 | 0.672128 | 1(Win) | true |
| Jsonifier | 3275.69 | 0.281462 | 604.223ms | 18245 | 1280 | 286109 | 5311.8 | 0.236983 | 0.751978 | 2(Loss) | true |
| simdjson (reflection) | 2533.32 | 0.408611 | 778.853ms | 18245 | 640 | 504088 | 6868.37 | 0.369328 | 0.973423 | 3(Loss) | true |
| simdjson (ondemand) | 2258.5 | 0.195845 | 887.996ms | 18245 | 2560 | 582792 | 7704.12 | 0.179088 | 1.09233 | 4(Loss) | true |
| Glaze | 1990.9 | 0.31196 | 940.794ms | 18245 | 320 | 237869 | 8739.66 | 0.049941 | 1.23968 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8273.26 | 0.0606155 | 288.305ms | 24893 | 80 | 242.024 | 2869.46 | 0.456615 | 0.296391 | 1(Win) | true |
| Glaze | 3509.51 | 0.0612468 | 686.021ms | 24579 | 30 | 502.024 | 6679.1 | 0.0104794 | 0.702562 | 2(Loss) | true |
| simdjson (reflection) | 541.503 | 0.0683309 | 4354.61ms | 24893 | 4890 | 4.38829e+06 | 43840.6 | 0.195814 | 4.56914 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8611.26 | 0.100091 | 282.014ms | 24893 | 30 | 228.42 | 2756.83 | 0.085921 | 0.284751 | 1(Win) | true |
| Glaze | 3901.48 | 0.073739 | 615.063ms | 24579 | 30 | 588.823 | 6008.07 | 0.00110961 | 0.631652 | 2(Loss) | true |
| simdjson (reflection) | 564.365 | 0.190642 | 4351.77ms | 24893 | 320 | 2.05787e+06 | 42064.6 | 0.321296 | 4.38417 | 3(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9824.76 | 0.0735793 | 47.7384ms | 4604 | 640 | 69.2019 | 446.903 | 0.0621951 | 0.236637 | 1(Win) | true |
| Glaze | 6472.8 | 0.172172 | 75.2736ms | 4604 | 30 | 40.9195 | 678.333 | 0.0540249 | 0.368151 | 2(Loss) | true |
| Jsonifier (two-stage) | 5943.04 | 0.126409 | 80.188ms | 4604 | 30 | 26.1655 | 738.8 | 0.180148 | 0.400767 | 3(Loss) | true |
| simdjson (ondemand) | 4724.25 | 0.255225 | 96.9558ms | 4604 | 30 | 168.8 | 929.4 | 0.175432 | 0.508594 | 4(Loss) | true |
| simdjson (reflection) | 4578.55 | 0.289636 | 96.6886ms | 4604 | 40 | 308.589 | 958.975 | 0.110239 | 0.524772 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10297.2 | 0.132429 | 45.868ms | 4604 | 80 | 25.5089 | 426.4 | 0.122972 | 0.223957 | 1(Win) | true |
| Glaze | 6460.91 | 0.0725316 | 71.0266ms | 4604 | 160 | 38.8739 | 679.581 | 0.0285021 | 0.367618 | 2(Loss) | true |
| Jsonifier (two-stage) | 6220.25 | 0.0615848 | 73.4558ms | 4604 | 160 | 30.2358 | 705.875 | 0.0442517 | 0.383467 | 3(Loss) | true |
| simdjson (ondemand) | 5036.09 | 0.614558 | 93.1424ms | 4604 | 40 | 1148.34 | 871.85 | 0.166037 | 0.477025 | 4(Loss) | true |
| simdjson (reflection) | 4896.39 | 0.258297 | 95.4354ms | 4604 | 80 | 429.189 | 896.725 | 0.208658 | 0.490921 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23050.1 | 0.0301858 | 79.2482ms | 18245 | 640 | 33.2296 | 754.867 | 0.151907 | 0.103634 | 1(Win) | true |
| Jsonifier (two-stage) | 14032.7 | 0.0387984 | 129.727ms | 18245 | 320 | 74.0595 | 1239.94 | 0.0800806 | 0.172607 | 2(Loss) | true |
| Glaze | 12734 | 0.0908676 | 138.736ms | 18245 | 30 | 46.2483 | 1366.4 | 0.149031 | 0.190759 | 3(Loss) | true |
| simdjson (reflection) | 10840.6 | 0.159661 | 167.238ms | 18245 | 80 | 525.376 | 1605.06 | 0.195858 | 0.224638 | 4(Loss) | true |
| simdjson (ondemand) | 10546.8 | 0.223631 | 171.412ms | 18245 | 80 | 1088.94 | 1649.78 | 0.0606511 | 0.230676 | 5(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23263 | 0.0432015 | 77.8684ms | 18245 | 320 | 33.4121 | 747.959 | 0.0129502 | 0.102646 | 1(Win) | true |
| Jsonifier (two-stage) | 13864.4 | 0.0558956 | 130.856ms | 18245 | 80 | 39.3671 | 1255 | 0.0438439 | 0.174603 | 2(Loss) | true |
| Glaze | 12930.3 | 0.0567822 | 138.788ms | 18245 | 80 | 46.7074 | 1345.66 | 0.103215 | 0.187603 | 3(Loss) | true |
| simdjson (reflection) | 10809 | 0.219667 | 166.009ms | 18245 | 80 | 1000.32 | 1609.75 | 0.181376 | 0.22524 | 4(Loss) | true |
| simdjson (ondemand) | 10555.9 | 0.154316 | 168.832ms | 18245 | 80 | 517.623 | 1648.35 | 0.0819672 | 0.230607 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1343.85 | 0.0361636 | 89.1956ms | 1219 | 640 | 62.6365 | 865.072 | 0.0021675 | 1.78504 | 1(Win) | true |
| Jsonifier (two-stage) | 1223.49 | 0.079483 | 99.4624ms | 1219 | 40 | 22.8147 | 950.175 | 0.0271806 | 1.96276 | 2(Loss) | true |
| Glaze | 863.419 | 0.12575 | 140.418ms | 1219 | 80 | 229.336 | 1346.42 | 0.178568 | 2.81158 | 3(Loss) | true |
| simdjson (ondemand) | 817.244 | 0.138101 | 146.894ms | 1219 | 30 | 115.776 | 1422.5 | 0.11469 | 2.97312 | 4(Loss) | true |
| simdjson (reflection) | 804.16 | 0.0721397 | 153.145ms | 1219 | 160 | 174.017 | 1445.64 | 0.0229189 | 3.02403 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1530.22 | 0.0507303 | 85.0603ms | 1219 | 160 | 23.7659 | 759.712 | 0.661959 | 1.56198 | 1(Win) | true |
| Jsonifier (two-stage) | 1346.22 | 0.0803952 | 95.6887ms | 1219 | 40 | 19.2795 | 863.55 | 0.194553 | 1.7798 | 2(Loss) | true |
| Glaze | 1103.62 | 0.181136 | 116.605ms | 1219 | 40 | 145.625 | 1053.38 | 0.116158 | 2.18761 | 3(Loss) | true |
| simdjson (ondemand) | 1043.88 | 0.10551 | 125.784ms | 1219 | 80 | 110.454 | 1113.66 | 0.151757 | 2.31649 | 4(Loss) | true |
| simdjson (reflection) | 912.248 | 0.056259 | 150.896ms | 1219 | 320 | 164.481 | 1274.36 | 0.321674 | 2.65739 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1700.62 | 0.0542207 | 73.3243ms | 1251 | 320 | 46.2998 | 701.534 | 0.203092 | 1.40007 | 1(Win) | true |
| simdjson (reflection) | 1324.69 | 0.0621288 | 93.6703ms | 1251 | 80 | 25.0475 | 900.625 | 0.0527134 | 1.8127 | 2(Loss) | true |
| Glaze | 1110.48 | 0.0970757 | 107.337ms | 1181 | 30 | 29.0816 | 1014.23 | 0.0723565 | 2.17417 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1799.4 | 0.0978774 | 68.1441ms | 1251 | 40 | 16.8455 | 663.025 | 0.146837 | 1.31916 | 1(Win) | true |
| simdjson (reflection) | 1353.2 | 0.0354593 | 91.2251ms | 1251 | 160 | 15.6377 | 881.65 | 0.0354575 | 1.77249 | 2(Loss) | true |
| Glaze | 1147.51 | 0.0276714 | 102.442ms | 1181 | 320 | 23.6049 | 981.509 | 0.0105057 | 2.09874 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2049.8 | 0.0958002 | 104.808ms | 2157 | 40 | 36.9718 | 1003.55 | 0.10141 | 1.17491 | 1(Win) | true |
| Jsonifier | 1686.35 | 0.0960664 | 126.237ms | 2157 | 80 | 109.859 | 1219.84 | 0.0194736 | 1.43526 | 2(Loss) | true |
| simdjson (ondemand) | 1364.76 | 0.0423604 | 154.922ms | 2157 | 320 | 130.455 | 1507.28 | 0.0863805 | 1.78176 | 3(Loss) | true |
| simdjson (reflection) | 1359.06 | 0.131206 | 160.097ms | 2157 | 30 | 118.317 | 1513.6 | 0.940247 | 1.79034 | 4(Loss) | true |
| Glaze | 1319.92 | 0.0743135 | 164.664ms | 2157 | 160 | 214.616 | 1558.49 | 0.557514 | 1.84297 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2220.59 | 0.066084 | 104.237ms | 2157 | 80 | 29.9809 | 926.362 | 0.141483 | 1.08136 | 1(Win) | true |
| Jsonifier | 1968.35 | 0.0879783 | 117.21ms | 2157 | 40 | 33.8147 | 1045.08 | 0.0438373 | 1.22462 | 2(Loss) | true |
| simdjson (ondemand) | 1743.37 | 0.0588101 | 134.036ms | 2157 | 320 | 154.091 | 1179.94 | 0.0196022 | 1.38771 | 3(Loss) | true |
| Glaze | 1528.52 | 0.0703731 | 147.737ms | 2157 | 80 | 71.757 | 1345.8 | 0.113187 | 1.587 | 4(Loss) | true |
| simdjson (reflection) | 1516.8 | 0.261816 | 150.255ms | 2157 | 4890 | 61651.7 | 1356.19 | 0.086175 | 1.60006 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3201.54 | 0.0353143 | 79.634ms | 2566 | 640 | 46.6312 | 764.359 | 0.337199 | 0.745325 | 1(Win) | true |
| Glaze | 1874.66 | 0.0492842 | 133.035ms | 2507 | 160 | 63.2119 | 1275.36 | 0.0631777 | 1.2929 | 2(Loss) | true |
| simdjson (reflection) | 297.398 | 0.0627297 | 820.386ms | 2566 | 30 | 799.292 | 8228.47 | 0.182627 | 8.29679 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3283.61 | 0.0614905 | 79.6995ms | 2566 | 160 | 33.6006 | 745.256 | 0.121455 | 0.725653 | 1(Win) | true |
| Glaze | 2005.25 | 0.0614156 | 123.314ms | 2507 | 80 | 42.8962 | 1192.3 | 0.0377279 | 1.20647 | 2(Loss) | true |
| simdjson (reflection) | 298.599 | 0.385143 | 822.641ms | 2566 | 640 | 637616 | 8195.36 | 0.106635 | 8.26375 | 3(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3580.71 | 0.0473723 | 35.2171ms | 1219 | 1280 | 30.278 | 324.664 | 0.116331 | 0.634302 | 1(Win) | true |
| Jsonifier (two-stage) | 3382.92 | 0.0933773 | 36.7755ms | 1219 | 320 | 32.9501 | 343.647 | 0.000909355 | 0.675569 | 2(Loss) | true |
| Glaze | 3156.93 | 0.0706809 | 39.6028ms | 1219 | 320 | 21.6787 | 368.247 | 0.033107 | 0.72651 | 3(Loss) | true |
| simdjson (reflection) | 2793.28 | 0.141834 | 45.7395ms | 1219 | 80 | 27.8758 | 416.188 | 0.123293 | 0.829368 | 4(Loss) | true |
| simdjson (ondemand) | 2581.49 | 0.0740192 | 48.0633ms | 1219 | 30 | 3.33333 | 450.333 | 0.0148017 | 0.903527 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3742.66 | 0.0714341 | 33.8966ms | 1219 | 320 | 15.7546 | 310.616 | 0.0130806 | 0.604876 | 1(Win) | true |
| Glaze | 3640.01 | 0.147828 | 34.6967ms | 1219 | 80 | 17.8323 | 319.375 | 0.0313014 | 0.622211 | 2(Loss) | true |
| Jsonifier (two-stage) | 3432.58 | 0.0820588 | 36.7298ms | 1219 | 320 | 24.7154 | 338.675 | 0.0868104 | 0.664069 | 3(Loss) | true |
| simdjson (ondemand) | 2832.26 | 0.0610479 | 43.8062ms | 1219 | 320 | 20.0924 | 410.459 | 0.278634 | 0.817284 | 4(Loss) | true |
| simdjson (reflection) | 2629.19 | 0.0838601 | 45.7331ms | 1219 | 160 | 21.9986 | 442.163 | 0.226674 | 0.88348 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5185.22 | 0.142794 | 42.8056ms | 2157 | 640 | 205.382 | 396.719 | 0.21929 | 0.444979 | 1(Win) | true |
| Jsonifier (two-stage) | 5036.07 | 0.12248 | 43.7888ms | 2157 | 320 | 80.0931 | 408.469 | 0.123785 | 0.459097 | 2(Loss) | true |
| Glaze | 4374.66 | 0.18706 | 49.6285ms | 2157 | 40 | 30.9481 | 470.225 | 0.115061 | 0.533067 | 3(Loss) | true |
| simdjson (reflection) | 3966.98 | 0.131729 | 56.2251ms | 2157 | 40 | 18.6641 | 518.55 | 0.105953 | 0.590624 | 4(Loss) | true |
| simdjson (ondemand) | 3937.17 | 0.0461379 | 56.4637ms | 2157 | 320 | 18.595 | 522.475 | 0.122164 | 0.59521 | 5(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5422.99 | 0.144909 | 40.928ms | 2157 | 80 | 24.1715 | 379.325 | 0.0724447 | 0.423777 | 1(Win) | true |
| Jsonifier (two-stage) | 5182.45 | 0.0911207 | 42.7305ms | 2157 | 640 | 83.723 | 396.931 | 0.0669645 | 0.444875 | 2(Loss) | true |
| Glaze | 4848.59 | 0.0671693 | 45.5791ms | 2157 | 320 | 25.9873 | 424.262 | 0 | 0.478749 | 3(Loss) | true |
| simdjson (ondemand) | 4249.4 | 0.0362276 | 51.5973ms | 2157 | 1280 | 39.3671 | 484.086 | 0.315 | 0.549097 | 4(Loss) | true |
| simdjson (reflection) | 4152.63 | 0.31786 | 51.5947ms | 2157 | 30 | 74.3782 | 495.367 | 1.21643 | 0.566049 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3084.7 | 0.101374 | 110.017ms | 3450 | 80 | 93.5315 | 1066.61 | 0.211671 | 0.78196 | 1(Win) | true |
| Jsonifier (two-stage) | 2493.48 | 0.158276 | 136.959ms | 3450 | 80 | 348.937 | 1319.51 | 0.038825 | 0.972529 | 2(Loss) | true |
| simdjson (reflection) | 2407.5 | 0.0605755 | 141.171ms | 3450 | 640 | 438.611 | 1366.64 | 0.444777 | 1.00783 | 3(Loss) | true |
| simdjson (ondemand) | 2154.47 | 0.18636 | 154.933ms | 3450 | 80 | 647.968 | 1527.14 | 0.205029 | 1.12908 | 4(Loss) | true |
| Glaze | 1774 | 0.250366 | 191.11ms | 3450 | 4890 | 105437 | 1854.67 | 0.203002 | 1.37527 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3472.36 | 0.0545154 | 107.243ms | 3450 | 320 | 85.3844 | 947.534 | 0.0154984 | 0.692178 | 1(Win) | true |
| Jsonifier (two-stage) | 2813.26 | 0.209704 | 129.949ms | 3450 | 4890 | 29413.2 | 1169.52 | 0.100946 | 0.858893 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 2532.88 | 0.189103 | 142.278ms | 3450 | 80 | 482.721 | 1298.99 | 0.253724 | 0.956797 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 2529.23 | 0.286167 | 140.751ms | 3450 | 320 | 4434.58 | 1300.86 | 0.00672676 | 0.958172 | 3(Tie) | true |
| Glaze | 2085.43 | 0.249645 | 172.586ms | 3450 | 30 | 465.39 | 1577.7 | 0.790034 | 1.16683 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18366.8 | 0.396068 | 20.6516ms | 3450 | 80 | 40.272 | 179.137 | 0.0768156 | 0.114518 | 1(Win) | true |
| simdjson (reflection) | 14710.2 | 0.100579 | 25.0531ms | 3450 | 640 | 32.3888 | 223.666 | 0.0223598 | 0.148241 | 2(Loss) | true |
| Glaze | 5917.58 | 0.0907175 | 59.3195ms | 3450 | 320 | 81.4107 | 556 | 0.00337242 | 0.39796 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 17752.1 | 0.437904 | 20.5076ms | 3450 | 320 | 210.79 | 185.341 | 0.157052 | 0.117905 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 17639.3 | 0.490908 | 22.3184ms | 3450 | 40 | 33.5378 | 186.525 | 0.318214 | 0.119783 | 1(Tie) | true |
| Glaze | 7529.01 | 0.256137 | 49.2914ms | 3450 | 30 | 37.5862 | 437 | 0.0762195 | 0.30943 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3510.87 | 0.173258 | 125.295ms | 4321 | 30 | 124.064 | 1173.73 | 0.345277 | 0.689547 | 1(Win) | true |
| simdjson (reflection) | 2886.57 | 0.473923 | 151.782ms | 4321 | 1280 | 58591 | 1427.59 | 0.0120381 | 0.841713 | 2(Loss) | true |
| Jsonifier (two-stage) | 2773.61 | 0.108235 | 154.424ms | 4321 | 40 | 103.435 | 1485.72 | 0.17078 | 0.876371 | 3(Loss) | true |
| simdjson (ondemand) | 2625.78 | 0.195937 | 159.703ms | 4321 | 80 | 756.44 | 1569.38 | 0.66461 | 0.926984 | 4(Loss) | true |
| Glaze | 2025.67 | 0.0552672 | 211.691ms | 4321 | 80 | 101.124 | 2034.3 | 0.235398 | 1.20573 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3812.49 | 0.122769 | 126.219ms | 4321 | 80 | 140.87 | 1080.88 | 0.299781 | 0.632527 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 3216.13 | 0.175242 | 142.998ms | 4321 | 30 | 151.252 | 1281.3 | 0.0520576 | 0.754509 | 2(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3203.81 | 0.327181 | 148.179ms | 4321 | 40 | 708.384 | 1286.22 | 0.384375 | 0.757076 | 2(Tie) | true |
| simdjson (reflection) | 3169.27 | 0.309338 | 144.565ms | 4321 | 4890 | 79108.8 | 1300.24 | 0.0952476 | 0.764919 | 4(Loss) | true |
| Glaze | 2282.67 | 0.235165 | 193.387ms | 4321 | 2560 | 46139 | 1805.27 | 0.715904 | 1.06844 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16316.5 | 0.0556492 | 29.7236ms | 4654 | 1280 | 29.3311 | 272.02 | 0.168297 | 0.136538 | 1(Win) | true |
| Glaze | 5075.88 | 0.049363 | 90.1833ms | 4654 | 640 | 119.237 | 874.409 | 0.0436199 | 0.472236 | 2(Loss) | true |
| simdjson (reflection) | 612.246 | 0.080721 | 731.636ms | 4654 | 40 | 1369.73 | 7249.38 | 0.0479582 | 4.02886 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 18462.8 | 0.0785789 | 26.6502ms | 4654 | 640 | 22.8375 | 240.397 | 0.352218 | 0.11967 | 1(Win) | true |
| Glaze | 6003.42 | 0.102974 | 77.4133ms | 4654 | 160 | 92.7319 | 739.312 | 0.138835 | 0.398109 | 2(Loss) | true |
| simdjson (reflection) | 611.708 | 0.1882 | 736.512ms | 4654 | 2560 | 477358 | 7255.75 | 0.212427 | 4.03236 | 3(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8497.63 | 0.161533 | 41.9366ms | 3450 | 80 | 31.2935 | 387.188 | 0.170813 | 0.272022 | 1(Win) | true |
| simdjson (ondemand) | 6777.94 | 0.464291 | 54.4721ms | 3450 | 4890 | 24838.9 | 485.424 | 0.0731547 | 0.344886 | 2(Loss) | true |
| simdjson (reflection) | 6152.16 | 0.177794 | 54.5957ms | 3450 | 40 | 36.1641 | 534.8 | 0.0685145 | 0.381514 | 3(Loss) | true |
| Jsonifier | 4736.67 | 0.0577504 | 72.4615ms | 3450 | 160 | 25.7468 | 694.619 | 0.0656404 | 0.503565 | 4(Loss) | true |
| Glaze | 3429.29 | 0.135914 | 102.881ms | 3450 | 30 | 51.0126 | 959.433 | 0.0312587 | 0.702348 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8326.86 | 0.0733547 | 43.5938ms | 3450 | 320 | 26.8832 | 395.128 | 0.0577011 | 0.275786 | 1(Win) | true |
| simdjson (ondemand) | 7558.44 | 0.0480536 | 48.0375ms | 3450 | 640 | 28.0031 | 435.298 | 0.240991 | 0.307025 | 2(Loss) | true |
| simdjson (reflection) | 6645.98 | 0.0614875 | 55.6363ms | 3450 | 320 | 29.6513 | 495.062 | 0.108454 | 0.351902 | 3(Loss) | true |
| Jsonifier | 4737.54 | 0.0405557 | 72.5488ms | 3450 | 320 | 25.3855 | 694.491 | 0.0436662 | 0.501266 | 4(Loss) | true |
| Glaze | 3554.88 | 0.129793 | 98.8524ms | 3450 | 160 | 230.892 | 925.538 | 0.07962 | 0.676397 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 8925.64 | 0.0694377 | 49.3691ms | 4321 | 320 | 32.8875 | 461.684 | 0.0710208 | 0.26143 | 1(Win) | true |
| simdjson (ondemand) | 8074.12 | 0.104218 | 55.3789ms | 4321 | 160 | 45.2673 | 510.375 | 0.075867 | 0.291385 | 2(Loss) | true |
| simdjson (reflection) | 6966.74 | 0.0601471 | 61.6195ms | 4321 | 160 | 20.2516 | 591.5 | 0.252951 | 0.338563 | 3(Loss) | true |
| Jsonifier | 5069.29 | 0.105403 | 84.6778ms | 4321 | 30 | 22.0241 | 812.9 | 0.0409886 | 0.472522 | 4(Loss) | true |
| Glaze | 3666.9 | 0.0288781 | 114.982ms | 4321 | 320 | 33.7021 | 1123.79 | 0.035859 | 0.659172 | 5(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9616.3 | 0.112722 | 47.4452ms | 4321 | 160 | 37.3327 | 428.525 | 0 | 0.24186 | 1(Win) | true |
| simdjson (ondemand) | 8243.61 | 0.0826146 | 54.565ms | 4321 | 160 | 27.2877 | 499.881 | 0.0838401 | 0.28355 | 2(Loss) | true |
| simdjson (reflection) | 7131 | 0.112871 | 60.0728ms | 4321 | 80 | 34.0348 | 577.875 | 0.00432638 | 0.330337 | 3(Loss) | true |
| Jsonifier | 5255.4 | 0.0501764 | 84.3502ms | 4321 | 160 | 24.7671 | 784.112 | 0.00637704 | 0.455217 | 4(Loss) | true |
| Glaze | 3813.81 | 0.0657525 | 113.991ms | 4321 | 80 | 40.3797 | 1080.5 | 0.0624321 | 0.6326 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2951.65 | 0.139511 | 99.2097ms | 2889 | 30 | 50.8747 | 933.433 | 0.110825 | 0.816211 | 1(Win) | true |
| Jsonifier (two-stage) | 2064.36 | 0.233902 | 134.862ms | 2889 | 4890 | 47654.2 | 1334.63 | 1.39839 | 1.17502 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 1995.25 | 0.158424 | 142.033ms | 2889 | 80 | 382.854 | 1380.86 | 0.0153866 | 1.21693 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1989.52 | 0.0759032 | 144.429ms | 2889 | 80 | 88.391 | 1384.84 | 0.178135 | 1.22009 | 3(Tie) | true |
| simdjson (ondemand) | 1702.87 | 0.0848763 | 158.238ms | 2889 | 40 | 75.4333 | 1617.95 | 0.0958921 | 1.42866 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3179.56 | 0.156529 | 94.5486ms | 2889 | 40 | 73.5891 | 866.525 | 0.0201915 | 0.75437 | 1(Win) | true |
| Jsonifier (two-stage) | 2364.21 | 0.426747 | 124.506ms | 2889 | 2560 | 63314.8 | 1165.37 | 0.0889822 | 1.02375 | 2(Loss) | true |
| Glaze | 2141.38 | 0.144929 | 141.378ms | 2889 | 160 | 556.335 | 1286.63 | 0.0315647 | 1.13162 | 3(Loss) | true |
| simdjson (reflection) | 2089.03 | 0.177872 | 141.759ms | 2889 | 80 | 440.263 | 1318.88 | 0.0853728 | 1.16025 | 4(Loss) | true |
| simdjson (ondemand) | 1905.91 | 0.338588 | 152.092ms | 2889 | 1280 | 30665 | 1445.59 | 0.274436 | 1.27516 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11576.1 | 0.266932 | 27.1608ms | 2963 | 80 | 33.9646 | 244.1 | 0.0920905 | 0.190267 | 1(Win) | true |
| simdjson (reflection) | 10010.5 | 0.0459226 | 30.927ms | 2963 | 2560 | 43.0177 | 282.279 | 0.0557372 | 0.223713 | 2(Loss) | true |
| Glaze | 5222.63 | 0.189524 | 57.7131ms | 2963 | 160 | 168.242 | 541.056 | 0.0727214 | 0.450124 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14753.4 | 0.200985 | 21.8414ms | 2963 | 160 | 23.7097 | 191.531 | 0.127426 | 0.144642 | 1(Win) | true |
| simdjson (reflection) | 13138.6 | 0.13645 | 24.3608ms | 2963 | 320 | 27.5591 | 215.072 | 0.0653424 | 0.1652 | 2(Loss) | true |
| Glaze | 5854.86 | 0.0613738 | 51.5276ms | 2963 | 320 | 28.0768 | 482.631 | 0.0866887 | 0.399728 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3040.43 | 0.183279 | 127.153ms | 3808 | 30 | 143.771 | 1194.43 | 0.00558114 | 0.795641 | 1(Win) | true |
| Jsonifier (two-stage) | 2522.76 | 0.289394 | 148.696ms | 3808 | 4890 | 84865.3 | 1439.53 | 0.198188 | 0.962113 | 2(Loss) | true |
| simdjson (reflection) | 2471.72 | 0.138357 | 153.351ms | 3808 | 160 | 661.173 | 1469.26 | 0.132969 | 0.982824 | 3(Loss) | true |
| simdjson (ondemand) | 2189.53 | 0.0331817 | 221.097ms | 3808 | 320 | 96.9263 | 1658.62 | 1.17048 | 1.11208 | 4(Loss) | true |
| Glaze | 2074.58 | 0.0557991 | 178.597ms | 3808 | 160 | 152.654 | 1750.52 | 0.071713 | 1.17435 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3301 | 0.117017 | 120.246ms | 3808 | 80 | 132.585 | 1100.15 | 0.136531 | 0.731555 | 1(Win) | true |
| Jsonifier (two-stage) | 2887.56 | 0.42398 | 135.506ms | 3808 | 30 | 852.989 | 1257.67 | 0.256431 | 0.839785 | 2(Loss) | true |
| simdjson (reflection) | 2574.23 | 0.178162 | 148.746ms | 3808 | 80 | 505.38 | 1410.75 | 0.307399 | 0.94264 | 3(Loss) | true |
| Glaze | 2356.19 | 0.141092 | 167.016ms | 3808 | 30 | 141.872 | 1541.3 | 0.263152 | 1.03233 | 4(Loss) | true |
| simdjson (ondemand) | 2311.88 | 0.0598114 | 197.881ms | 3808 | 80 | 70.6188 | 1570.84 | 0.0834844 | 1.05179 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9586.7 | 0.0705665 | 45.7327ms | 4300 | 640 | 58.3145 | 427.759 | 0.140798 | 0.241477 | 1(Win) | true |
| Glaze | 3867.4 | 0.176872 | 111.828ms | 4300 | 40 | 140.695 | 1060.35 | 0.00785966 | 0.623523 | 2(Loss) | true |
| simdjson (reflection) | 600 | 0.131763 | 692.732ms | 4300 | 30 | 2432.99 | 6834.67 | 0.0784597 | 4.10997 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11581.9 | 0.110602 | 38.3505ms | 4300 | 320 | 49.0736 | 354.069 | 0.114869 | 0.197225 | 1(Win) | true |
| Glaze | 4477.34 | 0.134734 | 94.9272ms | 4300 | 40 | 60.9128 | 915.9 | 0.196143 | 0.536169 | 2(Loss) | true |
| simdjson (reflection) | 626.849 | 0.110212 | 683.219ms | 4300 | 40 | 2079.35 | 6541.93 | 0.138147 | 3.9334 | 3(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7959.17 | 0.130478 | 40.9233ms | 2889 | 160 | 32.6401 | 346.163 | 0.296983 | 0.286044 | 1(Win) | true |
| simdjson (ondemand) | 6839.71 | 0.0642117 | 43.0138ms | 2889 | 320 | 21.4091 | 402.819 | 0.0217266 | 0.338033 | 2(Loss) | true |
| simdjson (reflection) | 6339.87 | 0.0364688 | 46.7309ms | 2889 | 1280 | 32.1504 | 434.577 | 0.0779021 | 0.365637 | 3(Loss) | true |
| Jsonifier | 4229.04 | 0.196732 | 67.6731ms | 2889 | 80 | 131.418 | 651.487 | 0.113074 | 0.560536 | 4(Loss) | true |
| Glaze | 2731.61 | 0.0880861 | 108.025ms | 2889 | 80 | 63.1487 | 1008.62 | 0.0371655 | 0.884709 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 7872.88 | 0.169986 | 38.023ms | 2889 | 160 | 56.6207 | 349.956 | 0.191461 | 0.289977 | 1(Win) | true |
| simdjson (ondemand) | 7053.07 | 0.709718 | 42.3629ms | 2889 | 30 | 230.585 | 390.633 | 1.18054 | 0.327207 | 2(Loss) | true |
| simdjson (reflection) | 6722.37 | 0.193774 | 55.7605ms | 2889 | 80 | 50.4582 | 409.85 | 0.243398 | 0.343531 | 3(Loss) | true |
| Jsonifier | 4487.57 | 0.0333465 | 65.0393ms | 2889 | 640 | 26.8258 | 613.955 | 0.1116 | 0.527945 | 4(Loss) | true |
| Glaze | 2712.04 | 0.141458 | 108.049ms | 2889 | 30 | 61.9552 | 1015.9 | 0.174205 | 0.889108 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9229.83 | 0.177075 | 42.0934ms | 3808 | 80 | 38.834 | 393.462 | 0.0286005 | 0.250959 | 1(Win) | true |
| simdjson (ondemand) | 8309.8 | 0.152959 | 46.5845ms | 3808 | 160 | 71.4962 | 437.025 | 0.00572017 | 0.280328 | 2(Loss) | true |
| simdjson (reflection) | 7324.8 | 0.119999 | 53.6427ms | 3808 | 320 | 113.268 | 495.794 | 0.102005 | 0.319052 | 3(Loss) | true |
| Jsonifier | 5541.32 | 0.0480062 | 68.8062ms | 3808 | 320 | 31.6747 | 655.366 | 0.00905901 | 0.429087 | 4(Loss) | true |
| Glaze | 2973.42 | 0.0719335 | 126.593ms | 3808 | 80 | 61.7494 | 1221.35 | 0.0409551 | 0.814259 | 5(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9096.46 | 0.0794296 | 43.2945ms | 3808 | 320 | 32.1783 | 399.231 | 0.106341 | 0.25304 | 1(Win) | true |
| simdjson (ondemand) | 7920.48 | 0.164054 | 49.4347ms | 3808 | 160 | 90.5283 | 458.506 | 0.0640257 | 0.29417 | 2(Loss) | true |
| simdjson (reflection) | 7396.32 | 0.236863 | 52.1548ms | 3808 | 40 | 54.1026 | 491 | 0.0271481 | 0.315927 | 3(Loss) | true |
| Jsonifier | 5596.43 | 0.0350262 | 68.5521ms | 3808 | 640 | 33.0628 | 648.913 | 0.0298487 | 0.425098 | 4(Loss) | true |
| Glaze | 2931.16 | 0.12569 | 126.849ms | 3808 | 320 | 776.001 | 1238.96 | 0.199617 | 0.826044 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4046.03 | 0.129637 | 113.46ms | 4557 | 80 | 155.114 | 1074.11 | 0.485246 | 0.596006 | 1(Win) | true |
| simdjson (reflection) | 2694.4 | 0.257954 | 158.8ms | 4557 | 80 | 1384.87 | 1612.94 | 0.109153 | 0.90296 | 2(Loss) | true |
| simdjson (ondemand) | 2671.52 | 0.104376 | 164.126ms | 4557 | 40 | 115.321 | 1626.75 | 0.250383 | 0.911022 | 3(Loss) | true |
| Jsonifier (two-stage) | 2544.75 | 0.425474 | 171.756ms | 4557 | 2560 | 135161 | 1707.79 | 0.0984286 | 0.956965 | 4(Loss) | true |
| Glaze | 2113.13 | 0.0710781 | 211.656ms | 4557 | 80 | 170.949 | 2056.61 | 0.169863 | 1.15557 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5596.41 | 0.085823 | 92.5043ms | 4557 | 160 | 71.0667 | 776.55 | 0.195997 | 0.427319 | 1(Win) | true |
| simdjson (reflection) | 3168.1 | 0.232391 | 181.594ms | 4557 | 30 | 304.875 | 1371.77 | 0.0461479 | 0.76603 | 2(Loss) | true |
| Jsonifier (two-stage) | 3122.11 | 0.399507 | 152.853ms | 4557 | 2560 | 79168.1 | 1391.97 | 0.0260489 | 0.777137 | 3(Loss) | true |
| simdjson (ondemand) | 2926.22 | 0.312912 | 162.213ms | 4557 | 4890 | 105608 | 1485.15 | 0.142845 | 0.829856 | 4(Loss) | true |
| Glaze | 2495.74 | 0.552106 | 181.455ms | 4557 | 640 | 59154.3 | 1741.33 | 0.000179461 | 0.976509 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21805.9 | 0.0956103 | 23.3086ms | 4743 | 1280 | 50.3474 | 207.434 | 0.225353 | 0.0987877 | 1(Win) | true |
| simdjson (reflection) | 18786.1 | 0.0598742 | 26.6186ms | 4743 | 2560 | 53.2051 | 240.778 | 0.0389211 | 0.117416 | 2(Loss) | true |
| Glaze | 6501.82 | 0.100297 | 72.901ms | 4743 | 160 | 77.8993 | 695.694 | 0.092448 | 0.366439 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26049.9 | 0.108493 | 19.7693ms | 4743 | 640 | 22.713 | 173.639 | 0.0171002 | 0.0809206 | 1(Win) | true |
| simdjson (reflection) | 21768.9 | 0.0844941 | 23.4675ms | 4743 | 640 | 19.7272 | 207.786 | 0.226858 | 0.0993553 | 2(Loss) | true |
| Glaze | 9297.83 | 0.04343 | 52.867ms | 4743 | 640 | 28.5695 | 486.488 | 0.00256951 | 0.252183 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3783.36 | 0.160736 | 137.369ms | 5312 | 30 | 138.966 | 1339 | 0.22205 | 0.640688 | 1(Win) | true |
| simdjson (ondemand) | 3061.22 | 0.131969 | 168.706ms | 5312 | 30 | 143.085 | 1654.87 | 0.160882 | 0.794547 | 2(Loss) | true |
| simdjson (reflection) | 2969.53 | 0.26084 | 172.902ms | 5312 | 30 | 594.033 | 1705.97 | 0.435661 | 0.820482 | 3(Loss) | true |
| Jsonifier (two-stage) | 2533.4 | 0.229071 | 245.476ms | 5312 | 80 | 1678.56 | 1999.65 | 0.102413 | 0.963677 | 4(Loss) | true |
| Glaze | 2324.82 | 0.389325 | 261.421ms | 5312 | 640 | 46062 | 2179.06 | 0.234595 | 1.05133 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4938.5 | 0.129676 | 118.053ms | 5312 | 40 | 70.7795 | 1025.8 | 0.110361 | 0.488333 | 1(Win) | true |
| simdjson (reflection) | 3613.09 | 0.21739 | 162.644ms | 5312 | 30 | 278.714 | 1402.1 | 0.0237795 | 0.672007 | 2(Loss) | true |
| simdjson (ondemand) | 3372.03 | 0.111625 | 165.002ms | 5312 | 30 | 84.3678 | 1502.33 | 0.079812 | 0.720313 | 3(Loss) | true |
| Jsonifier (two-stage) | 3001.74 | 0.399068 | 186.401ms | 5312 | 2560 | 116119 | 1687.66 | 0.408379 | 0.81144 | 4(Loss) | true |
| Glaze | 2896.26 | 0.0413338 | 202.214ms | 5312 | 160 | 83.6321 | 1749.12 | 0.156752 | 0.842232 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20241.1 | 0.198447 | 31.2162ms | 5865 | 320 | 96.2295 | 276.334 | 0.453265 | 0.110532 | 1(Win) | true |
| Glaze | 4454.75 | 0.0869267 | 126.57ms | 5865 | 160 | 190.597 | 1255.58 | 0.0343348 | 0.543481 | 2(Loss) | true |
| simdjson (reflection) | 742.793 | 0.284562 | 763.099ms | 5865 | 640 | 293855 | 7530.1 | 0.207505 | 3.32113 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23763.4 | 0.336629 | 26.1767ms | 5865 | 40 | 25.1122 | 235.375 | 0.123762 | 0.0927408 | 1(Win) | true |
| Glaze | 7020.64 | 0.0696088 | 81.8143ms | 5865 | 160 | 49.2075 | 796.694 | 0.217778 | 0.340855 | 2(Loss) | true |
| simdjson (reflection) | 738.765 | 0.0554099 | 761.397ms | 5865 | 40 | 703.977 | 7571.15 | 0.136517 | 3.3391 | 3(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 9885.27 | 0.200351 | 46.4147ms | 4557 | 30 | 23.2747 | 439.633 | 0.0833333 | 0.235052 | 1(Win) | true |
| simdjson (reflection) | 8712.48 | 0.086647 | 51.9428ms | 4557 | 320 | 59.7766 | 498.812 | 0.00250589 | 0.26837 | 2(Loss) | true |
| simdjson (ondemand) | 8513.17 | 0.0576784 | 54.6906ms | 4557 | 320 | 27.7429 | 510.491 | 0.0923502 | 0.275869 | 3(Loss) | true |
| Jsonifier | 6577.21 | 0.0854667 | 69.6ms | 4557 | 40 | 12.7564 | 660.75 | 0.0378215 | 0.361131 | 4(Loss) | true |
| Glaze | 5774.45 | 0.0287259 | 77.7205ms | 4557 | 640 | 29.9132 | 752.608 | 0.0620373 | 0.413407 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10279.7 | 0.0602247 | 45.8186ms | 4557 | 320 | 20.7443 | 422.766 | 0.0569493 | 0.22526 | 1(Win) | true |
| simdjson (reflection) | 9610.56 | 0.0538151 | 48.7387ms | 4557 | 320 | 18.9505 | 452.2 | 0.0387147 | 0.242094 | 2(Loss) | true |
| simdjson (ondemand) | 8915.4 | 0.0558976 | 52.797ms | 4557 | 640 | 47.5163 | 487.459 | 0.0134608 | 0.26204 | 3(Loss) | true |
| Jsonifier | 6726.02 | 0.0432791 | 68.9036ms | 4557 | 320 | 25.0235 | 646.131 | 0.0918087 | 0.352997 | 4(Loss) | true |
| Glaze | 5807.59 | 0.0559808 | 78.8007ms | 4557 | 160 | 28.0778 | 748.312 | 0.0100215 | 0.410882 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10275.5 | 0.0411844 | 51.9341ms | 5312 | 640 | 26.3849 | 493.009 | 0.0152104 | 0.227961 | 1(Win) | true |
| simdjson (reflection) | 9666.05 | 0.0952796 | 55.5884ms | 5312 | 160 | 39.8968 | 524.094 | 0.223502 | 0.242599 | 2(Loss) | true |
| simdjson (ondemand) | 9404.19 | 0.0918493 | 55.4513ms | 5312 | 80 | 19.5847 | 538.688 | 0.0672479 | 0.249911 | 3(Loss) | true |
| Jsonifier | 6993.74 | 0.0841871 | 75.583ms | 5312 | 80 | 29.7494 | 724.35 | 0.172271 | 0.341004 | 4(Loss) | true |
| Glaze | 5371.84 | 0.0845475 | 96.4394ms | 5312 | 80 | 50.8582 | 943.05 | 0.0132566 | 0.448209 | 5(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 10678.3 | 0.0611874 | 51.5308ms | 5312 | 320 | 26.9641 | 474.413 | 0.0553622 | 0.218802 | 1(Win) | true |
| simdjson (reflection) | 9995.15 | 0.0760914 | 54.2535ms | 5312 | 160 | 23.7973 | 506.837 | 0.0837831 | 0.234074 | 2(Loss) | true |
| simdjson (ondemand) | 9891.23 | 0.101529 | 55.3175ms | 5312 | 80 | 21.6315 | 512.163 | 0.129521 | 0.237484 | 3(Loss) | true |
| Jsonifier | 7176.47 | 0.0409676 | 74.2408ms | 5312 | 320 | 26.7623 | 705.906 | 0.0566327 | 0.332029 | 4(Loss) | true |
| Glaze | 5636.86 | 0.0723011 | 94.1368ms | 5312 | 80 | 33.7771 | 898.712 | 0.129185 | 0.425934 | 5(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26046.4 | 0.237624 | 1738.35ms | 466906 | 640 | 1.05614e+06 | 17095.5 | 0.145632 | 0.0948748 | 1(Win) | true |
| simdjson (ondemand) | 16847.9 | 0.118074 | 2669.25ms | 466906 | 2560 | 2.49299e+06 | 26429.2 | 0.0726561 | 0.146761 | 2(Loss) | true |
| Glaze | 2467.67 | 0.323366 | 8921.66ms | 466906 | 30 | 1.0214e+07 | 180444 | 0.263486 | 1.00311 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26632 | 0.286619 | 1691.27ms | 466906 | 640 | 1.46974e+06 | 16719.6 | 0.1541 | 0.092806 | 1(Win) | true |
| simdjson (ondemand) | 17082.4 | 0.106979 | 2693.75ms | 466906 | 2560 | 1.99067e+06 | 26066.4 | 0.334203 | 0.144776 | 2(Loss) | true |
| Glaze | 2536.03 | 0.0733056 | 9004.03ms | 466906 | 1280 | 2.12048e+07 | 175580 | 0.32882 | 0.976042 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5331.55 | 0.44853 | 6826.88ms | 699405 | 30 | 9.44616e+06 | 125105 | 0.0765702 | 0.464256 | 1(Win) | true |
| Glaze | 3515.96 | 0.269954 | 9947.6ms | 699405 | 30 | 7.86811e+06 | 189708 | 0.141106 | 0.704026 | 2(Loss) | true |
| simdjson (ondemand) | 2830.22 | 0.296758 | 6622.4ms | 767297 | 80 | 4.70957e+07 | 258549 | 1.11422 | 0.874615 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5022.27 | 0.151078 | 6719.87ms | 699405 | 2560 | 1.03062e+08 | 132809 | 0.113973 | 0.492853 | 1(Win) | true |
| Glaze | 3402.59 | 0.412577 | 10061.8ms | 699405 | 30 | 1.96233e+07 | 196029 | 0.536578 | 0.727514 | 2(Loss) | true |
| simdjson (ondemand) | 2887.37 | 0.15533 | 6603.71ms | 767297 | 320 | 4.95884e+07 | 253431 | 0.277755 | 0.857311 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5502.51 | 0.0980421 | 5748.86ms | 631514 | 640 | 7.3697e+06 | 109452 | 0.948484 | 0.449829 | 1(Win) | true |
| Glaze | 2359.76 | 0.184928 | 6578.72ms | 631514 | 80 | 1.78207e+07 | 255221 | 0.194469 | 1.04907 | 2(Loss) | true |
