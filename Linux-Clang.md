# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1020-azure using the Clang 24.0.0 compiler).  

Latest results: (Nov 30, 2026)
#### Here are the commits we used:
----
| Jsonifier: [b2e57bf](https://github.com/nihilai-collective/Jsonifier/commit/b2e57bf)  
| Glaze: [283c9664](https://github.com/stephenberry/glaze/commit/283c9664)  
| simdjson: [6584ccc9c](https://github.com/simdjson/simdjson/commit/6584ccc9c)  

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
* **Key Traversal Order:** Standard tests go in key order, `Reverse` tests go backwards, which hits single-pass forward-only decoders (simdjson On Demand) with an $O(N^2)$ penalty that hash/DOM-indexed ones dodge.

##### A Few Details
* **simdjson (ondemand):** Includes the harness mapping layer (`include/common.hpp`). On MSVC it uses `find_field` / `find_field_unordered` instead, because of some pretty severe compiler overhead when instantiating `object::for_each`.
* **simdjson (reflection):** Not in this run, since this toolchain does not support P2996 static reflection yet.
* **Jsonifier:** We test both the fused scalar structural iteration and the two-stage indexing. The Partial tests always use two-stage parsing.
* **Summary Rows:** `*(combined)` rows are the best rank across each library's variants, they don't sum with the per-test rows.

---
*Generated with BenchmarkSuite commit: [23af44c](https://github.com/nihilai-collective/benchmarksuite/commit/23af44c)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1574.74 | 0.159007 | 55.2661ms | 905 | 40 | 30.3788 | 548.075 | 0.144237 | 1.49815 | 1(Win) | true |
| Glaze | 1447.99 | 0.0954532 | 65.0162ms | 905 | 80 | 25.8962 | 596.05 | 0.020967 | 1.6317 | 2(Loss) | true |
| simdjson (ondemand) | 369.108 | 0.0662888 | 225.48ms | 905 | 40 | 96.1019 | 2338.28 | 0.104531 | 6.62782 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1833.99 | 0.105227 | 51.9188ms | 905 | 160 | 39.2352 | 470.6 | 0.322435 | 1.27313 | 1(Win) | true |
| Glaze | 1455.99 | 0.100342 | 62.8195ms | 905 | 80 | 28.3032 | 592.775 | 0.0210828 | 1.62588 | 2(Loss) | true |
| simdjson (ondemand) | 400.669 | 0.223912 | 220.471ms | 905 | 2560 | 59555.5 | 2154.09 | 0.171462 | 6.10248 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2075.14 | 0.247491 | 45.7895ms | 905 | 80 | 84.7644 | 415.913 | 0.11735 | 1.11815 | 1(Win) | true |
| Glaze | 196.991 | 0.0758825 | 446.782ms | 905 | 30 | 331.597 | 4381.3 | 0.068426 | 12.4895 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3250.75 | 0.595474 | 33.8724ms | 905 | 320 | 799.843 | 265.5 | 0.216104 | 0.681347 | 1(Win) | true |
| Glaze | 939.881 | 0.0704343 | 115.537ms | 905 | 160 | 66.933 | 918.281 | 0.232909 | 2.55594 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1210.18 | 0.0912478 | 145.635ms | 1811 | 320 | 542.665 | 1427.15 | 0.101485 | 2.00693 | 1(Win) | true |
| Glaze | 849.772 | 0.0816072 | 213.528ms | 1811 | 30 | 82.5299 | 2032.43 | 0.0164034 | 2.87465 | 2(Loss) | true |
| simdjson (ondemand) | 429.858 | 0.13153 | 406.377ms | 1811 | 40 | 1117.11 | 4017.85 | 0.278284 | 5.72182 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1309.89 | 0.054203 | 136.889ms | 1811 | 80 | 40.8606 | 1318.51 | 0.0180095 | 1.85017 | 1(Win) | true |
| Glaze | 882.301 | 0.0796261 | 200.94ms | 1811 | 40 | 97.1795 | 1957.5 | 0.230415 | 2.76721 | 2(Loss) | true |
| simdjson (ondemand) | 430.813 | 0.361138 | 402.868ms | 1811 | 1280 | 268296 | 4008.94 | 0.0756135 | 5.70684 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 362.115 | 0.232295 | 528.017ms | 1997 | 2560 | 382107 | 5259.35 | 0.128984 | 6.80174 | 1(Win) | true |
| Glaze | 269.417 | 0.0622866 | 637.237ms | 1798 | 80 | 1257.22 | 6364.51 | 0.152443 | 9.15074 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 850.572 | 0.0773243 | 232.31ms | 1997 | 30 | 89.9264 | 2239.07 | 0.0700186 | 2.87687 | 1(Win) | true |
| Glaze | 563.408 | 0.0876727 | 315.884ms | 1798 | 160 | 1139.16 | 3043.46 | 0.153577 | 4.35482 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1487.5 | 0.129238 | 88.7532ms | 1313 | 40 | 47.3436 | 841.8 | 0.0593613 | 1.61034 | 1(Win) | true |
| Glaze | 895.391 | 0.0731108 | 144.211ms | 1313 | 30 | 31.3609 | 1398.47 | 0.0428857 | 2.70952 | 2(Loss) | true |
| simdjson (ondemand) | 319.04 | 0.0395049 | 394.379ms | 1313 | 80 | 192.323 | 3924.82 | 0.943251 | 7.70318 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1604.43 | 0.0981786 | 82.0349ms | 1313 | 40 | 23.4846 | 780.45 | 0.117592 | 1.48753 | 1(Win) | true |
| Glaze | 929.309 | 0.0673809 | 137.321ms | 1313 | 80 | 65.9437 | 1347.42 | 0.118604 | 2.60933 | 2(Loss) | true |
| simdjson (ondemand) | 348.98 | 0.045753 | 362.317ms | 1313 | 30 | 80.8517 | 3588.1 | 0.000928988 | 7.03826 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 307.133 | 0.307832 | 407.737ms | 1313 | 1280 | 201611 | 4076.98 | 0.53852 | 8.00683 | 1(Win) | true |
| Glaze | 282.132 | 0.378452 | 453.131ms | 1313 | 320 | 90280.5 | 4438.25 | 0.300452 | 8.72224 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1769.53 | 0.0711638 | 78.8911ms | 1313 | 640 | 162.298 | 707.633 | 0.246913 | 1.34373 | 1(Win) | true |
| Glaze | 1098.9 | 0.167388 | 130.867ms | 1313 | 80 | 291.037 | 1139.47 | 0.0635853 | 2.19919 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1293.73 | 0.0670735 | 315.674ms | 4215 | 80 | 347.458 | 3107.1 | 0.0515215 | 1.89661 | 1(Win) | true |
| Glaze | 932.669 | 0.383734 | 434.601ms | 4215 | 1280 | 350116 | 4309.93 | 0.435535 | 2.63742 | 2(Loss) | true |
| simdjson (ondemand) | 766.144 | 0.54169 | 530.91ms | 4215 | 640 | 516959 | 5246.71 | 0.364678 | 3.21463 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1865.55 | 0.377404 | 259.222ms | 4215 | 2560 | 169292 | 2154.72 | 0.107147 | 1.31027 | 1(Win) | true |
| Glaze | 1225.07 | 0.0697491 | 375.383ms | 4215 | 40 | 209.512 | 3281.22 | 0.251299 | 2.00396 | 2(Loss) | true |
| simdjson (ondemand) | 926.928 | 0.140179 | 476.041ms | 4215 | 40 | 1478.19 | 4336.62 | 0.163797 | 2.65412 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1657.64 | 0.163032 | 246.899ms | 4215 | 4890 | 76430.6 | 2424.98 | 0.127436 | 1.47684 | 1(Win) | true |
| Glaze | 849.453 | 0.0701383 | 469.019ms | 4215 | 40 | 440.644 | 4732.15 | 0.239718 | 2.8973 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5623.19 | 0.0814435 | 82.8143ms | 4215 | 80 | 27.1165 | 714.85 | 0 | 0.423431 | 1(Win) | true |
| Glaze | 2061.38 | 0.0748414 | 200.75ms | 4215 | 160 | 340.786 | 1950.02 | 0.428426 | 1.1836 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1529.11 | 0.506105 | 77.6648ms | 1213 | 80 | 1172.78 | 756.525 | 0.0858454 | 1.56062 | 1(Win) | true |
| Glaze | 868.633 | 0.358756 | 134.232ms | 1213 | 4890 | 111624 | 1331.76 | 0.0955351 | 2.79116 | 2(Loss) | true |
| simdjson (ondemand) | 292.002 | 0.102367 | 398.011ms | 1213 | 80 | 1315.7 | 3961.64 | 0.0919025 | 8.41884 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1647.79 | 0.142359 | 71.7414ms | 1213 | 30 | 29.9644 | 702.033 | 0.0379993 | 1.44037 | 1(Win) | true |
| Glaze | 961.407 | 0.0262155 | 124.941ms | 1213 | 320 | 31.8401 | 1203.24 | 0.0540498 | 2.51654 | 2(Loss) | true |
| simdjson (ondemand) | 294.705 | 0.236893 | 390.285ms | 1213 | 30 | 2594.01 | 3925.3 | 0.0254823 | 8.34012 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 294.587 | 0.0874598 | 401.539ms | 1213 | 160 | 1887.26 | 3926.88 | 0.0332754 | 8.34292 | 1(Win) | true |
| Glaze | 241.724 | 0.122724 | 480.327ms | 1213 | 4890 | 168675 | 4785.64 | 0.436006 | 10.1824 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1805.73 | 0.330181 | 75.6901ms | 1213 | 640 | 2863.53 | 640.633 | 0.107187 | 1.31037 | 1(Win) | true |
| Glaze | 1013.72 | 0.238778 | 124.724ms | 1213 | 4890 | 36306.5 | 1141.15 | 0.129281 | 2.3825 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1652.55 | 0.122087 | 5448ms | 94653 | 640 | 2.84627e+06 | 54623.5 | 0.355171 | 1.49737 | 1(Win) | true |
| Jsonifier (two-stage) | 1396.92 | 0.129958 | 6379.07ms | 94653 | 4890 | 3.44863e+07 | 64619.6 | 0.0435114 | 1.7715 | 2(Loss) | true |
| Glaze | 1360.36 | 0.0961769 | 6660.04ms | 94653 | 4890 | 1.99166e+07 | 66356.3 | 0.685062 | 1.81917 | 3(Loss) | true |
| simdjson (ondemand) | 1037.52 | 0.0720481 | 8623.35ms | 94653 | 4890 | 1.92144e+07 | 87003.4 | 0.0776172 | 2.38545 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2545.86 | 0.18849 | 4812.24ms | 94653 | 4890 | 2.18416e+07 | 35456.8 | 0.172331 | 0.971732 | 1(Win) | true |
| Jsonifier (two-stage) | 1912.48 | 0.0929094 | 6065.51ms | 94653 | 2560 | 4.92304e+06 | 47199.5 | 0.400706 | 1.29375 | 2(Loss) | true |
| Glaze | 1849.6 | 0.0850188 | 6200.81ms | 94653 | 1280 | 2.20371e+06 | 48804.2 | 0.270693 | 1.33779 | 3(Loss) | true |
| simdjson (ondemand) | 1332.48 | 0.139315 | 8061.73ms | 94653 | 640 | 5.70061e+06 | 67744.2 | 0.20992 | 1.85722 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17541.6 | 0.343757 | 512.828ms | 94653 | 320 | 100134 | 5145.94 | 0.142913 | 0.140383 | 1(Win) | true |
| Glaze | 5150.07 | 0.0522712 | 1758.75ms | 94653 | 40 | 3357.59 | 17527.5 | 0.0248242 | 0.479961 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18260.8 | 0.0817341 | 512.21ms | 94653 | 40 | 652.974 | 4943.27 | 0.279563 | 0.134836 | 1(Win) | true |
| Glaze | 5849.01 | 0.141627 | 1554.69ms | 94653 | 2560 | 1.22303e+06 | 15433.1 | 0.0752509 | 0.422536 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1951.49 | 0.202631 | 6179.18ms | 124597 | 320 | 4.87128e+06 | 60889.4 | 0.28052 | 1.26809 | 1(Win) | true |
| Jsonifier (two-stage) | 1737.24 | 0.0713517 | 6936.66ms | 124597 | 2560 | 6.09744e+06 | 68398.9 | 0.174239 | 1.42452 | 2(Loss) | true |
| Glaze | 1584.54 | 0.119437 | 7488.55ms | 124597 | 320 | 2.56706e+06 | 74990.2 | 0.0724327 | 1.56187 | 3(Loss) | true |
| simdjson (ondemand) | 1355.48 | 0.207269 | 8819.89ms | 124597 | 320 | 1.05644e+07 | 87662.4 | 0.0985874 | 1.82589 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2677.13 | 0.243641 | 5786.54ms | 124597 | 1280 | 1.49688e+07 | 44385.1 | 0.155137 | 0.924235 | 1(Win) | true |
| Jsonifier (two-stage) | 2349.63 | 0.151119 | 6401.96ms | 124597 | 320 | 1.86898e+06 | 50571.8 | 0.157485 | 1.0531 | 2(Loss) | true |
| Glaze | 2072.91 | 0.564744 | 6921.69ms | 124597 | 80 | 8.38393e+06 | 57322.8 | 0.374533 | 1.19376 | 3(Loss) | true |
| simdjson (ondemand) | 1708.78 | 0.235236 | 8182.71ms | 124597 | 80 | 2.14064e+06 | 69538 | 0.0848278 | 1.44825 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17548.9 | 0.0973834 | 741.696ms | 136037 | 4890 | 253451 | 7392.78 | 0.182906 | 0.140567 | 1(Win) | true |
| Glaze | 5809.39 | 0.371386 | 2179.6ms | 136076 | 160 | 1.10122e+06 | 22338.3 | 0.517905 | 0.42564 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17789.7 | 0.10093 | 737.716ms | 136037 | 30 | 1625.32 | 7292.7 | 0.0365529 | 0.138654 | 1(Win) | true |
| Glaze | 6433.44 | 0.455353 | 2057.59ms | 136076 | 160 | 1.34987e+06 | 20171.5 | 0.248433 | 0.384308 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 814.951 | 0.262028 | 8233.55ms | 2251027 | 40 | 1.90569e+09 | 2.6342e+06 | 0.12272 | 3.03784 | 1(Win) | true |
| Jsonifier (two-stage) | 760.398 | 0.260832 | 8847.97ms | 2251027 | 40 | 2.16902e+09 | 2.82319e+06 | 0.28449 | 3.25585 | 2(Loss) | true |
| Glaze | 749.25 | 0.447792 | 8991.31ms | 2251027 | 80 | 1.3169e+10 | 2.86519e+06 | 0.302076 | 3.30431 | 3(Loss) | true |
| simdjson (ondemand) | 722.569 | 0.147806 | 9429.41ms | 2251027 | 40 | 7.71346e+08 | 2.97099e+06 | 0.0970357 | 3.42619 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 985.825 | 0.170285 | 8179.31ms | 2251027 | 40 | 5.50017e+08 | 2.17762e+06 | 0.561197 | 2.51135 | 1(Win) | true |
| Jsonifier (two-stage) | 907.164 | 0.109425 | 8647.96ms | 2251027 | 80 | 5.36427e+08 | 2.36644e+06 | 0.856487 | 2.72912 | 2(Loss) | true |
| Glaze | 875.554 | 0.150351 | 9138.03ms | 2251027 | 40 | 5.4359e+08 | 2.45187e+06 | 0.255074 | 2.82759 | 3(Loss) | true |
| simdjson (ondemand) | 831.224 | 0.340182 | 9492.47ms | 2251027 | 30 | 2.31564e+09 | 2.58263e+06 | 1.49789 | 2.97817 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1503.5 | 0.185436 | 8385.57ms | 2090326 | 30 | 1.81356e+08 | 1.3259e+06 | 0.18052 | 1.6466 | 1(Win) | true |
| Glaze | 929.05 | 0.0993287 | 6647.04ms | 2090234 | 160 | 7.26744e+08 | 2.14564e+06 | 0.0877765 | 2.66468 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1506.15 | 0.483146 | 8370.2ms | 2090326 | 30 | 1.22679e+09 | 1.32357e+06 | 0.0337939 | 1.64374 | 1(Win) | true |
| Glaze | 973.319 | 0.0688519 | 6405.88ms | 2090234 | 160 | 3.1815e+08 | 2.04805e+06 | 1.05318 | 2.5436 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1733.07 | 0.120004 | 9260.44ms | 5373214 | 80 | 1.0072e+09 | 2.95677e+06 | 0.205924 | 1.42853 | 1(Win) | true |
| Jsonifier | 1654.53 | 0.132649 | 9530.68ms | 5373214 | 40 | 6.75122e+08 | 3.09712e+06 | 0.518931 | 1.49624 | 2(Loss) | true |
| simdjson (ondemand) | 1634.75 | 0.0605254 | 9829.13ms | 5373214 | 160 | 5.75916e+08 | 3.1346e+06 | 1.27789 | 1.51445 | 3(Loss) | true |
| Glaze | 1438.54 | 0.13888 | 5333.52ms | 5373214 | 80 | 1.95792e+09 | 3.56215e+06 | 0.651825 | 1.72096 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2031.47 | 0.156475 | 9154.98ms | 5373214 | 30 | 4.67369e+08 | 2.52245e+06 | 0.105546 | 1.21869 | 1(Win) | true |
| Jsonifier | 1986.06 | 0.0889254 | 9377.28ms | 5373214 | 160 | 8.42282e+08 | 2.58014e+06 | 0.462605 | 1.24656 | 2(Loss) | true |
| simdjson (ondemand) | 1896.15 | 0.132262 | 9763.69ms | 5373214 | 40 | 5.11037e+08 | 2.70247e+06 | 0.0461766 | 1.3056 | 3(Loss) | true |
| Glaze | 1707.05 | 0.15162 | 5246.61ms | 5373214 | 40 | 8.28602e+08 | 3.00184e+06 | 1.08788 | 1.45025 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4430.79 | 0.142658 | 8939.69ms | 6661989 | 40 | 1.67377e+08 | 1.43391e+06 | 0.159772 | 0.558742 | 1(Win) | true |
| Glaze | 3171.91 | 0.266877 | 6376.03ms | 6661897 | 30 | 8.57234e+08 | 2.00299e+06 | 0.547869 | 0.780512 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4460.43 | 0.231222 | 9001.16ms | 6661989 | 160 | 1.73553e+09 | 1.42439e+06 | 1.32894 | 0.555016 | 1(Win) | true |
| Glaze | 3384.48 | 0.305876 | 5811.59ms | 6661897 | 160 | 5.275e+09 | 1.87718e+06 | 0.425443 | 0.731491 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2194.24 | 0.326168 | 5735.5ms | 500299 | 160 | 8.04808e+07 | 217443 | 0.273143 | 1.12806 | 1(Win) | true |
| Jsonifier (two-stage) | 1804.53 | 0.315326 | 6784.29ms | 500299 | 30 | 2.08531e+07 | 264402 | 0.331597 | 1.3717 | 2(Loss) | true |
| Glaze | 1513.4 | 0.170749 | 8265.68ms | 500299 | 320 | 9.27302e+07 | 315266 | 0.30392 | 1.63569 | 3(Loss) | true |
| simdjson (ondemand) | 1014.1 | 0.19494 | 6007.62ms | 500299 | 80 | 6.7296e+07 | 470489 | 0.0302864 | 2.4411 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2603.81 | 0.151138 | 5512.06ms | 500299 | 640 | 4.90868e+07 | 183240 | 0.0764833 | 0.950659 | 1(Win) | true |
| Jsonifier (two-stage) | 2162.19 | 0.0737104 | 6535.17ms | 500299 | 1280 | 3.38639e+07 | 220666 | 0.495683 | 1.14485 | 2(Loss) | true |
| Glaze | 1669.57 | 0.329689 | 8222.8ms | 500299 | 30 | 2.66307e+07 | 285776 | 0.268184 | 1.48274 | 3(Loss) | true |
| simdjson (ondemand) | 1128.87 | 0.230101 | 5790.39ms | 500299 | 30 | 2.83749e+07 | 422656 | 0.118561 | 2.19294 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6582.06 | 0.21517 | 7343.98ms | 500299 | 640 | 1.55697e+07 | 72488.3 | 0.114434 | 0.375979 | 1(Win) | true |
| Glaze | 3644.32 | 0.0940257 | 6750.7ms | 500299 | 1280 | 1.93968e+07 | 130922 | 0.498286 | 0.67915 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6537.96 | 0.257928 | 7483.64ms | 500299 | 320 | 1.13376e+07 | 72977.3 | 0.0300141 | 0.378521 | 1(Win) | true |
| Glaze | 3994.51 | 0.108305 | 6123.3ms | 500299 | 2560 | 4.28418e+07 | 119445 | 0.0280537 | 0.619646 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3757.32 | 0.336043 | 7632.79ms | 1151920 | 40 | 3.86134e+07 | 292378 | 0.126687 | 0.658807 | 1(Win) | true |
| Jsonifier | 3522.77 | 0.122621 | 8217.49ms | 1151920 | 320 | 4.67904e+07 | 311844 | 0.0669327 | 0.70269 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2195.49 | 0.0681273 | 6365.51ms | 1151920 | 640 | 7.43715e+07 | 500371 | 0.0277296 | 1.12757 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2188.21 | 0.162434 | 6306.96ms | 1151920 | 640 | 4.25598e+08 | 502033 | 0.0938476 | 1.13131 | 3(Tie) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4367.58 | 0.357707 | 7316.45ms | 1151920 | 160 | 1.29521e+08 | 251525 | 0.0609781 | 0.566778 | 1(Win) | true |
| Jsonifier | 3991.56 | 0.0650013 | 7948.6ms | 1151920 | 1280 | 4.0965e+07 | 275220 | 0.200551 | 0.620186 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2451.12 | 0.258005 | 6117.3ms | 1151920 | 40 | 5.34851e+07 | 448186 | 0.287932 | 1.00998 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2445.06 | 0.0895752 | 6133.9ms | 1151920 | 640 | 1.03663e+08 | 449297 | 0.461525 | 1.01249 | 3(Tie) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12064.7 | 0.116751 | 5799.09ms | 1439562 | 1280 | 2.25924e+07 | 113793 | 0.0145714 | 0.205156 | 1(Win) | true |
| Glaze | 4825.96 | 0.392886 | 7426.26ms | 1439584 | 40 | 4.99688e+07 | 284481 | 0.0348153 | 0.512925 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12124.1 | 0.135296 | 5807.6ms | 1439562 | 640 | 1.50214e+07 | 113235 | 0.129254 | 0.204146 | 1(Win) | true |
| Glaze | 5746.62 | 0.092719 | 6116.85ms | 1439584 | 1280 | 6.28053e+07 | 238904 | 0.51522 | 0.430768 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2304.55 | 0.160618 | 2404.06ms | 56369 | 1280 | 1.79684e+06 | 23326.7 | 0.0571191 | 1.07301 | 1(Win) | true |
| Jsonifier (two-stage) | 1830.05 | 0.0800932 | 2945.78ms | 56369 | 4890 | 2.70679e+06 | 29374.9 | 0.412378 | 1.35154 | 2(Loss) | true |
| Glaze | 1488.37 | 0.308788 | 3592.94ms | 56369 | 160 | 1.99022e+06 | 36118.6 | 0.0207346 | 1.6621 | 3(Loss) | true |
| simdjson (ondemand) | 790.149 | 0.0858439 | 6807.73ms | 56369 | 2560 | 8.73216e+06 | 68034.8 | 0.0115449 | 3.13198 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3054.75 | 0.211535 | 2131.45ms | 56369 | 640 | 886902 | 17598.1 | 0.115123 | 0.809206 | 1(Win) | true |
| Jsonifier (two-stage) | 2415.76 | 0.126717 | 2576.2ms | 56369 | 2560 | 2.03554e+06 | 22252.9 | 0.104662 | 1.02353 | 2(Loss) | true |
| Glaze | 1921.94 | 0.101045 | 3134.29ms | 56369 | 2560 | 2.04487e+06 | 27970.5 | 0.0495676 | 1.28691 | 3(Loss) | true |
| simdjson (ondemand) | 886.334 | 0.0824701 | 6432.32ms | 56369 | 4890 | 1.22346e+07 | 60651.7 | 0.0795788 | 2.79189 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14327 | 0.106764 | 384.544ms | 56369 | 80 | 1283.83 | 3752.19 | 0.0997079 | 0.171548 | 1(Win) | true |
| Glaze | 3620.41 | 0.186865 | 1495.4ms | 56369 | 640 | 492721 | 14848.5 | 0.581839 | 0.682596 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14431 | 0.129796 | 376.666ms | 56369 | 4890 | 114320 | 3725.16 | 0.012691 | 0.170288 | 1(Win) | true |
| Glaze | 3917.65 | 0.395909 | 1406.79ms | 56369 | 320 | 944433 | 13721.9 | 0.37531 | 0.630702 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2636.57 | 0.100513 | 3023.04ms | 83958 | 2560 | 2.38524e+06 | 30368.5 | 0.193086 | 0.938103 | 1(Win) | true |
| Jsonifier (two-stage) | 2580.91 | 0.0744902 | 3120.81ms | 83958 | 4890 | 2.61148e+06 | 31023.4 | 0.650014 | 0.95839 | 2(Loss) | true |
| Glaze | 1811.78 | 0.250653 | 4485.81ms | 83958 | 160 | 1.96326e+06 | 44193.3 | 0.279744 | 1.3656 | 3(Loss) | true |
| simdjson (ondemand) | 1162.44 | 0.0534167 | 6921.09ms | 83958 | 4890 | 6.61985e+06 | 68879.9 | 0.235001 | 2.12895 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3440.87 | 0.109578 | 2697.03ms | 83958 | 2560 | 1.66445e+06 | 23269.9 | 0.448084 | 0.718642 | 1(Win) | true |
| Jsonifier (two-stage) | 3245.54 | 0.0752952 | 2839.5ms | 83958 | 4890 | 1.68731e+06 | 24670.3 | 0.290298 | 0.761969 | 2(Loss) | true |
| Glaze | 2128.37 | 0.113616 | 4074.74ms | 83958 | 1280 | 2.33839e+06 | 37619.8 | 0.149311 | 1.16235 | 3(Loss) | true |
| simdjson (ondemand) | 1299.97 | 0.147714 | 6570.42ms | 83958 | 640 | 5.29767e+06 | 61592.8 | 0.411669 | 1.90356 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16888.2 | 0.0773122 | 543.098ms | 94370 | 30 | 509.237 | 5329.07 | 0.0243886 | 0.145846 | 1(Win) | true |
| Glaze | 3201.25 | 0.330162 | 2809.99ms | 94370 | 640 | 5.51394e+06 | 28113.4 | 0.273861 | 0.772621 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16839.4 | 0.231653 | 537.251ms | 94370 | 2560 | 392400 | 5344.49 | 0.215705 | 0.146261 | 1(Win) | true |
| Glaze | 3414.23 | 0.084495 | 2645.48ms | 94370 | 2560 | 1.26994e+06 | 26359.7 | 0.0630063 | 0.724368 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1782.08 | 0.178188 | 2901.9ms | 53331 | 1280 | 3.31033e+06 | 28539.9 | 0.356959 | 1.38783 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.31 | 0.17582 | 3485.97ms | 53331 | 1280 | 4.96147e+06 | 35410.5 | 0.453529 | 1.72223 | 2(Loss) | true |
| Glaze | 1323.43 | 0.5103 | 3759.32ms | 53331 | 2560 | 9.84582e+07 | 38430.9 | 0.908238 | 1.86936 | 3(Loss) | true |
| simdjson (ondemand) | 916.67 | 0.391986 | 5508.26ms | 53331 | 320 | 1.51365e+07 | 55483.9 | 0.360867 | 2.69941 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2392.52 | 0.138893 | 2674.77ms | 53331 | 2560 | 2.23176e+06 | 21258.1 | 1.13908 | 1.03346 | 1(Win) | true |
| Jsonifier (two-stage) | 1909.31 | 0.0902986 | 3237.66ms | 53331 | 4890 | 2.82928e+06 | 26638.1 | 0.275469 | 1.29522 | 2(Loss) | true |
| Glaze | 1747.53 | 0.551086 | 3564.48ms | 53331 | 40 | 1.02898e+06 | 29104.1 | 0.0829895 | 1.4154 | 3(Loss) | true |
| simdjson (ondemand) | 1062.67 | 0.118506 | 5399.98ms | 53331 | 2560 | 8.23545e+06 | 47861.1 | 0.292452 | 2.32832 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13937.4 | 0.285956 | 399.83ms | 58581 | 2560 | 336346 | 4008.43 | 0.238817 | 0.176355 | 1(Win) | true |
| Glaze | 5462.25 | 0.135642 | 1024.82ms | 58581 | 4890 | 941173 | 10227.9 | 0.437355 | 0.452009 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14228.3 | 0.30472 | 396.647ms | 58581 | 4890 | 700031 | 3926.47 | 0.31265 | 0.172731 | 1(Win) | true |
| Glaze | 6064.16 | 0.118183 | 921.577ms | 58581 | 2560 | 303475 | 9212.69 | 0.147113 | 0.406997 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2196.79 | 0.132505 | 2925.47ms | 65103 | 2560 | 3.59028e+06 | 28262.6 | 0.0327796 | 1.12586 | 1(Win) | true |
| Jsonifier (two-stage) | 1792.64 | 0.0914331 | 3471.94ms | 65103 | 4890 | 4.90379e+06 | 34634.4 | 0.096043 | 1.37985 | 2(Loss) | true |
| Glaze | 1456.3 | 0.220082 | 4257.27ms | 65103 | 640 | 5.63443e+06 | 42633.4 | 0.123401 | 1.6989 | 3(Loss) | true |
| simdjson (ondemand) | 1096.72 | 0.186712 | 5609.6ms | 65103 | 2560 | 2.8602e+07 | 56611.6 | 0.0330667 | 2.25626 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2873.91 | 0.111174 | 2631.86ms | 65103 | 4890 | 2.82078e+06 | 21603.7 | 0.0394692 | 0.860338 | 1(Win) | true |
| Jsonifier (two-stage) | 2277.86 | 0.0827016 | 3214.2ms | 65103 | 4890 | 2.48477e+06 | 27256.8 | 0.671221 | 1.08572 | 2(Loss) | true |
| Glaze | 1790.61 | 0.254733 | 4042.89ms | 65103 | 640 | 4.99286e+06 | 34673.7 | 0.183178 | 1.38152 | 3(Loss) | true |
| simdjson (ondemand) | 1265.94 | 0.0918563 | 5428.27ms | 65103 | 2560 | 5.19555e+06 | 49044.1 | 0.245381 | 1.95447 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14523.8 | 0.147933 | 541.421ms | 78778 | 4890 | 286347 | 5172.8 | 0.186448 | 0.169537 | 1(Win) | true |
| Glaze | 4810.76 | 0.420931 | 1551.74ms | 78778 | 320 | 1.38279e+06 | 15616.8 | 0.299854 | 0.513703 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14784 | 0.34233 | 520.725ms | 78778 | 640 | 193685 | 5081.74 | 0.232707 | 0.166537 | 1(Win) | true |
| Glaze | 5473.74 | 0.10834 | 1393.18ms | 78778 | 4890 | 1.08126e+06 | 13725.3 | 0.50536 | 0.451373 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2122.05 | 0.270225 | 535.844ms | 11812 | 1280 | 263388 | 5308.45 | 0.276975 | 1.1604 | 1(Win) | true |
| Jsonifier (two-stage) | 1716.65 | 0.162311 | 662.413ms | 11812 | 4890 | 554734 | 6562.07 | 0.191479 | 1.43565 | 2(Loss) | true |
| Glaze | 1547.47 | 0.11933 | 731.379ms | 11812 | 40 | 3018.31 | 7279.5 | 0.204185 | 1.59357 | 3(Loss) | true |
| simdjson (ondemand) | 907.028 | 0.493839 | 1251.17ms | 11812 | 30 | 112849 | 12419.5 | 0.131877 | 2.72319 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2370.53 | 0.159377 | 517.095ms | 11812 | 2560 | 146842 | 4752.01 | 0.291084 | 1.03817 | 1(Win) | true |
| Jsonifier (two-stage) | 1844.18 | 0.228322 | 645.11ms | 11812 | 80 | 15560.6 | 6108.3 | 0.138962 | 1.33629 | 2(Loss) | true |
| Glaze | 1664.46 | 0.133127 | 724.61ms | 11812 | 4890 | 396953 | 6767.84 | 0.0714067 | 1.48062 | 3(Loss) | true |
| simdjson (ondemand) | 955.703 | 0.0923643 | 1232.87ms | 11812 | 40 | 4740.99 | 11786.9 | 0.140142 | 2.58371 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10762.7 | 0.12363 | 106.263ms | 11812 | 160 | 267.9 | 1046.66 | 0.462524 | 0.223704 | 1(Win) | true |
| Glaze | 2958.72 | 0.252345 | 392.053ms | 11812 | 40 | 3692.22 | 3807.32 | 0.410319 | 0.830704 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11335.7 | 0.322085 | 102.078ms | 11812 | 4890 | 50095.5 | 993.745 | 0.406508 | 0.212277 | 1(Win) | true |
| Glaze | 3051.92 | 0.229443 | 371.996ms | 11812 | 2560 | 183608 | 3691.06 | 0.00907046 | 0.80505 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3302.84 | 0.111638 | 741.592ms | 25388 | 40 | 2678.96 | 7330.62 | 0.0262666 | 0.746724 | 1(Win) | true |
| Jsonifier (two-stage) | 3171.07 | 0.371237 | 779.356ms | 25388 | 30 | 24102.8 | 7635.23 | 0.162142 | 0.77774 | 2(Loss) | true |
| Glaze | 2225.47 | 0.0932966 | 1089.95ms | 25388 | 4890 | 503796 | 10879.5 | 0.104793 | 1.10947 | 3(Loss) | true |
| simdjson (ondemand) | 1869.78 | 0.196361 | 1322.7ms | 25388 | 40 | 25861.1 | 12949 | 0.56326 | 1.32122 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3503.5 | 0.0614219 | 734.3ms | 25388 | 30 | 540.53 | 6910.77 | 0.398547 | 0.703762 | 1(Win) | true |
| Jsonifier (two-stage) | 3436.24 | 0.0818393 | 771.321ms | 25388 | 30 | 997.551 | 7046.03 | 0.0765802 | 0.717523 | 2(Loss) | true |
| Glaze | 2369.33 | 0.315494 | 1081.03ms | 25388 | 640 | 665226 | 10218.9 | 0.0778731 | 1.04201 | 3(Loss) | true |
| simdjson (ondemand) | 1959.91 | 0.170017 | 1286.86ms | 25388 | 2560 | 1.12931e+06 | 12353.6 | 0.33439 | 1.26003 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16896.8 | 0.175961 | 182.668ms | 31235 | 30 | 288.685 | 1762.93 | 0.240708 | 0.144254 | 1(Win) | true |
| Glaze | 4955.95 | 0.311051 | 609.419ms | 31235 | 1280 | 447407 | 6010.56 | 0.312725 | 0.497258 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17499.6 | 0.136106 | 176.049ms | 31235 | 80 | 429.41 | 1702.21 | 0.093348 | 0.139206 | 1(Win) | true |
| Glaze | 5293.61 | 0.0472566 | 568.663ms | 31235 | 160 | 1131.42 | 5627.17 | 0.0423349 | 0.465413 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2570.24 | 0.154513 | 4095.29ms | 108313 | 1280 | 4.93576e+06 | 40189 | 0.902475 | 0.962587 | 1(Win) | true |
| Jsonifier (two-stage) | 2276.03 | 0.0940272 | 4526.04ms | 108313 | 2560 | 4.66179e+06 | 45384 | 0.271198 | 1.08698 | 2(Loss) | true |
| Glaze | 1552.59 | 0.25453 | 6651.3ms | 108313 | 320 | 9.17648e+06 | 66530.9 | 0.0508574 | 1.59391 | 3(Loss) | true |
| simdjson (ondemand) | 606.853 | 0.10354 | 8769.87ms | 108313 | 640 | 1.98788e+07 | 170215 | 0.177558 | 4.07904 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2940.94 | 0.111112 | 3716.46ms | 108313 | 1280 | 1.94949e+06 | 35123.2 | 0.0252396 | 0.841079 | 1(Win) | true |
| Jsonifier (two-stage) | 2559.26 | 0.234402 | 4187.78ms | 108313 | 640 | 5.7284e+06 | 40361.3 | 0.198455 | 0.966682 | 2(Loss) | true |
| Glaze | 1676.54 | 0.211235 | 6363.97ms | 108313 | 160 | 2.71009e+06 | 61612.1 | 0.043479 | 1.47605 | 3(Loss) | true |
| simdjson (ondemand) | 622.104 | 0.189954 | 8622.77ms | 108313 | 160 | 1.59168e+07 | 166042 | 0.0596631 | 3.97898 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15538.3 | 0.429172 | 677.245ms | 108313 | 640 | 520950 | 6647.78 | 0.469573 | 0.158644 | 1(Win) | true |
| Glaze | 3536.6 | 0.0737271 | 2932.36ms | 108313 | 4890 | 2.26753e+06 | 29207.5 | 0.0510041 | 0.69938 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15784.4 | 0.409913 | 659.925ms | 108313 | 320 | 230270 | 6544.13 | 0.0885163 | 0.156185 | 1(Win) | true |
| Glaze | 3773.73 | 0.156167 | 2765.85ms | 108313 | 640 | 1.16945e+06 | 27372.2 | 0.0469633 | 0.655402 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3455.63 | 0.539266 | 5023.91ms | 183677 | 160 | 1.19559e+07 | 50690.6 | 0.031463 | 0.716058 | 1(Win) | true |
| Jsonifier (two-stage) | 3387.86 | 0.0801185 | 5169.51ms | 183677 | 4890 | 8.39139e+06 | 51704.6 | 0.790099 | 0.73038 | 2(Loss) | true |
| Glaze | 2076.79 | 0.280975 | 8572.64ms | 183677 | 160 | 8.98632e+06 | 84345.7 | 0.0702292 | 1.19171 | 3(Loss) | true |
| simdjson (ondemand) | 993.894 | 0.336481 | 8996.83ms | 183677 | 160 | 5.62691e+07 | 176244 | 0.0503745 | 2.49059 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3905.67 | 0.127596 | 4704.06ms | 183677 | 1280 | 4.19184e+06 | 44849.7 | 0.163717 | 0.633507 | 1(Win) | true |
| Jsonifier (two-stage) | 3743.02 | 0.140798 | 4858.79ms | 183677 | 2560 | 1.11147e+07 | 46798.6 | 0.157466 | 0.661039 | 2(Loss) | true |
| Glaze | 2206.14 | 0.0752422 | 8161.53ms | 183677 | 1280 | 4.56853e+06 | 79400.2 | 0.404374 | 1.12184 | 3(Loss) | true |
| simdjson (ondemand) | 1023.82 | 0.172565 | 8933.04ms | 183677 | 80 | 6.97358e+06 | 171092 | 0.168412 | 2.41777 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19903.4 | 0.050703 | 1048.35ms | 213963 | 80 | 2161.62 | 10252 | 0.163602 | 0.124056 | 1(Win) | true |
| Glaze | 3519.73 | 0.065715 | 5791.69ms | 213963 | 4890 | 7.09735e+06 | 57973.5 | 0.257129 | 0.70303 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19850.6 | 0.173256 | 1035.67ms | 213963 | 2560 | 811988 | 10279.4 | 0.0236079 | 0.124379 | 1(Win) | true |
| Glaze | 3799.76 | 0.0535786 | 5375.99ms | 213963 | 4890 | 4.04815e+06 | 53701 | 0.0086876 | 0.651216 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 738.109 | 0.234184 | 7462.76ms | 1834197 | 40 | 1.23205e+09 | 2.36988e+06 | 0.135663 | 3.35403 | 1(Win) | true |
| Jsonifier (two-stage) | 664.891 | 0.204791 | 8089.21ms | 1834197 | 40 | 1.16111e+09 | 2.63085e+06 | 0.000647768 | 3.72311 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 582.608 | 0.286223 | 8919.23ms | 1834197 | 30 | 2.21549e+09 | 3.00241e+06 | 2.50943 | 4.24885 | -(Loss) | false |
| simdjson (ondemand) | 516.031 | 0.160854 | 10290.7ms | 1834197 | 160 | 4.75692e+09 | 3.38977e+06 | 0.935242 | 4.79702 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 823.568 | 0.197387 | 7509.01ms | 1834197 | 160 | 2.81222e+09 | 2.12396e+06 | 0.228637 | 3.00604 | 1(Win) | true |
| Jsonifier (two-stage) | 766.812 | 0.0749655 | 7964.91ms | 1834197 | 160 | 4.67904e+08 | 2.28117e+06 | 0.873724 | 3.22848 | 2(Loss) | true |
| Glaze | 677.133 | 0.14058 | 9117.4ms | 1834197 | 80 | 1.05507e+09 | 2.58328e+06 | 1.27664 | 3.65618 | 3(Loss) | true |
| simdjson (ondemand) | 606.58 | 0.175281 | 10124.7ms | 1834197 | 160 | 4.08794e+09 | 2.88375e+06 | 0.695792 | 4.08115 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1675.63 | 0.143456 | 7012.59ms | 1922245 | 80 | 1.97056e+08 | 1.09403e+06 | 1.02897 | 1.47741 | 1(Win) | true |
| Glaze | 585.446 | 0.110646 | 9169.12ms | 1833577 | 160 | 1.7475e+09 | 2.98684e+06 | 0.0741914 | 4.22856 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1640.5 | 0.117277 | 7051.33ms | 1922245 | 160 | 2.74796e+08 | 1.11746e+06 | 0.332457 | 1.50898 | 1(Win) | true |
| Glaze | 587.1 | 0.159512 | 9141.49ms | 1833577 | 160 | 3.61144e+09 | 2.97843e+06 | 0.0484597 | 4.21659 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2171.23 | 0.218081 | 9784.47ms | 7351818 | 80 | 3.96739e+09 | 3.22916e+06 | 0.815681 | 1.14009 | 1(Win) | true |
| Jsonifier (two-stage) | 2143.85 | 0.187621 | 9555.83ms | 7351818 | 40 | 1.50599e+09 | 3.2704e+06 | 1.05903 | 1.15466 | 2(Loss) | true |
| simdjson (ondemand) | 1857.87 | 0.170542 | 5587.03ms | 7351818 | 30 | 1.24264e+09 | 3.7738e+06 | 1.98899 | 1.33242 | 3(Loss) | true |
| Glaze | 1776.65 | 0.321193 | 5977.25ms | 7351818 | 30 | 4.81993e+09 | 3.94634e+06 | 0.270163 | 1.39318 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2650.74 | 0.381113 | 9310.93ms | 7351818 | 160 | 1.62586e+10 | 2.64501e+06 | 0.660169 | 0.933922 | 1(Win) | true |
| Jsonifier | 2569.05 | 0.181823 | 9318.68ms | 7351818 | 80 | 1.96984e+09 | 2.72911e+06 | 0.830945 | 0.963664 | 2(Loss) | true |
| simdjson (ondemand) | 2160.63 | 0.217161 | 5487.29ms | 7351818 | 80 | 3.97265e+09 | 3.24499e+06 | 0.864153 | 1.14578 | 3(Loss) | true |
| Glaze | 1998.55 | 0.16868 | 5946.19ms | 7351818 | 40 | 1.4007e+09 | 3.50816e+06 | 2.80299e-05 | 1.23869 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5648.95 | 0.185784 | 5206.89ms | 10018896 | 80 | 7.89968e+08 | 1.69142e+06 | 0.547428 | 0.438176 | 1(Win) | true |
| Glaze | 2915.55 | 0.22809 | 10118.8ms | 9930228 | 40 | 2.1956e+09 | 3.24817e+06 | 1.01643 | 0.849025 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5729.77 | 0.232858 | 5131.03ms | 10018896 | 40 | 6.03126e+08 | 1.66756e+06 | 0.605997 | 0.431986 | 1(Win) | true |
| Glaze | 3375.68 | 0.33466 | 8726.76ms | 9930228 | 40 | 3.52583e+09 | 2.80542e+06 | 0.825152 | 0.733344 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 730.111 | 0.26525 | 7389.89ms | 1834197 | 40 | 1.61542e+09 | 2.39583e+06 | 0.728825 | 3.39047 | 1(Win) | true |
| Jsonifier (two-stage) | 713.416 | 0.201336 | 7746.39ms | 1834197 | 80 | 1.94957e+09 | 2.4519e+06 | 0.029901 | 3.4699 | 2(Loss) | true |
| Glaze | 592.249 | 0.489934 | 9257.63ms | 1834197 | 160 | 3.35027e+10 | 2.95353e+06 | 0.128544 | 4.17986 | 3(Loss) | true |
| simdjson (ondemand) | 520.166 | 0.20192 | 5074.68ms | 1834197 | 80 | 3.68856e+09 | 3.36282e+06 | 1.22516 | 4.75917 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 865.691 | 0.14484 | 7079.98ms | 1834197 | 160 | 1.37045e+09 | 2.02061e+06 | 0.174676 | 2.85974 | 1(Win) | true |
| Jsonifier (two-stage) | 784.751 | 0.170694 | 7847.43ms | 1834197 | 40 | 5.79058e+08 | 2.22902e+06 | 0.757492 | 3.15452 | 2(Loss) | true |
| Glaze | 666.721 | 0.26755 | 9304.18ms | 1834197 | 30 | 1.47821e+09 | 2.62363e+06 | 0.548188 | 3.71307 | 3(Loss) | true |
| simdjson (ondemand) | 620.913 | 0.186407 | 10087.5ms | 1834197 | 30 | 8.27324e+08 | 2.81718e+06 | 1.42209 | 3.98688 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1679.9 | 0.0711085 | 6903.93ms | 1922245 | 320 | 1.92684e+08 | 1.09125e+06 | 0.000997122 | 1.47365 | 1(Win) | true |
| Glaze | 598.539 | 0.129755 | 9179.73ms | 1833577 | 40 | 5.74806e+08 | 2.92151e+06 | 0.806907 | 4.13579 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1677.53 | 0.179935 | 6842.73ms | 1922245 | 30 | 1.15993e+08 | 1.0928e+06 | 0.348147 | 1.47554 | 1(Win) | true |
| Glaze | 612.511 | 0.0504358 | 8858.19ms | 1833577 | 160 | 3.31718e+08 | 2.85487e+06 | 0.0977553 | 4.04154 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2338.33 | 0.277777 | 9245.64ms | 7351818 | 30 | 2.0811e+09 | 2.9984e+06 | 0.779839 | 1.05866 | 1(Win) | true |
| Jsonifier | 2226.63 | 0.300817 | 9806.19ms | 7351818 | 80 | 7.17773e+09 | 3.14881e+06 | 0.927766 | 1.11174 | 2(Loss) | true |
| Glaze | 1785.76 | 0.199672 | 5896.52ms | 7351818 | 30 | 1.84374e+09 | 3.92619e+06 | 1.61544 | 1.38625 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1710.94 | 0.286446 | 5840.92ms | 7351818 | 30 | 4.13359e+09 | 4.09789e+06 | 2.71943 | 1.4469 | -(Loss) | false |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2670 | 0.320671 | 9383.28ms | 7351818 | 30 | 2.12719e+09 | 2.62593e+06 | 1.09396 | 0.927158 | 1(Win) | true |
| Jsonifier | 2550.41 | 0.424402 | 9652.07ms | 7351818 | 80 | 1.08897e+10 | 2.74907e+06 | 0.799715 | 0.970605 | 2(Loss) | true |
| simdjson (ondemand) | 2174.58 | 0.102449 | 5554.39ms | 7351818 | 80 | 8.72858e+08 | 3.22419e+06 | 0.165498 | 1.13843 | 3(Loss) | true |
| Glaze | 2012.09 | 0.145799 | 5927.69ms | 7351818 | 80 | 2.06488e+09 | 3.48456e+06 | 0.260263 | 1.23038 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5822.7 | 0.136391 | 5233.61ms | 10018896 | 40 | 2.00364e+08 | 1.64095e+06 | 0.220316 | 0.425103 | 1(Win) | true |
| Glaze | 2566.46 | 0.199956 | 5609.27ms | 9930228 | 30 | 1.63321e+09 | 3.68999e+06 | 0.220365 | 0.964548 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5600.54 | 0.140524 | 5237.52ms | 10018896 | 160 | 9.19608e+08 | 1.70604e+06 | 0.151998 | 0.441941 | 1(Win) | true |
| Glaze | 3449.88 | 0.154514 | 8503.71ms | 9930228 | 30 | 5.39718e+08 | 2.74508e+06 | 2.15924 | 0.717572 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1380.82 | 0.202872 | 8261.76ms | 461466 | 80 | 3.34458e+07 | 318716 | 0.0501371 | 1.79274 | 1(Win) | true |
| Jsonifier (two-stage) | 1148.31 | 0.272154 | 9987.58ms | 461466 | 30 | 3.26368e+07 | 383247 | 0.104541 | 2.15571 | 2(Loss) | true |
| Glaze | 1015.01 | 0.395545 | 5672.69ms | 461466 | 30 | 8.82378e+07 | 433582 | 0.0728436 | 2.43896 | 3(Loss) | true |
| simdjson (ondemand) | 741.445 | 0.162318 | 7530.34ms | 461466 | 40 | 3.71294e+07 | 593555 | 0.266522 | 3.33887 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1986.37 | 0.142969 | 7588.06ms | 461466 | 320 | 3.21066e+07 | 221554 | 0.690773 | 1.24622 | 1(Win) | true |
| Jsonifier (two-stage) | 1534.68 | 0.183756 | 9288.48ms | 461466 | 160 | 4.44269e+07 | 286761 | 0.316545 | 1.61301 | 2(Loss) | true |
| Glaze | 1268.74 | 0.137227 | 5333.81ms | 461466 | 640 | 1.45008e+08 | 346870 | 0.04063 | 1.95119 | 3(Loss) | true |
| simdjson (ondemand) | 912.395 | 0.372278 | 6942.79ms | 461466 | 30 | 9.67316e+07 | 482344 | 0.0190979 | 2.7133 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12717.2 | 0.21109 | 3488.88ms | 461466 | 640 | 3.41515e+06 | 34605.7 | 0.199633 | 0.194499 | 1(Win) | true |
| Glaze | 2858.71 | 0.381297 | 7808.19ms | 461466 | 80 | 2.75648e+07 | 153946 | 0.386411 | 0.865828 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12699.6 | 0.231483 | 3509.53ms | 461466 | 320 | 2.05916e+06 | 34653.7 | 0.0164548 | 0.194762 | 1(Win) | true |
| Glaze | 3119.44 | 0.0615228 | 7214.16ms | 461466 | 2560 | 1.92858e+07 | 141079 | 0.0573835 | 0.79347 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1899.88 | 0.241718 | 9344.81ms | 728486 | 160 | 1.25005e+08 | 365675 | 0.518708 | 1.30295 | 1(Win) | true |
| Jsonifier (two-stage) | 1687.02 | 0.145439 | 5202.63ms | 728486 | 320 | 1.14792e+08 | 411814 | 0.270882 | 1.4674 | 2(Loss) | true |
| Glaze | 1294.24 | 0.137479 | 6739.03ms | 728486 | 160 | 8.71378e+07 | 536794 | 0.338186 | 1.91276 | 3(Loss) | true |
| simdjson (ondemand) | 1138.97 | 0.183635 | 7737.8ms | 728486 | 320 | 4.01496e+08 | 609972 | 0.455076 | 2.17355 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2562.06 | 0.167503 | 8929.36ms | 728486 | 1280 | 2.64071e+08 | 271164 | 0.0796742 | 0.966217 | 1(Win) | true |
| Jsonifier (two-stage) | 2266.92 | 0.294451 | 9849.87ms | 728486 | 40 | 3.25731e+07 | 306468 | 0.148652 | 1.09203 | 2(Loss) | true |
| Glaze | 1585.7 | 0.198405 | 6504.47ms | 728486 | 80 | 6.04501e+07 | 438128 | 0.0815982 | 1.56121 | 3(Loss) | true |
| simdjson (ondemand) | 1468.26 | 0.130793 | 6841.23ms | 728486 | 160 | 6.12807e+07 | 473170 | 0.92508 | 1.68608 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16603.6 | 0.0904403 | 4793.04ms | 837491 | 4890 | 9.25526e+06 | 48103.6 | 0.0989713 | 0.149001 | 1(Win) | true |
| Glaze | 3480.96 | 0.144975 | 5807.78ms | 837491 | 320 | 3.54078e+07 | 229446 | 0.142802 | 0.711094 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17224.3 | 0.0832594 | 4677.78ms | 837491 | 2560 | 3.81577e+06 | 46370 | 0.312092 | 0.143621 | 1(Win) | true |
| Glaze | 3972.7 | 0.0808785 | 5222.12ms | 837491 | 1280 | 3.38428e+07 | 201046 | 0.558185 | 0.623088 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9626.86 | 0.0767769 | 4560.32ms | 466906 | 4890 | 6.1668e+06 | 46253.5 | 0.404602 | 0.257014 | 1(Win) | true |
| Jsonifier | 9572.72 | 0.22017 | 4611.19ms | 466906 | 640 | 6.7125e+06 | 46515.1 | 0.342942 | 0.258462 | 2(Loss) | true |
| simdjson (ondemand) | 7619.65 | 0.137583 | 5899.88ms | 466906 | 1280 | 8.27421e+06 | 58437.9 | 0.121374 | 0.324748 | 3(Loss) | true |
| Glaze | 3388.58 | 0.0901177 | 6893.35ms | 466906 | 640 | 8.97477e+06 | 131405 | 0.179913 | 0.730483 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10392.1 | 0.101201 | 4436.53ms | 466906 | 2560 | 4.81356e+06 | 42847.7 | 0.0100776 | 0.238087 | 1(Win) | true |
| Jsonifier (two-stage) | 9961.14 | 0.124291 | 4484.05ms | 466906 | 2560 | 7.90246e+06 | 44701.3 | 0.316918 | 0.248389 | 2(Loss) | true |
| simdjson (ondemand) | 7684.45 | 0.342256 | 5935.29ms | 466906 | 160 | 6.29298e+06 | 57945.1 | 0.564125 | 0.321996 | 3(Loss) | true |
| Glaze | 3271.69 | 0.574293 | 6933.01ms | 466906 | 30 | 1.83275e+07 | 136100 | 0.0159416 | 0.756591 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 10334.6 | 0.195808 | 5905.74ms | 631514 | 1280 | 1.66668e+07 | 58276.2 | 0.229348 | 0.239423 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 10326.4 | 0.360042 | 5842.28ms | 631514 | 1280 | 5.644e+07 | 58322.4 | 0.0345921 | 0.239602 | 1(Tie) | true |
| simdjson (ondemand) | 8652.65 | 0.160857 | 7102.58ms | 631514 | 640 | 8.02288e+06 | 69603.9 | 0.0548205 | 0.285942 | 3(Loss) | true |
| Glaze | 3856.57 | 0.47347 | 7816.94ms | 631514 | 80 | 4.37359e+07 | 156164 | 0.0711245 | 0.641849 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10985.9 | 0.163062 | 5710.83ms | 631514 | 640 | 5.1142e+06 | 54820.8 | 0.259907 | 0.225248 | 1(Win) | true |
| Jsonifier (two-stage) | 10543.8 | 0.267073 | 5766.24ms | 631514 | 320 | 7.44707e+06 | 57119.9 | 0.167851 | 0.234691 | 2(Loss) | true |
| simdjson (ondemand) | 8635.76 | 0.0736492 | 7136.62ms | 631514 | 2560 | 6.75368e+06 | 69740.1 | 0.0620682 | 0.286556 | 3(Loss) | true |
| Glaze | 4108.33 | 0.139892 | 7624.32ms | 631514 | 320 | 1.34576e+07 | 146594 | 0.184561 | 0.602515 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1815.58 | 0.126531 | 6292.29ms | 466906 | 640 | 6.16318e+07 | 245253 | 0.0743131 | 1.36335 | 1(Win) | true |
| Glaze | 1642.24 | 0.352993 | 7084.65ms | 466906 | 40 | 3.66421e+07 | 271140 | 0.039472 | 1.50729 | 2(Loss) | true |
| Jsonifier (two-stage) | 1541.74 | 0.114756 | 7351.59ms | 466906 | 320 | 3.51508e+07 | 288814 | 0.167639 | 1.60555 | 3(Loss) | true |
| simdjson (ondemand) | 872.351 | 0.294711 | 6504.91ms | 466906 | 30 | 6.78875e+07 | 510432 | 0.00835309 | 2.83778 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2215.72 | 0.1105 | 5900.93ms | 466906 | 640 | 3.15596e+07 | 200963 | 0.0566782 | 1.11713 | 1(Win) | true |
| Glaze | 1972.3 | 0.0706885 | 6569.5ms | 466906 | 1280 | 3.26003e+07 | 225765 | 0.816126 | 1.2551 | 2(Loss) | true |
| Jsonifier (two-stage) | 1893.36 | 0.258281 | 6877.89ms | 466906 | 80 | 2.95167e+07 | 235178 | 0.105675 | 1.3074 | 3(Loss) | true |
| simdjson (ondemand) | 951.997 | 0.163813 | 6312.47ms | 466906 | 320 | 1.87861e+08 | 467728 | 0.100482 | 2.60042 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15271.4 | 0.3208 | 3001.94ms | 475954 | 640 | 5.81865e+06 | 29722.6 | 0.444748 | 0.161951 | 1(Win) | true |
| Glaze | 5393.76 | 0.08017 | 8403.14ms | 475954 | 4890 | 2.22577e+07 | 84153.8 | 0.19474 | 0.458758 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15254.3 | 0.135085 | 2972.25ms | 475954 | 2560 | 4.1362e+06 | 29755.9 | 0.424107 | 0.162101 | 1(Win) | true |
| Glaze | 6018.53 | 0.0558605 | 7572.19ms | 475954 | 4890 | 8.67895e+06 | 75418 | 0.19893 | 0.411176 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2263.33 | 0.204075 | 6794.82ms | 631514 | 320 | 9.43621e+07 | 266094 | 0.361253 | 1.09366 | 1(Win) | true |
| Jsonifier (two-stage) | 1995.4 | 0.162578 | 7694.2ms | 631514 | 320 | 7.70506e+07 | 301823 | 0.0147708 | 1.24054 | 2(Loss) | true |
| Glaze | 1783.61 | 0.161905 | 8661.96ms | 631514 | 160 | 4.78201e+07 | 337664 | 0.135068 | 1.38788 | 3(Loss) | true |
| simdjson (ondemand) | 1139.58 | 0.303145 | 6798.94ms | 631514 | 40 | 1.02668e+08 | 528491 | 0.0171686 | 2.17235 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2777.75 | 0.168939 | 6364.02ms | 631514 | 320 | 4.29329e+07 | 216815 | 0.0714111 | 0.891145 | 1(Win) | true |
| Jsonifier (two-stage) | 2397.69 | 0.243144 | 7219.9ms | 631514 | 80 | 2.984e+07 | 251183 | 0.304152 | 1.03244 | 2(Loss) | true |
| Glaze | 2186.26 | 0.0826223 | 7788.52ms | 631514 | 640 | 3.3154e+07 | 275474 | 0.30388 | 1.13229 | 3(Loss) | true |
| simdjson (ondemand) | 1238.46 | 0.210606 | 6495.04ms | 631514 | 80 | 8.39138e+07 | 486296 | 0.0840884 | 1.99893 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15518.6 | 0.172317 | 4429.1ms | 716365 | 1280 | 7.36592e+06 | 44023.1 | 0.0801368 | 0.159433 | 1(Win) | true |
| Glaze | 4391.28 | 0.0828021 | 8057.5ms | 716365 | 2560 | 4.24825e+07 | 155576 | 0.0491377 | 0.56362 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15341 | 0.16387 | 4522.58ms | 716365 | 1280 | 6.81672e+06 | 44533 | 0.069689 | 0.161273 | 1(Win) | true |
| Glaze | 5069.1 | 0.203652 | 6830.55ms | 716365 | 160 | 1.20533e+07 | 134773 | 0.0106649 | 0.488281 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2750.39 | 0.0784723 | 95.4807ms | 2632 | 320 | 164.122 | 912.625 | 0.0130136 | 0.872353 | 1(Win) | true |
| Jsonifier (two-stage) | 2228.11 | 0.157616 | 117.473ms | 2632 | 320 | 1008.9 | 1126.55 | 0.291248 | 1.0828 | 2(Loss) | true |
| Glaze | 1874.69 | 0.337964 | 135.585ms | 2632 | 1280 | 26210 | 1338.93 | 0.549794 | 1.29239 | 3(Loss) | true |
| simdjson (ondemand) | 1403.08 | 0.283409 | 184.302ms | 2632 | 4890 | 125702 | 1788.97 | 0.281161 | 1.73664 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3177.1 | 0.0738646 | 89.9635ms | 2632 | 160 | 54.4881 | 790.05 | 0.161643 | 0.752325 | 1(Win) | true |
| Jsonifier (two-stage) | 2405.38 | 0.379193 | 112.648ms | 2632 | 40 | 626.307 | 1043.53 | 0.127135 | 1.00386 | 2(Loss) | true |
| Glaze | 2285.71 | 0.260468 | 118.938ms | 2632 | 4890 | 40008 | 1098.16 | 0.331445 | 1.05601 | 3(Loss) | true |
| simdjson (ondemand) | 1595.89 | 0.0820339 | 172.413ms | 2632 | 160 | 266.363 | 1572.84 | 0.194333 | 1.52237 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9502.44 | 0.523856 | 30.4022ms | 2632 | 40 | 76.5923 | 264.15 | 0.207782 | 0.234071 | 1(Win) | true |
| Glaze | 3831.97 | 0.227556 | 69.23ms | 2632 | 30 | 66.654 | 655.033 | 0.0457782 | 0.617376 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10660.1 | 0.552836 | 24.8974ms | 2632 | 4890 | 8286.09 | 235.464 | 0.0642703 | 0.205108 | 1(Win) | true |
| Glaze | 4008.82 | 0.1731 | 66.0277ms | 2632 | 160 | 187.956 | 626.138 | 0.234122 | 0.590513 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3002.88 | 0.403458 | 118.718ms | 3370 | 30 | 559.375 | 1070.27 | 0.218491 | 0.802888 | 1(Win) | true |
| Jsonifier (two-stage) | 2534.95 | 0.236535 | 130.366ms | 3370 | 4890 | 43976.4 | 1267.83 | 0.589173 | 0.95372 | 2(Loss) | true |
| Glaze | 2107.36 | 0.0938354 | 157.352ms | 3370 | 40 | 81.9173 | 1525.08 | 0.0125661 | 1.15264 | 3(Loss) | true |
| simdjson (ondemand) | 1762.21 | 0.210011 | 188.492ms | 3370 | 40 | 586.794 | 1823.78 | 0.0379106 | 1.38448 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3370.85 | 0.119817 | 106.553ms | 3370 | 30 | 39.1506 | 953.433 | 0.0699717 | 0.713126 | 1(Win) | true |
| Jsonifier (two-stage) | 2848.24 | 0.392191 | 120.739ms | 3370 | 1280 | 25067.6 | 1128.38 | 0.761121 | 0.847308 | 2(Loss) | true |
| Glaze | 2551.51 | 0.200356 | 138.112ms | 3370 | 40 | 254.759 | 1259.6 | 0.158529 | 0.948761 | 3(Loss) | true |
| simdjson (ondemand) | 2044.26 | 0.147204 | 173.274ms | 3370 | 40 | 214.233 | 1572.15 | 0.208408 | 1.18812 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12490.7 | 0.112403 | 42.3902ms | 3643 | 320 | 31.2793 | 278.147 | 0.260205 | 0.178293 | 1(Win) | true |
| Glaze | 4161.57 | 0.109963 | 89.2293ms | 3682 | 40 | 34.4353 | 843.775 | 0.0187614 | 0.574783 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12784.8 | 0.135182 | 30.1754ms | 3643 | 1280 | 172.735 | 271.748 | 0.904212 | 0.173452 | 1(Win) | true |
| Glaze | 4487.81 | 0.0907246 | 82.5333ms | 3682 | 160 | 80.625 | 782.438 | 0.0351342 | 0.533246 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 856.976 | 0.198819 | 534.269ms | 4630 | 30 | 3148.19 | 5152.43 | 0.039448 | 2.87365 | 1(Win) | true |
| Jsonifier (two-stage) | 752.906 | 0.265017 | 589.239ms | 4630 | 2560 | 618396 | 5864.63 | 0.0371005 | 3.27274 | 2(Loss) | true |
| Glaze | 715.076 | 0.25806 | 623.38ms | 4630 | 1280 | 325019 | 6174.89 | 0.0794044 | 3.44683 | 3(Loss) | true |
| simdjson (ondemand) | 698.398 | 0.202419 | 633.651ms | 4630 | 1280 | 209638 | 6322.35 | 0.0444554 | 3.52889 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1014.82 | 0.231956 | 522.524ms | 4630 | 2560 | 260755 | 4351.02 | 0.220286 | 2.42359 | 1(Win) | true |
| Jsonifier (two-stage) | 886.657 | 0.393544 | 589.374ms | 4630 | 640 | 245821 | 4979.96 | 0.0712738 | 2.77681 | 2(Loss) | true |
| Glaze | 847.041 | 0.128987 | 612.872ms | 4630 | 30 | 1356.33 | 5212.87 | 0.0185473 | 2.9068 | 3(Loss) | true |
| simdjson (ondemand) | 777.764 | 0.305699 | 671.043ms | 4630 | 640 | 192767 | 5677.19 | 0.330194 | 3.16687 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1604.87 | 0.218532 | 277.586ms | 4630 | 4890 | 176776 | 2751.32 | 0.0327631 | 1.52723 | 1(Win) | true |
| Glaze | 979.473 | 0.0364146 | 462.007ms | 4630 | 40 | 107.792 | 4508.05 | 0.253347 | 2.51197 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1639.72 | 0.0973975 | 271.094ms | 4630 | 40 | 275.156 | 2692.85 | 0.128281 | 1.49414 | 1(Win) | true |
| Glaze | 1005.05 | 0.160666 | 448.168ms | 4630 | 30 | 1494.71 | 4393.33 | 0.0227566 | 2.44724 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1866.12 | 0.0829344 | 609.56ms | 11579 | 30 | 722.524 | 5917.4 | 0.0236646 | 1.32062 | 1(Win) | true |
| Jsonifier | 1740.38 | 0.133214 | 634.553ms | 11579 | 4890 | 349354 | 6344.94 | 0.403136 | 1.41617 | 2(Loss) | true |
| simdjson (ondemand) | 1665.88 | 0.240088 | 674.744ms | 11579 | 1280 | 324197 | 6628.7 | 0.161312 | 1.47886 | 3(Loss) | true |
| Glaze | 1487.73 | 0.113855 | 746.728ms | 11579 | 4890 | 349224 | 7422.43 | 0.209444 | 1.65786 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2156.44 | 0.438712 | 604.798ms | 11579 | 640 | 323003 | 5120.75 | 0.0231541 | 1.14179 | 1(Win) | true |
| Jsonifier | 2066.73 | 0.0459204 | 625.783ms | 11579 | 40 | 240.794 | 5343.02 | 0.275766 | 1.19164 | 2(Loss) | true |
| simdjson (ondemand) | 1821.19 | 0.1846 | 702.103ms | 11579 | 2560 | 320727 | 6063.4 | 0.158216 | 1.35278 | 3(Loss) | true |
| Glaze | 1631.24 | 0.232938 | 764.051ms | 11579 | 2560 | 636538 | 6769.44 | 0.125364 | 1.51139 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4667.46 | 0.0697946 | 307.787ms | 14795 | 160 | 712.251 | 3022.97 | 0.0615736 | 0.525553 | 1(Win) | true |
| Glaze | 3200.37 | 0.0582682 | 451.342ms | 14795 | 160 | 1055.88 | 4408.74 | 0.240014 | 0.768824 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4723.71 | 0.387167 | 301.135ms | 14795 | 1280 | 171187 | 2986.98 | 0.00326951 | 0.519286 | 1(Win) | true |
| Glaze | 3396.77 | 0.311519 | 418.598ms | 14795 | 4890 | 818796 | 4153.83 | 0.152752 | 0.723912 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1754.2 | 0.265614 | 178.456ms | 3223 | 4890 | 105919 | 1752.19 | 0.258578 | 1.38857 | 1(Win) | true |
| Jsonifier (two-stage) | 1480.38 | 0.191762 | 211.6ms | 3223 | 80 | 1268.21 | 2076.29 | 0.357074 | 1.649 | 2(Loss) | true |
| Glaze | 1271.93 | 0.414389 | 245.307ms | 3223 | 1280 | 128356 | 2416.55 | 0.154837 | 1.92346 | 3(Loss) | true |
| simdjson (ondemand) | 980.887 | 0.376033 | 314.577ms | 3223 | 1280 | 177723 | 3133.59 | 0.294333 | 2.50092 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2263.3 | 0.111107 | 156.037ms | 3223 | 160 | 364.28 | 1358.06 | 0.230038 | 1.07153 | 1(Win) | true |
| Jsonifier (two-stage) | 1792.97 | 0.347194 | 194.487ms | 3223 | 30 | 1062.77 | 1714.3 | 0.0155578 | 1.35768 | 2(Loss) | true |
| Glaze | 1478.14 | 0.14693 | 230.869ms | 3223 | 30 | 280.047 | 2079.43 | 0.0672807 | 1.65238 | 3(Loss) | true |
| simdjson (ondemand) | 1145.66 | 0.0664341 | 292.943ms | 3223 | 160 | 508.294 | 2682.91 | 0.233342 | 2.13734 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7145.63 | 0.182854 | 46.9094ms | 3223 | 40 | 24.7462 | 430.15 | 0.0426026 | 0.32486 | 1(Win) | true |
| Glaze | 2801.06 | 0.386591 | 113.666ms | 3223 | 30 | 539.885 | 1097.33 | 0.47465 | 0.861516 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7653.62 | 0.223546 | 43.8113ms | 3223 | 30 | 24.1793 | 401.6 | 0.165728 | 0.30061 | 1(Win) | true |
| Glaze | 3083.99 | 0.244593 | 105.444ms | 3223 | 80 | 475.416 | 996.663 | 0.75801 | 0.780469 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2452.57 | 0.152669 | 233.038ms | 5839 | 40 | 480.615 | 2270.47 | 0.0326764 | 0.996652 | 1(Win) | true |
| Jsonifier | 2322.24 | 0.306809 | 242.879ms | 5839 | 80 | 4330.02 | 2397.9 | 0.371855 | 1.0532 | 2(Loss) | true |
| simdjson (ondemand) | 1739.29 | 0.123436 | 327.337ms | 5839 | 40 | 624.708 | 3201.6 | 0.100889 | 1.41108 | 3(Loss) | true |
| Glaze | 1714.76 | 0.165197 | 338.826ms | 5839 | 160 | 4604.64 | 3247.4 | 0.016549 | 1.43133 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2883.37 | 0.460142 | 213.771ms | 5839 | 4890 | 386161 | 1931.25 | 0.402892 | 0.845189 | 1(Win) | true |
| Jsonifier | 2846.23 | 0.212955 | 217.737ms | 5839 | 4890 | 84882.9 | 1956.45 | 0.202558 | 0.857453 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1905.72 | 0.36395 | 314.294ms | 5839 | 1280 | 144761 | 2922 | 0.15638 | 1.28679 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1901.47 | 0.125535 | 315.881ms | 5839 | 160 | 2162.45 | 2928.53 | 0.131852 | 1.28922 | 3(Tie) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9120.36 | 0.322683 | 74.5575ms | 6938 | 4890 | 26798.2 | 725.475 | 0.234969 | 0.261112 | 1(Win) | true |
| Glaze | 3817.17 | 0.586712 | 176.679ms | 6960 | 1280 | 133228 | 1738.87 | 0.105153 | 0.638154 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10181.5 | 0.179476 | 68.5968ms | 6938 | 80 | 108.829 | 649.862 | 0.175344 | 0.232571 | 1(Win) | true |
| Glaze | 4402.89 | 0.195219 | 155.12ms | 6960 | 80 | 692.909 | 1507.55 | 0.216047 | 0.551927 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2103.6 | 0.139374 | 225.213ms | 4857 | 30 | 282.547 | 2201.93 | 0.0952799 | 1.16162 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.93 | 0.227063 | 283.13ms | 4857 | 4890 | 199670 | 2814.21 | 0.603116 | 1.48868 | 2(Loss) | true |
| Glaze | 1521.08 | 0.402714 | 306.727ms | 4857 | 640 | 96251.1 | 3045.2 | 0.0151388 | 1.61213 | 3(Loss) | true |
| simdjson (ondemand) | 752.84 | 0.0965486 | 627.695ms | 4857 | 30 | 1058.63 | 6152.7 | 0.141602 | 3.27306 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2874.06 | 0.157448 | 187.25ms | 4857 | 320 | 2060.48 | 1611.66 | 0.206347 | 0.846576 | 1(Win) | true |
| Jsonifier (two-stage) | 2130.7 | 0.18175 | 243.379ms | 4857 | 30 | 468.34 | 2173.93 | 0.553508 | 1.14698 | 2(Loss) | true |
| Glaze | 1982.05 | 0.0873806 | 261.372ms | 4857 | 160 | 667.2 | 2336.97 | 0.416528 | 1.23444 | 3(Loss) | true |
| simdjson (ondemand) | 805.679 | 0.159659 | 597.843ms | 4857 | 4890 | 412011 | 5749.19 | 0.310234 | 3.05583 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11837.6 | 0.110187 | 42.8257ms | 4857 | 160 | 29.7434 | 391.294 | 0.155175 | 0.194832 | 1(Win) | true |
| Glaze | 3466.43 | 0.222574 | 136.385ms | 4857 | 4890 | 43254.4 | 1336.25 | 0.0754316 | 0.699331 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13067.9 | 0.176044 | 39.6254ms | 4857 | 160 | 62.3 | 354.456 | 0.125035 | 0.17496 | 1(Win) | true |
| Glaze | 3899.84 | 0.314557 | 121.219ms | 4857 | 2560 | 35734 | 1187.74 | 0.0526158 | 0.619777 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2427.48 | 0.196666 | 266.532ms | 6701 | 4890 | 131081 | 2632.6 | 0.0698791 | 1.00874 | 1(Win) | true |
| Jsonifier (two-stage) | 2165.43 | 0.373066 | 301.381ms | 6701 | 40 | 4848.66 | 2951.18 | 0.0466133 | 1.13219 | 2(Loss) | true |
| Glaze | 1755.46 | 0.09845 | 372.181ms | 6701 | 80 | 1027.58 | 3640.39 | 0.298866 | 1.39933 | 3(Loss) | true |
| simdjson (ondemand) | 1022.57 | 0.0989773 | 628.346ms | 6701 | 30 | 1147.84 | 6249.5 | 0.402176 | 2.40975 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3192.55 | 0.0376361 | 226.832ms | 6701 | 160 | 90.8099 | 2001.71 | 0.0705148 | 0.764545 | 1(Win) | true |
| Jsonifier (two-stage) | 2669.94 | 0.0921864 | 264.475ms | 6701 | 80 | 389.493 | 2393.53 | 0.0469797 | 0.916839 | 2(Loss) | true |
| Glaze | 2230.95 | 0.218195 | 311.662ms | 6701 | 2560 | 100007 | 2864.51 | 0.0278266 | 1.09907 | 3(Loss) | true |
| simdjson (ondemand) | 1103.96 | 0.14787 | 597.65ms | 6701 | 4890 | 358294 | 5788.76 | 0.199709 | 2.23036 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11684.9 | 0.238239 | 62.0616ms | 7376 | 640 | 1316.43 | 601.998 | 0.847289 | 0.202165 | 1(Win) | true |
| Glaze | 3162.81 | 0.106028 | 228.506ms | 7376 | 30 | 166.823 | 2224.07 | 0.013487 | 0.772781 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14153.5 | 0.342871 | 54.3151ms | 7376 | 40 | 116.154 | 497 | 0.0469704 | 0.165649 | 1(Win) | true |
| Glaze | 3363.1 | 0.215009 | 213.063ms | 7376 | 4890 | 98897.2 | 2091.61 | 0.345668 | 0.726241 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2361.03 | 0.309857 | 73.1947ms | 1691 | 30 | 134.378 | 683.033 | 0.342784 | 1.00654 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1802.39 | 0.259667 | 93.4407ms | 1691 | 4890 | 26395.6 | 894.736 | 0.317598 | 1.3308 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1797.15 | 0.440215 | 91.6768ms | 1691 | 4890 | 76306 | 897.346 | 0.3513 | 1.33492 | 2(Tie) | true |
| simdjson (ondemand) | 1385.73 | 0.239693 | 119.454ms | 1691 | 4890 | 38049.7 | 1163.77 | 0.197287 | 1.74385 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2854.18 | 0.179888 | 65.9808ms | 1691 | 320 | 330.583 | 565.019 | 0.235058 | 0.825503 | 1(Win) | true |
| Jsonifier (two-stage) | 2439.73 | 0.290144 | 80.9572ms | 1691 | 30 | 110.345 | 661 | 0.251509 | 0.974256 | 2(Loss) | true |
| Glaze | 2194.51 | 0.130086 | 83.5658ms | 1691 | 80 | 73.1074 | 734.862 | 0.0357082 | 1.08585 | 3(Loss) | true |
| simdjson (ondemand) | 1642.7 | 0.119524 | 109.298ms | 1691 | 640 | 881.175 | 981.712 | 0.506418 | 1.46241 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12423.1 | 0.482588 | 18.4692ms | 1996 | 40 | 21.8712 | 153.225 | 0.190715 | 0.163753 | 1(Win) | true |
| Glaze | 4462.56 | 0.121709 | 46.15ms | 1996 | 320 | 86.2476 | 426.556 | 0.195955 | 0.518758 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13897.9 | 0.0850732 | 16.4938ms | 1996 | 2560 | 34.7573 | 136.965 | 0.0789381 | 0.142142 | 1(Win) | true |
| Glaze | 4968.93 | 0.128957 | 41.7805ms | 1996 | 160 | 39.0489 | 383.087 | 0.0620347 | 0.462779 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2557.3 | 0.386212 | 83.2183ms | 2158 | 2560 | 24730.4 | 804.766 | 0.845761 | 0.934776 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.33 | 0.132769 | 100.071ms | 2158 | 160 | 254.547 | 950.006 | 0.414206 | 1.10953 | 2(Loss) | true |
| Glaze | 2046.72 | 0.0882402 | 106.577ms | 2158 | 160 | 125.962 | 1005.52 | 0.0609506 | 1.17623 | 3(Loss) | true |
| simdjson (ondemand) | 1721.48 | 0.252976 | 124.402ms | 2158 | 30 | 274.397 | 1195.5 | 0.197573 | 1.4036 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3236.63 | 0.259306 | 72.2723ms | 2158 | 4890 | 13293.9 | 635.856 | 0.0880445 | 0.731691 | 1(Win) | true |
| Jsonifier (two-stage) | 2896.24 | 0.135103 | 82.6577ms | 2158 | 160 | 147.464 | 710.587 | 0.299905 | 0.822252 | 2(Loss) | true |
| Glaze | 2320.05 | 0.117177 | 98.935ms | 2158 | 320 | 345.733 | 887.062 | 0.151713 | 1.03411 | 3(Loss) | true |
| simdjson (ondemand) | 2016.52 | 0.0723924 | 112.993ms | 2158 | 320 | 174.676 | 1020.58 | 0.0523871 | 1.19308 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13706.2 | 0.137746 | 23.2426ms | 2866 | 640 | 48.2902 | 199.416 | 1.00989 | 0.155536 | 1(Win) | true |
| Glaze | 4216.21 | 0.25716 | 70.9251ms | 2866 | 30 | 83.3747 | 648.267 | 0.0976011 | 0.563899 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16353.8 | 0.251765 | 20.3772ms | 2866 | 160 | 28.3286 | 167.131 | 0.220149 | 0.126245 | 1(Win) | true |
| Glaze | 4896.22 | 0.22507 | 60.9493ms | 2866 | 30 | 47.3575 | 558.233 | 0.534537 | 0.479867 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2169.66 | 0.317346 | 198.72ms | 4390 | 2560 | 95995.7 | 1929.63 | 0.27595 | 1.12437 | 1(Win) | true |
| Jsonifier (two-stage) | 1676.17 | 0.485145 | 253.212ms | 4390 | 640 | 93976.1 | 2497.74 | 0.0659155 | 1.45997 | 2(Loss) | true |
| Glaze | 1568.02 | 0.359722 | 273.304ms | 4390 | 1280 | 118079 | 2670.01 | 0.0613209 | 1.56266 | 3(Loss) | true |
| simdjson (ondemand) | 967.319 | 0.101165 | 437.378ms | 4390 | 80 | 1533.69 | 4328.07 | 0.0109737 | 2.5432 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2451.48 | 0.260695 | 191.042ms | 4390 | 30 | 594.648 | 1707.8 | 0.185768 | 0.993789 | 1(Win) | true |
| Jsonifier (two-stage) | 1890.72 | 0.167522 | 246.092ms | 4390 | 4890 | 67286.3 | 2214.3 | 0.22302 | 1.29291 | 2(Loss) | true |
| Glaze | 1762.37 | 0.153923 | 261.857ms | 4390 | 40 | 534.815 | 2375.57 | 0.152124 | 1.38868 | 3(Loss) | true |
| simdjson (ondemand) | 1055.49 | 0.180821 | 421.363ms | 4390 | 40 | 2057.69 | 3966.53 | 0.232269 | 2.32859 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10630.2 | 0.161805 | 43.1306ms | 4390 | 160 | 64.9754 | 393.844 | 0.223257 | 0.216207 | 1(Win) | true |
| Glaze | 2651.63 | 0.554955 | 161.177ms | 4390 | 640 | 49135.8 | 1578.89 | 0.26117 | 0.917385 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11515.2 | 0.339141 | 40.529ms | 4390 | 40 | 60.8147 | 363.575 | 1.35435 | 0.19869 | 1(Win) | true |
| Glaze | 2804.83 | 0.296954 | 153.435ms | 4390 | 80 | 1571.75 | 1492.65 | 0.48301 | 0.866091 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3341.48 | 0.118384 | 274.321ms | 9378 | 80 | 803.189 | 2676.53 | 0.131527 | 0.733135 | 1(Win) | true |
| Jsonifier (two-stage) | 3216.01 | 0.180705 | 291.882ms | 9378 | 40 | 1010.15 | 2780.95 | 0.448493 | 0.762415 | 2(Loss) | true |
| Glaze | 2366.35 | 0.109396 | 382.949ms | 9378 | 40 | 683.794 | 3779.47 | 0.261915 | 1.03868 | 3(Loss) | true |
| simdjson (ondemand) | 1961.2 | 0.16237 | 460.464ms | 9378 | 4890 | 268102 | 4560.25 | 0.200048 | 1.25459 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3680.86 | 0.0987311 | 270.276ms | 9378 | 40 | 230.192 | 2429.75 | 0.0514721 | 0.664891 | 1(Win) | true |
| Jsonifier (two-stage) | 3382.73 | 0.275864 | 284.05ms | 9378 | 2560 | 136181 | 2643.89 | 0.0238996 | 0.724197 | 2(Loss) | true |
| Glaze | 2561.67 | 0.0651295 | 370.611ms | 9378 | 30 | 155.114 | 3491.3 | 0.0677416 | 0.958701 | 3(Loss) | true |
| simdjson (ondemand) | 2061.45 | 0.134141 | 455.154ms | 9378 | 4890 | 165619 | 4338.48 | 0.156352 | 1.19269 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15539.1 | 0.430698 | 73.2973ms | 11521 | 2560 | 23742 | 707.075 | 0.225188 | 0.15305 | 1(Win) | true |
| Glaze | 4898.93 | 0.437594 | 227.216ms | 11521 | 640 | 61645.3 | 2242.79 | 0.0244593 | 0.499166 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16768.9 | 0.0558282 | 69.9361ms | 11521 | 1280 | 171.273 | 655.219 | 0.0367109 | 0.1414 | 1(Win) | true |
| Glaze | 5462.6 | 0.0962548 | 208.447ms | 11521 | 30 | 112.447 | 2011.37 | 0.147713 | 0.446984 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2569.68 | 0.131423 | 177.357ms | 4669 | 320 | 1659.51 | 1732.78 | 0.0131635 | 0.947814 | 1(Win) | true |
| Jsonifier (two-stage) | 2194.4 | 0.171012 | 211.167ms | 4669 | 40 | 481.651 | 2029.12 | 0.0998964 | 1.1126 | 2(Loss) | true |
| Glaze | 1560.52 | 0.0824644 | 292.369ms | 4669 | 40 | 221.464 | 2853.35 | 0.0927871 | 1.57076 | 3(Loss) | true |
| simdjson (ondemand) | 573.745 | 0.255656 | 781.514ms | 4669 | 1280 | 503888 | 7760.78 | 0.563777 | 4.29928 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2855.82 | 0.27448 | 164.946ms | 4669 | 4890 | 89560.3 | 1559.17 | 0.462247 | 0.851257 | 1(Win) | true |
| Jsonifier (two-stage) | 2400.21 | 0.2227 | 195.694ms | 4669 | 30 | 512.051 | 1855.13 | 0.0215571 | 1.01535 | 2(Loss) | true |
| Glaze | 1643.83 | 0.265386 | 277.038ms | 4669 | 4890 | 252698 | 2708.74 | 0.0351583 | 1.49056 | 3(Loss) | true |
| simdjson (ondemand) | 613.544 | 0.319644 | 746.617ms | 4669 | 320 | 172203 | 7257.36 | 0.00973245 | 4.01929 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13549.9 | 0.396024 | 35.0662ms | 4669 | 640 | 1083.92 | 328.616 | 0.0447151 | 0.167509 | 1(Win) | true |
| Glaze | 3644.18 | 0.223074 | 127.17ms | 4669 | 30 | 222.878 | 1221.87 | 0.221463 | 0.663947 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15834.7 | 0.23138 | 31.6095ms | 4669 | 40 | 16.9333 | 281.2 | 0.330813 | 0.141556 | 1(Win) | true |
| Glaze | 3922.84 | 0.305244 | 115.842ms | 4669 | 4890 | 58701.7 | 1135.07 | 0.0286852 | 0.615778 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3531.97 | 0.289002 | 222.446ms | 7932 | 80 | 3064.96 | 2141.74 | 0.127654 | 0.692351 | 1(Win) | true |
| Jsonifier (two-stage) | 3258.82 | 0.142454 | 237.608ms | 7932 | 40 | 437.372 | 2321.25 | 0.104219 | 0.750712 | 2(Loss) | true |
| Glaze | 2002.81 | 0.0631434 | 388.884ms | 7932 | 40 | 227.512 | 3776.97 | 0.249795 | 1.22755 | 3(Loss) | true |
| simdjson (ondemand) | 966.36 | 0.0593443 | 807.143ms | 7932 | 40 | 863.189 | 7827.88 | 0.012883 | 2.55295 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3727.56 | 0.24464 | 209.583ms | 7932 | 4890 | 120525 | 2029.35 | 1.21246 | 0.655124 | 1(Win) | true |
| Jsonifier (two-stage) | 3437.2 | 0.326389 | 223.978ms | 7932 | 2560 | 132090 | 2200.79 | 0.224214 | 0.710962 | 2(Loss) | true |
| Glaze | 2069.67 | 0.207422 | 372.042ms | 7932 | 4890 | 281047 | 3654.95 | 0.0804078 | 1.18658 | 3(Loss) | true |
| simdjson (ondemand) | 995.654 | 0.122569 | 766.732ms | 7932 | 2560 | 221999 | 7597.56 | 0.111799 | 2.4771 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16354.8 | 0.24279 | 57.1861ms | 9249 | 40 | 68.584 | 539.325 | 0.334175 | 0.143991 | 1(Win) | true |
| Glaze | 3509.93 | 0.35717 | 250.145ms | 9249 | 640 | 51561.2 | 2513.02 | 0.29731 | 0.697388 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18335.4 | 0.182129 | 52.4186ms | 9249 | 30 | 23.0299 | 481.067 | 0.270965 | 0.127621 | 1(Win) | true |
| Glaze | 4104.05 | 0.121508 | 220.207ms | 9249 | 40 | 272.794 | 2149.22 | 0.0943089 | 0.595318 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 839.939 | 0.137188 | 536.944ms | 4604 | 40 | 2057.17 | 5227.43 | 0.0103609 | 2.93218 | 1(Win) | true |
| Jsonifier (two-stage) | 695.924 | 0.240044 | 635.602ms | 4604 | 1280 | 293588 | 6309.19 | 0.173523 | 3.54088 | 2(Loss) | true |
| Glaze | 608.537 | 0.188483 | 722.943ms | 4604 | 2560 | 473456 | 7215.2 | 0.0390387 | 4.05237 | 3(Loss) | true |
| simdjson (ondemand) | 503.84 | 0.182762 | 883.599ms | 4604 | 1280 | 324689 | 8714.51 | 0.237775 | 4.89831 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1012.5 | 0.248918 | 522.499ms | 4604 | 40 | 4660.77 | 4336.52 | 0.291982 | 2.42972 | 1(Win) | true |
| Jsonifier (two-stage) | 824.282 | 0.12022 | 628.528ms | 4604 | 4890 | 200532 | 5326.71 | 0.221001 | 2.98746 | 2(Loss) | true |
| Glaze | 690.267 | 0.165166 | 716.869ms | 4604 | 4890 | 539740 | 6360.89 | 0.088564 | 3.57112 | 3(Loss) | true |
| simdjson (ondemand) | 559.128 | 0.258948 | 869.812ms | 4604 | 40 | 16540 | 7852.8 | 0.472115 | 4.41092 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2445.54 | 0.076377 | 197.919ms | 4918 | 320 | 686.596 | 1917.84 | 0.10178 | 0.997664 | 1(Win) | true |
| Glaze | 809.617 | 0.0607227 | 550.529ms | 4604 | 30 | 325.338 | 5423.2 | 0.37077 | 3.04253 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2520.02 | 0.0943756 | 191.112ms | 4918 | 30 | 92.5575 | 1861.17 | 0.139502 | 0.967622 | 1(Win) | true |
| Glaze | 837.174 | 0.0840636 | 537.68ms | 4604 | 80 | 1555.05 | 5244.69 | 0.295851 | 2.94218 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2380.62 | 0.111404 | 730.714ms | 18245 | 4890 | 324205 | 7308.92 | 0.124314 | 1.03578 | 1(Win) | true |
| Jsonifier | 2175.42 | 0.15674 | 792.348ms | 18245 | 4890 | 768543 | 7998.36 | 0.302119 | 1.13386 | 2(Loss) | true |
| simdjson (ondemand) | 1821.93 | 0.1831 | 956.282ms | 18245 | 2560 | 782783 | 9550.17 | 0.126823 | 1.35491 | 3(Loss) | true |
| Glaze | 1652.22 | 0.233259 | 1051.55ms | 18245 | 1280 | 772399 | 10531.2 | 0.127128 | 1.49445 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2775.75 | 0.248089 | 714.823ms | 18245 | 2560 | 619127 | 6268.49 | 0.120435 | 0.887836 | 1(Win) | true |
| Jsonifier | 2544.99 | 0.524824 | 777.399ms | 18245 | 160 | 205999 | 6836.89 | 0.127963 | 0.968955 | 2(Loss) | true |
| simdjson (ondemand) | 1994.36 | 0.103798 | 992.524ms | 18245 | 4890 | 401018 | 8724.5 | 0.366582 | 1.23719 | 3(Loss) | true |
| Glaze | 1840.93 | 0.134537 | 1033.75ms | 18245 | 4890 | 790686 | 9451.63 | 0.302948 | 1.34097 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7052.55 | 0.0905653 | 347.874ms | 24893 | 30 | 278.809 | 3366.13 | 0.372921 | 0.348189 | 1(Win) | true |
| Glaze | 3715.36 | 0.0925978 | 639.092ms | 24579 | 40 | 1365.18 | 6309.05 | 0.177573 | 0.663511 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6784.25 | 0.194378 | 350.672ms | 24893 | 4890 | 226231 | 3499.25 | 0.265673 | 0.361991 | 1(Win) | true |
| Glaze | 4061.57 | 0.148231 | 582.317ms | 24579 | 40 | 2927.37 | 5771.25 | 0.350949 | 0.6066 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 903.422 | 0.388338 | 492.123ms | 4604 | 1280 | 455953 | 4860.1 | 0.160586 | 2.72475 | 1(Win) | true |
| Jsonifier (two-stage) | 775.455 | 0.43839 | 578.026ms | 4604 | 320 | 197165 | 5662.12 | 0.0380413 | 3.17648 | 2(Loss) | true |
| Glaze | 611.917 | 0.234326 | 724.315ms | 4604 | 1280 | 361856 | 7175.35 | 0.25321 | 4.02992 | 3(Loss) | true |
| simdjson (ondemand) | 495.949 | 0.233324 | 882.137ms | 4604 | 4890 | 2.08652e+06 | 8853.16 | 0.190006 | 4.97641 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1131.73 | 0.166985 | 478.682ms | 4604 | 4890 | 205233 | 3879.64 | 0.188203 | 2.17167 | 1(Win) | true |
| Jsonifier (two-stage) | 939.834 | 0.0934794 | 566.862ms | 4604 | 30 | 572.166 | 4671.8 | 0.212172 | 2.61919 | 2(Loss) | true |
| Glaze | 697.241 | 0.289451 | 714.105ms | 4604 | 2560 | 850540 | 6297.27 | 0.217904 | 3.53417 | 3(Loss) | true |
| simdjson (ondemand) | 556.708 | 0.137512 | 885.861ms | 4604 | 4890 | 575184 | 7886.92 | 0.0520794 | 4.43046 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2442.43 | 0.134844 | 196.633ms | 4918 | 320 | 2145.58 | 1920.29 | 0.0754526 | 0.999197 | 1(Win) | true |
| Glaze | 818.243 | 0.165592 | 536.761ms | 4604 | 4890 | 386093 | 5366.03 | 0.90962 | 3.01037 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2525.77 | 0.056746 | 189.727ms | 4918 | 320 | 355.311 | 1856.92 | 0.0791584 | 0.965725 | 1(Win) | true |
| Glaze | 844.721 | 0.152806 | 532.576ms | 4604 | 30 | 1892.56 | 5197.83 | 0.0436269 | 2.91547 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2757.7 | 0.10148 | 685.01ms | 18245 | 30 | 1229.91 | 6309.53 | 0.353762 | 0.893646 | 1(Win) | true |
| Jsonifier | 2428.59 | 0.187529 | 720.524ms | 18245 | 2560 | 462122 | 7164.56 | 0.167526 | 1.01536 | 2(Loss) | true |
| simdjson (ondemand) | 1839.42 | 0.320798 | 959.522ms | 18245 | 640 | 589345 | 9459.39 | 0.186585 | 1.34206 | 3(Loss) | true |
| Glaze | 1727.97 | 0.112286 | 1015.59ms | 18245 | 40 | 5113.54 | 10069.5 | 0.0210989 | 1.42882 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2938.11 | 0.17628 | 677.577ms | 18245 | 30 | 3269.47 | 5922.1 | 0.506882 | 0.838308 | 1(Win) | true |
| Jsonifier | 2785.41 | 0.0678504 | 712.991ms | 18245 | 80 | 1437.15 | 6246.75 | 0.278567 | 0.884862 | 2(Loss) | true |
| simdjson (ondemand) | 1922.04 | 0.130061 | 998.16ms | 18245 | 4890 | 677904 | 9052.79 | 0.2269 | 1.28376 | 3(Loss) | true |
| Glaze | 1872.21 | 0.134566 | 1013.08ms | 18245 | 2560 | 400397 | 9293.73 | 0.312732 | 1.31848 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6743.55 | 0.340021 | 353.66ms | 24893 | 40 | 5731.27 | 3520.38 | 0.34323 | 0.364255 | 1(Win) | true |
| Glaze | 3712.68 | 0.128323 | 643.486ms | 24579 | 40 | 2625.58 | 6313.6 | 0.117345 | 0.66396 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6954.28 | 0.19233 | 346.313ms | 24893 | 2560 | 110353 | 3413.7 | 0.0798303 | 0.353123 | 1(Win) | true |
| Glaze | 3948.26 | 0.167531 | 594.227ms | 24579 | 4890 | 483742 | 5936.88 | 0.14345 | 0.624033 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2104.43 | 0.115057 | 238.899ms | 5094 | 30 | 211.637 | 2308.47 | 0.11565 | 1.16319 | 1(Win) | true |
| Jsonifier (two-stage) | 1601.1 | 0.56347 | 314.791ms | 5094 | 640 | 187070 | 3034.18 | 0.00144188 | 1.53199 | 2(Loss) | true |
| Glaze | 1212.76 | 0.184744 | 428.511ms | 5094 | 4890 | 267802 | 4005.75 | 0.605981 | 2.02756 | 3(Loss) | true |
| simdjson (ondemand) | 833.127 | 0.17548 | 584.191ms | 5094 | 2560 | 268033 | 5831.06 | 0.438484 | 2.95714 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2593.62 | 0.228296 | 235.932ms | 5094 | 2560 | 46810.2 | 1873.06 | 0.126206 | 0.940596 | 1(Win) | true |
| Jsonifier (two-stage) | 1765.59 | 0.811891 | 305.043ms | 5094 | 40 | 19961.5 | 2751.5 | 0.123722 | 1.3874 | 2(Loss) | true |
| Glaze | 1469.47 | 0.330031 | 377.958ms | 5094 | 2560 | 304752 | 3305.97 | 0.0583476 | 1.67098 | 3(Loss) | true |
| simdjson (ondemand) | 964.891 | 0.142259 | 550.229ms | 5094 | 4890 | 250859 | 5034.78 | 0.367805 | 2.55077 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13064.5 | 0.322761 | 40.9264ms | 5094 | 40 | 57.6179 | 371.85 | 0.201288 | 0.175697 | 1(Win) | true |
| Glaze | 3170.72 | 0.218517 | 155.16ms | 5094 | 4890 | 54812.5 | 1532.15 | 0.0262368 | 0.766247 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14675.7 | 0.102323 | 37.3547ms | 5094 | 40 | 4.5891 | 331.025 | 0.153328 | 0.154628 | 1(Win) | true |
| Glaze | 3437.54 | 0.198634 | 144.789ms | 5094 | 4890 | 38533.6 | 1413.22 | 0.497952 | 0.70544 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2635.32 | 0.197729 | 294.774ms | 8051 | 4890 | 162287 | 2913.52 | 0.171036 | 0.930576 | 1(Win) | true |
| Jsonifier (two-stage) | 2236.83 | 0.348958 | 351.098ms | 8051 | 640 | 91825.1 | 3432.55 | 0.095866 | 1.09771 | 2(Loss) | true |
| Glaze | 1551.65 | 0.180192 | 497.785ms | 8051 | 4890 | 388774 | 4948.32 | 0.412352 | 1.58667 | 3(Loss) | true |
| simdjson (ondemand) | 1281.16 | 0.168375 | 601.012ms | 8051 | 4890 | 497920 | 5993.03 | 0.315106 | 1.92328 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3194.24 | 0.300561 | 290.529ms | 8051 | 2560 | 133619 | 2403.71 | 0.297366 | 0.766213 | 1(Win) | true |
| Jsonifier (two-stage) | 2717.38 | 0.0589079 | 332.642ms | 8051 | 160 | 443.269 | 2825.53 | 0.0179202 | 0.902135 | 2(Loss) | true |
| Glaze | 1860.41 | 0.126862 | 469.241ms | 8051 | 4890 | 134046 | 4127.06 | 0.092582 | 1.32189 | 3(Loss) | true |
| simdjson (ondemand) | 1456.97 | 0.230473 | 581.594ms | 8051 | 1280 | 188820 | 5269.86 | 0.00161594 | 1.68955 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16344.4 | 0.331497 | 56.3917ms | 9255 | 320 | 1025.48 | 540.019 | 0.351755 | 0.14354 | 1(Win) | true |
| Glaze | 3689.23 | 0.222215 | 242.402ms | 9255 | 2560 | 72355.1 | 2392.44 | 0.0795494 | 0.663335 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18237 | 0.302198 | 53.6151ms | 9255 | 40 | 85.5635 | 483.975 | 0.674317 | 0.128025 | 1(Win) | true |
| Glaze | 4248.19 | 0.158425 | 216.055ms | 9255 | 40 | 433.362 | 2077.65 | 0.005615 | 0.575119 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7092.94 | 0.145173 | 42.6003ms | 2889 | 80 | 25.4391 | 388.438 | 0.0289538 | 0.324191 | 1(Win) | true |
| Jsonifier | 6846.51 | 0.141262 | 43.6329ms | 2889 | 160 | 51.704 | 402.419 | 0.260044 | 0.337273 | 2(Loss) | true |
| simdjson (ondemand) | 6118.51 | 0.123885 | 48.2368ms | 2889 | 80 | 24.8962 | 450.3 | 0.311873 | 0.37963 | 3(Loss) | true |
| Glaze | 3130.68 | 0.290455 | 90.9605ms | 2889 | 4890 | 31950.9 | 880.053 | 0.172051 | 0.765828 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7427.57 | 0.163853 | 40.7701ms | 2889 | 80 | 29.553 | 370.938 | 0.260153 | 0.308645 | 1(Win) | true |
| Jsonifier | 7258.55 | 0.228719 | 41.8506ms | 2889 | 40 | 30.1481 | 379.575 | 0.0812972 | 0.316987 | 2(Loss) | true |
| simdjson (ondemand) | 6267.53 | 0.35369 | 47.3114ms | 2889 | 160 | 386.784 | 439.594 | 0.0696181 | 0.369423 | 3(Loss) | true |
| Glaze | 3222.42 | 0.18041 | 89.7987ms | 2889 | 30 | 71.3793 | 855 | 0.117096 | 0.74336 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8040.5 | 0.273894 | 49.7067ms | 3808 | 80 | 122.429 | 451.663 | 0.438113 | 0.288971 | 1(Win) | true |
| Jsonifier | 7681.84 | 0.307071 | 52.3244ms | 3808 | 40 | 84.2949 | 472.75 | 0.0669391 | 0.302967 | 2(Loss) | true |
| simdjson (ondemand) | 7322.13 | 0.161506 | 53.1248ms | 3808 | 40 | 25.666 | 495.975 | 0.38625 | 0.320358 | 3(Loss) | true |
| Glaze | 3648.28 | 0.283243 | 101.841ms | 3808 | 4890 | 38872.8 | 995.427 | 0.155077 | 0.660057 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 8148.06 | 0.402017 | 50.1543ms | 3808 | 40 | 128.421 | 445.7 | 0.149802 | 0.284368 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 8148.06 | 0.645734 | 49.1498ms | 3808 | 30 | 248.493 | 445.7 | 0.0748447 | 0.285811 | 1(Tie) | true |
| simdjson (ondemand) | 7210.48 | 0.641136 | 53.212ms | 3808 | 4890 | 50988.8 | 503.655 | 0.28017 | 0.32357 | 3(Loss) | true |
| Glaze | 3548.76 | 0.362027 | 105.98ms | 3808 | 4890 | 67116.8 | 1023.34 | 0.400591 | 0.678655 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2430.17 | 0.213931 | 118.236ms | 2889 | 30 | 176.478 | 1133.73 | 0.232812 | 0.992962 | 1(Win) | true |
| Glaze | 2052.93 | 0.307759 | 140.755ms | 2889 | 30 | 511.789 | 1342.07 | 0.0298137 | 1.18014 | 2(Loss) | true |
| Jsonifier (two-stage) | 1848 | 0.296687 | 151.826ms | 2889 | 160 | 3130.49 | 1490.89 | 0.897978 | 1.31395 | 3(Loss) | true |
| simdjson (ondemand) | 1027.13 | 0.089597 | 288.618ms | 2889 | 30 | 173.283 | 2682.4 | 0.373883 | 2.3884 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2719.14 | 0.157192 | 111.664ms | 2889 | 40 | 101.474 | 1013.25 | 0.24776 | 0.887773 | 1(Win) | true |
| Glaze | 2237.24 | 0.159117 | 134.011ms | 2889 | 40 | 153.59 | 1231.5 | 0.0730282 | 1.08128 | 2(Loss) | true |
| Jsonifier (two-stage) | 2003.32 | 0.175582 | 146.44ms | 2889 | 80 | 466.491 | 1375.3 | 0.0181812 | 1.21033 | 3(Loss) | true |
| simdjson (ondemand) | 1040.6 | 0.0613658 | 276.932ms | 2889 | 30 | 79.1954 | 2647.67 | 0.377519 | 2.3522 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10918.2 | 0.153855 | 28.7915ms | 2963 | 640 | 101.478 | 258.811 | 1.00555 | 0.202654 | 1(Win) | true |
| Glaze | 4731.84 | 0.460116 | 63.6029ms | 2963 | 40 | 301.994 | 597.175 | 0.33744 | 0.498608 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13483.2 | 0.465666 | 24.629ms | 2963 | 40 | 38.0968 | 209.575 | 0.612098 | 0.160969 | 1(Win) | true |
| Glaze | 5388.17 | 0.232494 | 57.5424ms | 2963 | 30 | 44.5989 | 524.433 | 0.379915 | 0.438103 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2807.57 | 0.137155 | 134.035ms | 3808 | 40 | 125.897 | 1293.5 | 0.219525 | 0.862487 | 1(Win) | true |
| Jsonifier (two-stage) | 2452.65 | 0.479564 | 151.606ms | 3808 | 2560 | 129079 | 1480.68 | 0.0078623 | 0.990007 | 2(Loss) | true |
| Glaze | 2147.2 | 0.0661195 | 175.767ms | 3808 | 160 | 200.09 | 1691.31 | 0.0103481 | 1.134 | 3(Loss) | true |
| simdjson (ondemand) | 1277.93 | 0.1096 | 289.189ms | 3808 | 40 | 388.025 | 2841.78 | 0.0419163 | 1.91926 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3134.2 | 0.149834 | 126.483ms | 3808 | 30 | 90.4241 | 1158.7 | 0.141162 | 0.771271 | 1(Win) | true |
| Jsonifier (two-stage) | 2668.98 | 0.318569 | 146.098ms | 3808 | 30 | 563.678 | 1360.67 | 0.00489932 | 0.908316 | 2(Loss) | true |
| Glaze | 2317.89 | 0.11079 | 168.858ms | 3808 | 30 | 90.392 | 1566.77 | 0.294463 | 1.04917 | 3(Loss) | true |
| simdjson (ondemand) | 1297.54 | 0.363164 | 284.229ms | 3808 | 2560 | 264483 | 2798.83 | 0.67249 | 1.88822 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9500.29 | 0.660934 | 45.483ms | 4300 | 40 | 325.567 | 431.65 | 0.388462 | 0.243797 | 1(Win) | true |
| Glaze | 3887.19 | 0.132181 | 110.636ms | 4300 | 320 | 622.239 | 1054.95 | 0.080934 | 0.620223 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12437.4 | 0.373814 | 36.0485ms | 4300 | 4890 | 7428.44 | 329.715 | 0.542412 | 0.182635 | 1(Win) | true |
| Glaze | 4653.48 | 0.119535 | 95.6992ms | 4300 | 30 | 33.2885 | 881.233 | 0.0264851 | 0.51655 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25586.6 | 0.122905 | 1754.47ms | 466906 | 2560 | 1.17114e+06 | 17402.7 | 0.425395 | 0.0966029 | 1(Win) | true |
| simdjson (ondemand) | 22754.4 | 0.171527 | 1963.4ms | 466906 | 2560 | 2.88427e+06 | 19568.8 | 0.157035 | 0.10865 | 2(Loss) | true |
| Glaze | 2544.94 | 0.144149 | 8927.24ms | 466906 | 640 | 4.07107e+07 | 174966 | 0.0211631 | 0.972667 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25379.4 | 0.121802 | 1772.62ms | 466906 | 2560 | 1.16909e+06 | 17544.8 | 0.271582 | 0.0973928 | 1(Win) | true |
| simdjson (ondemand) | 22821.4 | 0.121771 | 1957.92ms | 466906 | 4890 | 2.7604e+06 | 19511.3 | 0.0925504 | 0.108321 | 2(Loss) | true |
| Glaze | 2594.47 | 0.329287 | 8971.15ms | 466906 | 40 | 1.27753e+07 | 171625 | 0.0627379 | 0.954094 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5384.26 | 0.117167 | 6258.98ms | 699405 | 2560 | 5.39327e+07 | 123880 | 0.803751 | 0.459711 | 1(Win) | true |
| Glaze | 3702.31 | 0.123353 | 9493.7ms | 699405 | 640 | 3.16076e+07 | 180159 | 0.276246 | 0.668589 | 2(Loss) | true |
| simdjson (ondemand) | 2417.03 | 0.168186 | 7771.16ms | 767297 | 160 | 4.14821e+07 | 302748 | 0.207789 | 1.02416 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5632 | 0.185874 | 6078.78ms | 699405 | 320 | 1.55067e+07 | 118431 | 0.241998 | 0.439479 | 1(Win) | true |
| Glaze | 3598.91 | 0.109723 | 9535.99ms | 699405 | 640 | 2.6466e+07 | 185335 | 0.662175 | 0.687818 | 2(Loss) | true |
| simdjson (ondemand) | 2376.96 | 0.216504 | 7926.69ms | 767297 | 30 | 1.3327e+07 | 307852 | 0.010426 | 1.04144 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3786.13 | 0.414322 | 8041.56ms | 631514 | 30 | 1.30308e+07 | 159070 | 0.012407 | 0.653784 | 1(Win) | true |
| Glaze | 2487.49 | 0.0990273 | 6175.16ms | 631514 | 320 | 1.83951e+07 | 242115 | 0.140775 | 0.995185 | 2(Loss) | true |
