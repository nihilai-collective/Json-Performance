# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1020-azure using the Clang 24.0.0 compiler).  

Latest results: (Dec 05, 2026)
#### Here are the commits we used:
----
| Jsonifier: [37d34a6](https://github.com/nihilai-collective/Jsonifier/commit/37d34a6)  
| Glaze: [bc55f19d](https://github.com/stephenberry/glaze/commit/bc55f19d)  
| simdjson: [63f98b70f](https://github.com/simdjson/simdjson/commit/63f98b70f)  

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
*Generated with BenchmarkSuite commit: [e9bab72](https://github.com/nihilai-collective/benchmarksuite/commit/e9bab72)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1509.86 | 0.863746 | 59.8655ms | 905 | 40 | 975.112 | 571.625 | 0.971589 | 1.55923 | 1(Win) | true |
| Glaze | 1287.83 | 0.0981426 | 73.2786ms | 905 | 640 | 276.87 | 670.178 | 1.93876 | 1.84306 | 2(Loss) | true |
| simdjson (ondemand) | 372.969 | 1.0799 | 207.327ms | 905 | 30 | 18734.4 | 2314.07 | 0.345461 | 6.55599 | 3(Loss) | true |

----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1741.28 | 0.0956336 | 54.6088ms | 905 | 160 | 35.9503 | 495.656 | 1.17018 | 1.34404 | 1(Win) | true |
| Glaze | 1346.61 | 0.0985816 | 69.9047ms | 905 | 40 | 15.9686 | 640.925 | 0.212383 | 1.75884 | 2(Loss) | true |
| simdjson (ondemand) | 418.101 | 0.237553 | 220.697ms | 905 | 2560 | 61559.6 | 2064.28 | 0.220233 | 5.84161 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2219.27 | 0.18301 | 44.0233ms | 905 | 30 | 15.1966 | 388.9 | 0.350188 | 1.0389 | 1(Win) | true |
| Glaze | 190.063 | 0.161098 | 456.465ms | 905 | 80 | 4281.27 | 4541 | 0.10416 | 12.9467 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3671.1 | 0.168966 | 32.8839ms | 905 | 160 | 25.2478 | 235.1 | 0.159253 | 0.591789 | 1(Win) | true |
| Glaze | 923.192 | 0.123569 | 104.627ms | 905 | 160 | 213.527 | 934.881 | 0.340458 | 2.60243 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1198.99 | 0.443166 | 149.995ms | 1811 | 30 | 1222.53 | 1440.47 | 0.0693738 | 2.02619 | 1(Win) | true |
| Glaze | 837.871 | 0.267659 | 214.692ms | 1811 | 40 | 1217.6 | 2061.3 | 0.101774 | 2.91438 | 2(Loss) | true |
| simdjson (ondemand) | 358.976 | 0.192478 | 484.365ms | 1811 | 2560 | 219538 | 4811.2 | 0.145922 | 6.85725 | 3(Loss) | true |

----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1273.42 | 0.151359 | 139.155ms | 1811 | 160 | 674.261 | 1356.27 | 0.129324 | 1.90572 | 1(Win) | true |
| Glaze | 858.827 | 0.303832 | 205.315ms | 1811 | 2560 | 95572.6 | 2011 | 1.13005 | 2.84294 | 2(Loss) | true |
| simdjson (ondemand) | 371.562 | 0.214981 | 468.757ms | 1811 | 2560 | 255631 | 4648.22 | 0.467652 | 6.62394 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 395.79 | 0.071271 | 497.098ms | 1997 | 160 | 1881.8 | 4811.87 | 0.0676255 | 6.2198 | 1(Win) | true |
| Glaze | 269.371 | 0.189647 | 659.114ms | 1798 | 30 | 4372.11 | 6365.6 | 0.369373 | 9.15295 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1046.21 | 0.191758 | 195.603ms | 1997 | 30 | 365.551 | 1820.37 | 0.638623 | 2.33435 | 1(Win) | true |
| Glaze | 564.711 | 0.218784 | 318.529ms | 1798 | 30 | 1323.98 | 3036.43 | 0.0648109 | 4.34822 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1501.5 | 0.314628 | 89.1519ms | 1313 | 40 | 275.382 | 833.95 | 0.0778816 | 1.59547 | 1(Win) | true |
| Glaze | 858.286 | 0.0593452 | 155.55ms | 1313 | 80 | 59.969 | 1458.92 | 0.0359984 | 2.83039 | 2(Loss) | true |
| simdjson (ondemand) | 323.167 | 0.170098 | 391.038ms | 1313 | 4890 | 212413 | 3874.69 | 0.454744 | 7.60393 | 3(Loss) | true |

----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1685.58 | 0.160016 | 79.1914ms | 1313 | 40 | 56.5224 | 742.875 | 0.0661405 | 1.41573 | 1(Win) | true |
| Glaze | 895.889 | 0.300275 | 143.929ms | 1313 | 2560 | 45092 | 1397.69 | 0.774072 | 2.70806 | 2(Loss) | true |
| simdjson (ondemand) | 344.971 | 0.0420274 | 373.488ms | 1313 | 40 | 93.0872 | 3629.8 | 0.0303139 | 7.12129 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1203.35 | 0.137116 | 114.209ms | 1313 | 40 | 81.4301 | 1040.58 | 0.410738 | 2.00242 | 1(Win) | true |
| Glaze | 260.139 | 0.317043 | 482.849ms | 1313 | 1280 | 298101 | 4813.47 | 0.136685 | 9.46206 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2035.06 | 0.863621 | 70.6823ms | 1313 | 30 | 847.114 | 615.3 | 1.50115 | 1.16291 | 1(Win) | true |
| Glaze | 1045.9 | 0.119235 | 130.947ms | 1313 | 40 | 81.5122 | 1197.22 | 0.0173983 | 2.30988 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1378.35 | 0.317942 | 293.832ms | 4215 | 2560 | 220097 | 2916.35 | 0.0950694 | 1.77905 | 1(Win) | true |
| Glaze | 909.513 | 0.350931 | 442.303ms | 4215 | 2560 | 615829 | 4419.66 | 0.0365069 | 2.705 | 2(Loss) | true |
| simdjson (ondemand) | 744.925 | 0.685432 | 541.559ms | 4215 | 320 | 437774 | 5396.17 | 0.227133 | 3.30659 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2186.6 | 0.24355 | 246.309ms | 4215 | 4890 | 98026.4 | 1838.35 | 0.470648 | 1.11537 | 1(Win) | true |
| Glaze | 1198.03 | 0.324214 | 381.552ms | 4215 | 1280 | 151474 | 3355.3 | 0.117562 | 2.04942 | 2(Loss) | true |
| simdjson (ondemand) | 906.847 | 0.221956 | 479.762ms | 4215 | 2560 | 247800 | 4432.65 | 0.248209 | 2.7132 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1692.49 | 0.122262 | 247.067ms | 4215 | 40 | 337.279 | 2375.05 | 0.911594 | 1.44664 | 1(Win) | true |
| Glaze | 832.703 | 0.776286 | 494.043ms | 4215 | 160 | 224687 | 4827.34 | 0.088896 | 2.95648 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5881.11 | 0.101445 | 80.5158ms | 4215 | 40 | 19.2308 | 683.5 | 0.12207 | 0.403867 | 1(Win) | true |
| Glaze | 2167.36 | 0.541764 | 196.651ms | 4215 | 1280 | 129230 | 1854.67 | 0.00214834 | 1.12512 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1484.61 | 0.66171 | 79.2176ms | 1213 | 30 | 797.545 | 779.2 | 0.00427807 | 1.60679 | 1(Win) | true |
| Glaze | 859.95 | 0.283244 | 137.12ms | 1213 | 4890 | 70991.3 | 1345.2 | 0.163658 | 2.81928 | 2(Loss) | true |
| simdjson (ondemand) | 302.697 | 0.135201 | 393.994ms | 1213 | 30 | 800.92 | 3821.67 | 0.287006 | 8.11998 | 3(Loss) | true |

----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1746.91 | 0.329886 | 70.0654ms | 1213 | 40 | 190.882 | 662.2 | 0.271084 | 1.35672 | 1(Win) | true |
| Glaze | 909.162 | 0.319943 | 129.968ms | 1213 | 80 | 1325.78 | 1272.39 | 0.274844 | 2.66395 | 2(Loss) | true |
| simdjson (ondemand) | 303.215 | 0.166483 | 415.182ms | 1213 | 4890 | 197273 | 3815.14 | 0.33058 | 8.10603 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1171.99 | 0.303313 | 101.542ms | 1213 | 4890 | 43829.3 | 987.044 | 0.39321 | 2.05286 | 1(Win) | true |
| Glaze | 243.631 | 0.408593 | 476.503ms | 1213 | 320 | 120444 | 4748.19 | 0.37881 | 10.1038 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2218.72 | 0.0960482 | 63.9629ms | 1213 | 320 | 80.2499 | 521.384 | 0.394617 | 1.0577 | 1(Win) | true |
| Glaze | 915.775 | 0.125167 | 136.395ms | 1213 | 160 | 399.985 | 1263.2 | 0.298744 | 2.64269 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1614.06 | 0.049707 | 5683.81ms | 94653 | 4890 | 3.77898e+06 | 55926.2 | 0.698726 | 1.53316 | 1(Win) | true |
| Jsonifier | 1546.1 | 0.0664471 | 5923.51ms | 94653 | 2560 | 3.85288e+06 | 58384.4 | 0.0470408 | 1.60058 | 2(Loss) | true |
| Glaze | 1356.48 | 0.0532975 | 6764.67ms | 94653 | 4890 | 6.15124e+06 | 66545.8 | 0.243777 | 1.82439 | 3(Loss) | true |
| simdjson (ondemand) | 1069.11 | 0.0487499 | 8532.74ms | 94653 | 2560 | 4.3372e+06 | 84432.8 | 0.0461526 | 2.31508 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2415.96 | 0.0557706 | 5070.35ms | 94653 | 4890 | 2.12329e+06 | 37363.3 | 0.193568 | 1.02405 | 1(Win) | true |
| Jsonifier | 2263.76 | 0.256605 | 5325.73ms | 94653 | 160 | 1.67517e+06 | 39875.3 | 0.106225 | 1.09292 | 2(Loss) | true |
| Glaze | 1885.26 | 0.404568 | 6213.54ms | 94653 | 40 | 1.50096e+06 | 47880.9 | 0.114945 | 1.31253 | 3(Loss) | true |
| simdjson (ondemand) | 1391.39 | 0.117145 | 7956.81ms | 94653 | 640 | 3.69659e+06 | 64876.4 | 0.011104 | 1.77861 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17527.3 | 0.149604 | 520.929ms | 94653 | 40 | 2374.59 | 5150.15 | 0.0869768 | 0.140454 | 1(Win) | true |
| Glaze | 5108.93 | 0.0955497 | 1797.29ms | 94653 | 4890 | 1.39373e+06 | 17668.7 | 0.120372 | 0.483844 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17494.5 | 0.527219 | 516.249ms | 94653 | 320 | 236808 | 5159.79 | 0.156797 | 0.140755 | 1(Win) | true |
| Glaze | 5612.58 | 0.284747 | 1618.98ms | 94653 | 640 | 1.34228e+06 | 16083.2 | 0.0163187 | 0.440361 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1885.34 | 0.187134 | 6387.03ms | 124597 | 2560 | 3.56107e+07 | 63025.6 | 0.00850793 | 1.31262 | 1(Win) | true |
| Jsonifier | 1747.64 | 0.261126 | 6712.81ms | 124597 | 320 | 1.00869e+07 | 67991.5 | 0.0249864 | 1.41607 | 2(Loss) | true |
| Glaze | 1526.67 | 0.0881961 | 7660.9ms | 124597 | 1280 | 6.03159e+06 | 77832.5 | 0.0577203 | 1.62113 | 3(Loss) | true |
| simdjson (ondemand) | 1387.05 | 0.198042 | 8902.8ms | 124597 | 80 | 2.30269e+06 | 85667.1 | 0.118298 | 1.78441 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2655.4 | 0.0908323 | 5751.36ms | 124597 | 4890 | 8.07874e+06 | 44748.3 | 0.0527531 | 0.931813 | 1(Win) | true |
| Jsonifier | 2506.88 | 0.0886746 | 6120.49ms | 124597 | 4890 | 8.63883e+06 | 47399.5 | 0.384624 | 0.987079 | 2(Loss) | true |
| Glaze | 2079.56 | 0.247945 | 7213.93ms | 124597 | 160 | 3.21146e+06 | 57139.5 | 0.0499077 | 1.19002 | 3(Loss) | true |
| simdjson (ondemand) | 1725.62 | 0.0950827 | 8316.09ms | 124597 | 2560 | 1.09741e+07 | 68859.2 | 0.130808 | 1.43416 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18625 | 0.294554 | 739.307ms | 136037 | 640 | 269422 | 6965.64 | 0.0527195 | 0.132405 | 1(Win) | true |
| Glaze | 5738.88 | 0.759833 | 2264.18ms | 136076 | 80 | 2.36176e+06 | 22612.8 | 0.896736 | 0.430876 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19322.8 | 0.412568 | 695.772ms | 136037 | 320 | 245536 | 6714.1 | 0.4327 | 0.12762 | 1(Win) | true |
| Glaze | 6429.09 | 0.211066 | 2057.58ms | 136076 | 320 | 580829 | 20185.1 | 0.809236 | 0.384582 | 2(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 797.887 | 0.179666 | 8469.67ms | 2251027 | 80 | 1.8694e+09 | 2.69054e+06 | 0.0817702 | 3.10284 | 1(Win) | true |
| Glaze | 722.817 | 0.469502 | 9340.86ms | 2251027 | 160 | 3.111e+10 | 2.96997e+06 | 0.139849 | 3.42516 | 2(Loss) | true |
| Jsonifier (two-stage) | 709.996 | 0.520622 | 9288.14ms | 2251027 | 40 | 9.91185e+09 | 3.0236e+06 | 0.120489 | 3.48664 | 3(Loss) | true |
| simdjson (ondemand) | 648.167 | 0.430954 | 5085.19ms | 2251027 | 30 | 6.11184e+09 | 3.31203e+06 | 0.877496 | 3.81955 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 950.051 | 0.541923 | 8457.84ms | 2251027 | 160 | 2.39918e+10 | 2.25961e+06 | 0.187922 | 2.60596 | 1(Win) | true |
| Glaze | 889.489 | 0.102001 | 9423.62ms | 2251027 | 80 | 4.84822e+08 | 2.41346e+06 | 0.0470651 | 2.78344 | 2(Loss) | true |
| Jsonifier (two-stage) | 873.471 | 0.202071 | 9344.16ms | 2251027 | 30 | 7.39937e+08 | 2.45772e+06 | 0.351366 | 2.83429 | 3(Loss) | true |
| simdjson (ondemand) | 815.124 | 0.132145 | 9986.42ms | 2251027 | 160 | 1.93792e+09 | 2.63364e+06 | 0.19496 | 3.03724 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1434.69 | 0.0750181 | 8758.5ms | 2090326 | 320 | 3.4769e+08 | 1.38949e+06 | 0.572658 | 1.7255 | 1(Win) | true |
| Glaze | 906.339 | 0.100526 | 6902.8ms | 2090234 | 160 | 7.82146e+08 | 2.1994e+06 | 0.0135734 | 2.73141 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1480.35 | 0.0932299 | 8741.94ms | 2090326 | 80 | 1.26095e+08 | 1.34663e+06 | 1.41368 | 1.67243 | 1(Win) | true |
| Glaze | 962.085 | 0.107085 | 6525.56ms | 2090234 | 80 | 3.93828e+08 | 2.07196e+06 | 0.260563 | 2.57329 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1680.25 | 0.151118 | 9524.23ms | 5373214 | 30 | 6.37203e+08 | 3.04973e+06 | 0.0916024 | 1.4735 | 1(Win) | true |
| Jsonifier | 1653.09 | 0.0967741 | 9828.98ms | 5373214 | 40 | 3.59959e+08 | 3.09983e+06 | 0.265185 | 1.49771 | 2(Loss) | true |
| simdjson (ondemand) | 1611.89 | 0.0788117 | 9949.66ms | 5373214 | 30 | 1.88321e+08 | 3.17906e+06 | 0.130698 | 1.53598 | 3(Loss) | true |
| Glaze | 1433.29 | 0.538759 | 5413.68ms | 5373214 | 30 | 1.11304e+10 | 3.57519e+06 | 0.250181 | 1.72727 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1974.55 | 0.0986528 | 9496.79ms | 5373214 | 80 | 5.24375e+08 | 2.59518e+06 | 0.00809596 | 1.25388 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1918.71 | 0.07726 | 9890.15ms | 5373214 | 40 | 1.70302e+08 | 2.6707e+06 | 0.178658 | 1.29037 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1912.01 | 0.253564 | 9626.1ms | 5373214 | 40 | 1.84723e+09 | 2.68005e+06 | 0.868286 | 1.29489 | 2(Tie) | true |
| Glaze | 1741.07 | 0.0725266 | 5221.3ms | 5373214 | 40 | 1.8226e+08 | 2.94319e+06 | 0.184897 | 1.42202 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4403.62 | 0.13805 | 9240.15ms | 6661989 | 320 | 1.26943e+09 | 1.44276e+06 | 0.0559769 | 0.56222 | 1(Win) | true |
| Glaze | 3148.67 | 0.036624 | 6313.7ms | 6661897 | 160 | 8.73758e+07 | 2.01776e+06 | 0.213372 | 0.786298 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4430.89 | 0.0855603 | 9192.97ms | 6661989 | 160 | 2.40818e+08 | 1.43388e+06 | 0.378035 | 0.558756 | 1(Win) | true |
| Glaze | 3366.99 | 0.0544843 | 5904.61ms | 6661897 | 160 | 1.69113e+08 | 1.88693e+06 | 0.521208 | 0.735319 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2088.85 | 0.100437 | 5829.15ms | 500299 | 1280 | 6.73666e+07 | 228414 | 0.760987 | 1.18503 | 1(Win) | true |
| Jsonifier (two-stage) | 1797.45 | 0.121249 | 6802.92ms | 500299 | 1280 | 1.32589e+08 | 265443 | 0.0417404 | 1.37718 | 2(Loss) | true |
| Glaze | 1422.2 | 0.0958112 | 8562.78ms | 500299 | 640 | 6.61229e+07 | 335483 | 0.197542 | 1.74062 | 3(Loss) | true |
| simdjson (ondemand) | 1044.1 | 0.131619 | 5842.98ms | 500299 | 320 | 1.15761e+08 | 456969 | 0.280091 | 2.37105 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2607.55 | 0.297503 | 5591.57ms | 500299 | 160 | 4.74131e+07 | 182977 | 0.32832 | 0.949339 | 1(Win) | true |
| Jsonifier (two-stage) | 2163.36 | 0.316631 | 6552.01ms | 500299 | 160 | 7.80241e+07 | 220547 | 0.331028 | 1.1443 | 2(Loss) | true |
| Glaze | 1655.78 | 0.127578 | 8391.32ms | 500299 | 320 | 4.32474e+07 | 288156 | 0.224924 | 1.49511 | 3(Loss) | true |
| simdjson (ondemand) | 1188.78 | 0.127982 | 5572.2ms | 500299 | 320 | 8.44311e+07 | 401354 | 0.326264 | 2.08251 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10086.7 | 0.167173 | 4856.9ms | 500299 | 2560 | 1.60079e+07 | 47302.2 | 0.315748 | 0.245303 | 1(Win) | true |
| Glaze | 3666.76 | 0.116566 | 6705.58ms | 500299 | 1280 | 2.94473e+07 | 130121 | 0.0619251 | 0.675002 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10150 | 0.221105 | 4812.1ms | 500299 | 320 | 3.45679e+06 | 47007.1 | 0.445908 | 0.243757 | 1(Win) | true |
| Glaze | 4024.81 | 0.289494 | 6085.79ms | 500299 | 80 | 9.42187e+06 | 118545 | 0.0258168 | 0.614988 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3946.35 | 0.115081 | 7357.01ms | 1151920 | 320 | 3.28407e+07 | 278373 | 0.0817456 | 0.627287 | 1(Win) | true |
| Jsonifier | 3491.84 | 0.101347 | 8045.93ms | 1151920 | 1280 | 1.30127e+08 | 314607 | 0.489387 | 0.708934 | 2(Loss) | true |
| simdjson (ondemand) | 2393.56 | 0.103701 | 5892.33ms | 1151920 | 80 | 1.81223e+07 | 458963 | 0.0199622 | 1.03429 | 3(Loss) | true |
| Glaze | 2289.17 | 0.182964 | 6112.14ms | 1151920 | 160 | 1.2335e+08 | 479892 | 0.201917 | 1.08146 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4620.52 | 0.0539886 | 6999.95ms | 1151920 | 1280 | 2.109e+07 | 237756 | 0.163787 | 0.535777 | 1(Win) | true |
| Jsonifier | 4115.16 | 0.226286 | 7631.85ms | 1151920 | 80 | 2.91929e+07 | 266954 | 0.191921 | 0.601571 | 2(Loss) | true |
| simdjson (ondemand) | 2695.11 | 0.170365 | 5880.97ms | 1151920 | 30 | 1.44669e+07 | 407610 | 0.293388 | 0.918569 | 3(Loss) | true |
| Glaze | 2484.31 | 0.152153 | 6064.66ms | 1151920 | 320 | 1.44859e+08 | 442198 | 0.524321 | 0.996517 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17373.2 | 0.136807 | 8094.89ms | 1439562 | 320 | 3.73994e+06 | 79022.3 | 0.179425 | 0.142449 | 1(Win) | true |
| Glaze | 4833.58 | 0.209675 | 7133.23ms | 1439584 | 40 | 1.4187e+07 | 284032 | 0.676714 | 0.512152 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17100.6 | 0.13215 | 8138.34ms | 1439562 | 320 | 3.60182e+06 | 80282.1 | 0.0451659 | 0.144718 | 1(Win) | true |
| Glaze | 6163.09 | 0.167663 | 5692.81ms | 1439584 | 320 | 4.46377e+07 | 222761 | 0.982626 | 0.401667 | 2(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2345.57 | 0.216281 | 2306.51ms | 56369 | 640 | 1.57254e+06 | 22918.8 | 0.958914 | 1.05431 | 1(Win) | true |
| Jsonifier (two-stage) | 2046.91 | 0.198646 | 2666.1ms | 56369 | 320 | 870949 | 26262.8 | 0.0579577 | 1.20835 | 2(Loss) | true |
| Glaze | 1637.04 | 0.502583 | 3394.62ms | 56369 | 40 | 1.08953e+06 | 32838.4 | 0.086916 | 1.51119 | 3(Loss) | true |
| simdjson (ondemand) | 813.513 | 0.131696 | 6522.05ms | 56369 | 320 | 2.42352e+06 | 66080.9 | 0.0082326 | 3.04215 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3037.4 | 0.429002 | 2111.97ms | 56369 | 2560 | 1.47583e+07 | 17698.6 | 0.203121 | 0.81379 | 1(Win) | true |
| Jsonifier (two-stage) | 2685.14 | 0.104713 | 2388.31ms | 56369 | 1280 | 562552 | 20020.5 | 0.0946182 | 0.920843 | 2(Loss) | true |
| Glaze | 2070.09 | 0.209616 | 3007.49ms | 56369 | 160 | 474100 | 25968.8 | 0.0354879 | 1.19485 | 3(Loss) | true |
| simdjson (ondemand) | 962.494 | 0.0511566 | 6166.31ms | 56369 | 2560 | 2.08991e+06 | 55852.5 | 0.196818 | 2.57105 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15700.9 | 0.207174 | 346.937ms | 56369 | 2560 | 128808 | 3423.86 | 0.0758125 | 0.156477 | 1(Win) | true |
| Glaze | 3817.59 | 0.0822906 | 1450.94ms | 56369 | 4890 | 656616 | 14081.6 | 0.282653 | 0.647312 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16648.1 | 0.0576817 | 332.322ms | 56369 | 40 | 138.767 | 3229.05 | 0.0397592 | 0.147561 | 1(Win) | true |
| Glaze | 4106.05 | 0.18953 | 1359.34ms | 56369 | 640 | 394064 | 13092.3 | 0.5369 | 0.601773 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2863.48 | 0.0628614 | 2848.89ms | 83958 | 4890 | 1.51081e+06 | 27961.9 | 0.0869795 | 0.863811 | 1(Win) | true |
| Jsonifier (two-stage) | 2714.85 | 0.0605707 | 2985.99ms | 83958 | 4890 | 1.56051e+06 | 29492.8 | 0.159722 | 0.911141 | 2(Loss) | true |
| Glaze | 1897.93 | 0.268008 | 4176.19ms | 83958 | 80 | 1.0227e+06 | 42187.3 | 0.143376 | 1.30363 | 3(Loss) | true |
| simdjson (ondemand) | 1186.15 | 0.174516 | 6670.49ms | 83958 | 160 | 2.22042e+06 | 67502.9 | 0.175912 | 2.08647 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3663.07 | 0.0361424 | 2652.09ms | 83958 | 30 | 1872.36 | 21858.3 | 0.231109 | 0.675128 | 1(Win) | true |
| Jsonifier (two-stage) | 3459.89 | 0.135815 | 2776.74ms | 83958 | 640 | 632229 | 23141.9 | 0.227584 | 0.714775 | 2(Loss) | true |
| Glaze | 2315.46 | 0.163648 | 3819.28ms | 83958 | 320 | 1.02475e+06 | 34580 | 0.167374 | 1.06844 | 3(Loss) | true |
| simdjson (ondemand) | 1341.35 | 0.373726 | 6428.49ms | 83958 | 40 | 1.99071e+06 | 59692.7 | 0.453905 | 1.84494 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18895.2 | 0.0530228 | 482.216ms | 94370 | 30 | 191.344 | 4763.03 | 0.0636444 | 0.130306 | 1(Win) | true |
| Glaze | 3306.2 | 0.143853 | 2721.05ms | 94370 | 640 | 981363 | 27221.1 | 0.354951 | 0.748129 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19481 | 0.0572736 | 471.129ms | 94370 | 30 | 210.028 | 4619.8 | 0.0937113 | 0.126376 | 1(Win) | true |
| Glaze | 3559.63 | 0.0383611 | 2537.56ms | 94370 | 30 | 2822.03 | 25283 | 0.459856 | 0.694829 | 2(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1988.07 | 0.278124 | 2527.46ms | 53331 | 320 | 1.62003e+06 | 25582.8 | 0.0932892 | 1.24403 | 1(Win) | true |
| Jsonifier (two-stage) | 1607.83 | 0.0723151 | 3248.01ms | 53331 | 4890 | 2.55885e+06 | 31632.9 | 0.401144 | 1.53794 | 2(Loss) | true |
| Glaze | 1421.1 | 0.0984973 | 3585.02ms | 53331 | 2560 | 3.18126e+06 | 35789.5 | 0.269166 | 1.7409 | 3(Loss) | true |
| simdjson (ondemand) | 962.905 | 0.0965226 | 5159.11ms | 53331 | 1280 | 3.32706e+06 | 52819.8 | 0.138002 | 2.56977 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2983.97 | 0.0847318 | 2191.68ms | 53331 | 30 | 6257.29 | 17044.6 | 0.191483 | 0.828426 | 1(Win) | true |
| Jsonifier (two-stage) | 2067.75 | 0.0686498 | 2937.66ms | 53331 | 4890 | 1.39428e+06 | 24597 | 0.0718495 | 1.19601 | 2(Loss) | true |
| Glaze | 1853.39 | 0.121406 | 3407.02ms | 53331 | 1280 | 1.42075e+06 | 27441.9 | 0.086989 | 1.33459 | 3(Loss) | true |
| simdjson (ondemand) | 1082.65 | 0.0590912 | 5305.99ms | 53331 | 2560 | 1.97275e+06 | 46977.8 | 0.0837641 | 2.28545 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17220.1 | 0.0957966 | 337.248ms | 58581 | 40 | 386.369 | 3244.3 | 0.0462136 | 0.142601 | 1(Win) | true |
| Glaze | 5700.64 | 0.0911849 | 986.987ms | 58581 | 4890 | 390500 | 9800.16 | 0.0035152 | 0.433106 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17394.5 | 0.103175 | 327.969ms | 58581 | 30 | 329.426 | 3211.77 | 0.0197153 | 0.141121 | 1(Win) | true |
| Glaze | 6376.89 | 0.0925534 | 880.402ms | 58581 | 4890 | 321506 | 8760.88 | 0.0255867 | 0.38705 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2107.07 | 0.158162 | 2932.96ms | 65103 | 1280 | 2.7801e+06 | 29466 | 0.163126 | 1.17369 | 1(Win) | true |
| Jsonifier (two-stage) | 1743.19 | 0.329251 | 3548.3ms | 65103 | 160 | 2.20032e+06 | 35616.9 | 0.236453 | 1.41888 | 2(Loss) | true |
| Glaze | 1505.87 | 0.11171 | 4129.85ms | 65103 | 1280 | 2.71532e+06 | 41230 | 0.119574 | 1.64302 | 3(Loss) | true |
| simdjson (ondemand) | 1189.72 | 0.203113 | 5061.7ms | 65103 | 320 | 3.59533e+06 | 52186.3 | 0.0615144 | 2.07985 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2875.34 | 0.0746008 | 2677.39ms | 65103 | 4890 | 1.26888e+06 | 21592.9 | 0.286832 | 0.859984 | 1(Win) | true |
| Jsonifier (two-stage) | 2224.99 | 0.064345 | 3318.3ms | 65103 | 4890 | 1.57647e+06 | 27904.4 | 0.163347 | 1.11163 | 2(Loss) | true |
| Glaze | 1852.41 | 0.311532 | 3916.15ms | 65103 | 160 | 1.74443e+06 | 33517 | 0.031858 | 1.33548 | 3(Loss) | true |
| simdjson (ondemand) | 1323.9 | 0.156793 | 5079.94ms | 65103 | 320 | 1.7302e+06 | 46897.1 | 0.019188 | 1.86901 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16921.6 | 0.130669 | 452.338ms | 78778 | 4890 | 164581 | 4439.8 | 0.0673878 | 0.14546 | 1(Win) | true |
| Glaze | 5113.65 | 0.0405417 | 1518.21ms | 78778 | 30 | 1064.32 | 14691.8 | 0.124942 | 0.483288 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17119.4 | 0.0890525 | 460.147ms | 78778 | 30 | 458.19 | 4388.5 | 0.212368 | 0.143753 | 1(Win) | true |
| Glaze | 5782.26 | 0.115564 | 1373.98ms | 78778 | 2560 | 577165 | 12992.9 | 0.401792 | 0.42733 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2058.63 | 0.594158 | 568.782ms | 11812 | 160 | 169128 | 5471.99 | 0.411616 | 1.19707 | 1(Win) | true |
| Jsonifier (two-stage) | 1834.43 | 0.142642 | 627.423ms | 11812 | 30 | 2301.77 | 6140.77 | 0.561364 | 1.34372 | 2(Loss) | true |
| Glaze | 1682.56 | 0.16965 | 679.704ms | 11812 | 2560 | 330259 | 6695.04 | 0.129683 | 1.46583 | 3(Loss) | true |
| simdjson (ondemand) | 1003.71 | 0.112692 | 1175.1ms | 11812 | 40 | 6398.49 | 11223.1 | 0.754157 | 2.46077 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2207.08 | 0.0495254 | 571.61ms | 11812 | 80 | 511.162 | 5103.95 | 0.34997 | 1.11584 | 1(Win) | true |
| Jsonifier (two-stage) | 1919.84 | 0.049781 | 624.131ms | 11812 | 80 | 682.551 | 5867.57 | 0.0536561 | 1.28335 | 2(Loss) | true |
| Glaze | 1751.26 | 0.0969736 | 679.46ms | 11812 | 4890 | 190266 | 6432.4 | 0.150527 | 1.40784 | 3(Loss) | true |
| simdjson (ondemand) | 989.421 | 0.415846 | 1237.5ms | 11812 | 160 | 358649 | 11385.2 | 0.288041 | 2.4958 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13530.2 | 0.138295 | 86.4629ms | 11812 | 30 | 39.7713 | 832.567 | 0.119966 | 0.17726 | 1(Win) | true |
| Glaze | 3067.03 | 0.0998071 | 367.514ms | 11812 | 160 | 2150.08 | 3672.87 | 0.446725 | 0.801349 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13887.2 | 0.0880853 | 84.6806ms | 11812 | 30 | 15.3161 | 811.167 | 0.045182 | 0.17263 | 1(Win) | true |
| Glaze | 3280.5 | 0.19337 | 350.363ms | 11812 | 2560 | 112871 | 3433.86 | 0.391106 | 0.74891 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3433.47 | 0.0616461 | 716.071ms | 25388 | 40 | 755.897 | 7051.73 | 0.038658 | 0.718305 | 1(Win) | true |
| Jsonifier | 3299.1 | 0.105545 | 746.509ms | 25388 | 4890 | 293394 | 7338.93 | 0.0234061 | 0.747828 | 2(Loss) | true |
| Glaze | 2483.54 | 0.0637721 | 1034.37ms | 25388 | 40 | 1546.1 | 9748.95 | 0.0703134 | 0.99445 | 3(Loss) | true |
| simdjson (ondemand) | 1968.9 | 0.0753173 | 1234.56ms | 25388 | 4890 | 419476 | 12297.1 | 0.449997 | 1.25475 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3676.12 | 0.398343 | 748.638ms | 25388 | 320 | 220263 | 6586.26 | 0.9834 | 0.670719 | 1(Win) | true |
| Jsonifier | 3499.4 | 0.0309045 | 745.656ms | 25388 | 80 | 365.766 | 6918.86 | 0.125358 | 0.7049 | 2(Loss) | true |
| Glaze | 2543.66 | 0.0405513 | 1021.85ms | 25388 | 40 | 595.948 | 9518.52 | 0.173133 | 0.970568 | 3(Loss) | true |
| simdjson (ondemand) | 2126 | 0.195635 | 1226.56ms | 25388 | 640 | 317688 | 11388.5 | 0.0432643 | 1.16165 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19672.4 | 0.0736088 | 158.888ms | 31235 | 30 | 37.269 | 1514.2 | 0.311622 | 0.123746 | 1(Win) | true |
| Glaze | 5341.3 | 0.0617665 | 563.264ms | 31235 | 80 | 949.26 | 5576.93 | 0.00179307 | 0.461394 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19411.4 | 0.0316454 | 179.73ms | 31235 | 320 | 75.4635 | 1534.56 | 0.778839 | 0.125303 | 1(Win) | true |
| Glaze | 5839.3 | 0.0621928 | 532.471ms | 31235 | 40 | 402.626 | 5101.3 | 0.0732376 | 0.421814 | 2(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2792.01 | 0.177085 | 3676.32ms | 108313 | 2560 | 1.09883e+07 | 36996.7 | 0.15513 | 0.886082 | 1(Win) | true |
| Jsonifier (two-stage) | 2477.52 | 0.177633 | 4162.4ms | 108313 | 320 | 1.7552e+06 | 41693 | 0.196115 | 0.998671 | 2(Loss) | true |
| Glaze | 1640.7 | 0.797948 | 6227.59ms | 108313 | 40 | 1.00951e+07 | 62958 | 0.124755 | 1.50839 | 3(Loss) | true |
| simdjson (ondemand) | 657.863 | 0.0398554 | 8275.36ms | 108313 | 1280 | 5.01273e+06 | 157016 | 0.0447981 | 3.7629 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3282.66 | 0.613891 | 3322.01ms | 108313 | 40 | 1.49264e+06 | 31467 | 0.00805011 | 0.753591 | 1(Win) | true |
| Jsonifier (two-stage) | 2795.97 | 0.692166 | 3812.57ms | 108313 | 160 | 1.04625e+07 | 36944.3 | 0.0479377 | 0.884852 | 2(Loss) | true |
| Glaze | 1861.01 | 0.2212 | 5990.18ms | 108313 | 40 | 602964 | 55504.9 | 0.0360458 | 1.32977 | 3(Loss) | true |
| simdjson (ondemand) | 658.744 | 0.159588 | 8233.71ms | 108313 | 640 | 4.00781e+07 | 156807 | 1.10171 | 3.75786 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19868.2 | 0.0355799 | 526.173ms | 108313 | 30 | 102.654 | 5199.03 | 0.0954394 | 0.123943 | 1(Win) | true |
| Glaze | 3743.11 | 0.0672913 | 2752.83ms | 108313 | 2560 | 882784 | 27596.1 | 0.333757 | 0.660814 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20026.2 | 0.0253543 | 520.985ms | 108313 | 80 | 136.823 | 5158.01 | 0.138186 | 0.122986 | 1(Win) | true |
| Glaze | 3919.08 | 0.103211 | 2675.19ms | 108313 | 1280 | 947240 | 26357.1 | 0.112656 | 0.631104 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3761.25 | 0.0764095 | 4692.3ms | 183677 | 4890 | 6.19227e+06 | 46571.8 | 0.0513078 | 0.657872 | 1(Win) | true |
| Jsonifier | 3697.9 | 0.249406 | 4718.36ms | 183677 | 640 | 8.93293e+06 | 47369.6 | 0.336898 | 0.669153 | 2(Loss) | true |
| Glaze | 2175.23 | 0.0406763 | 8034.61ms | 183677 | 4890 | 5.24675e+06 | 80528.5 | 0.18787 | 1.13784 | 3(Loss) | true |
| simdjson (ondemand) | 1086.54 | 0.0824736 | 8327.31ms | 183677 | 640 | 1.13143e+07 | 161217 | 0.097025 | 2.27832 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4282.19 | 0.275535 | 4461.42ms | 183677 | 320 | 4.0652e+06 | 40906.2 | 0.165882 | 0.577816 | 1(Win) | true |
| Jsonifier (two-stage) | 4111.66 | 0.548316 | 4371.94ms | 183677 | 30 | 1.63704e+06 | 42602.8 | 0.283412 | 0.601765 | 2(Loss) | true |
| Glaze | 2250.27 | 0.072843 | 7992.97ms | 183677 | 1280 | 4.11554e+06 | 77843.2 | 0.0446341 | 1.09987 | 3(Loss) | true |
| simdjson (ondemand) | 1118.31 | 0.148671 | 8369.46ms | 183677 | 80 | 4.33835e+06 | 156636 | 0.120384 | 2.21357 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23549.4 | 0.0378725 | 846.984ms | 213963 | 30 | 323.062 | 8664.8 | 0.0958817 | 0.104807 | 1(Win) | true |
| Glaze | 3990.95 | 0.245702 | 5130.77ms | 213963 | 1280 | 2.02001e+07 | 51128.4 | 0.161871 | 0.620047 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 24351.4 | 0.0382456 | 840.882ms | 213963 | 30 | 308.116 | 8379.43 | 0.139036 | 0.101344 | 1(Win) | true |
| Glaze | 4492.64 | 0.159303 | 4628.89ms | 213963 | 320 | 1.67522e+06 | 45419 | 0.0582282 | 0.550782 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 793.408 | 0.30449 | 6864.74ms | 1834197 | 30 | 1.35197e+09 | 2.2047e+06 | 0.621437 | 3.12053 | 1(Win) | true |
| Jsonifier (two-stage) | 751.074 | 0.143028 | 7366.78ms | 1834197 | 160 | 1.77538e+09 | 2.32897e+06 | 0.349552 | 3.2964 | 2(Loss) | true |
| Glaze | 685.419 | 0.137124 | 8281.7ms | 1834197 | 30 | 3.67389e+08 | 2.55206e+06 | 0.321834 | 3.61215 | 3(Loss) | true |
| simdjson (ondemand) | 602.899 | 0.140247 | 9133.77ms | 1834197 | 40 | 6.62297e+08 | 2.90136e+06 | 0.922859 | 4.10657 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 920.266 | 0.254549 | 6806.96ms | 1834197 | 30 | 7.02311e+08 | 1.90078e+06 | 0.284157 | 2.69034 | 1(Win) | true |
| Jsonifier (two-stage) | 834.387 | 0.097018 | 7391.46ms | 1834197 | 40 | 1.65471e+08 | 2.09642e+06 | 0.0998269 | 2.96725 | 2(Loss) | true |
| Glaze | 749.128 | 0.138775 | 8204.19ms | 1834197 | 160 | 1.68004e+09 | 2.33502e+06 | 0.363839 | 3.30503 | 3(Loss) | true |
| simdjson (ondemand) | 669.99 | 0.155078 | 8939.66ms | 1834197 | 160 | 2.62288e+09 | 2.61083e+06 | 0.290618 | 3.69536 | 4(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1657.51 | 0.0744443 | 7109.19ms | 1922245 | 40 | 2.7116e+07 | 1.10599e+06 | 0.507696 | 1.49367 | 1(Win) | true |
| Glaze | 657.256 | 0.143581 | 8133.47ms | 1833577 | 160 | 2.33477e+09 | 2.66051e+06 | 0.402047 | 3.76694 | 2(Loss) | true |

----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1650.94 | 0.0769112 | 7018.63ms | 1922245 | 40 | 2.91739e+07 | 1.1104e+06 | 0.346718 | 1.49963 | 1(Win) | true |
| Glaze | 653.298 | 0.0906278 | 8358.24ms | 1833577 | 40 | 2.35374e+08 | 2.67663e+06 | 0.578719 | 3.78974 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2531.38 | 0.106879 | 8683.64ms | 7351818 | 40 | 3.5053e+08 | 2.76973e+06 | 0.611122 | 0.978058 | 1(Win) | true |
| Jsonifier | 2478.31 | 0.0737845 | 8779.94ms | 7351818 | 30 | 1.30716e+08 | 2.82904e+06 | 0.111793 | 0.999004 | 2(Loss) | true |
| simdjson (ondemand) | 2138.36 | 0.336533 | 10200.9ms | 7351818 | 160 | 1.94807e+10 | 3.2788e+06 | 0.110825 | 1.15783 | 3(Loss) | true |
| Glaze | 2038.68 | 0.135946 | 5156.49ms | 7351818 | 80 | 1.7487e+09 | 3.43911e+06 | 0.292129 | 1.21444 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2740.81 | 0.145458 | 8697.74ms | 7351818 | 160 | 2.21528e+09 | 2.55809e+06 | 0.0226138 | 0.903326 | 1(Win) | true |
| Jsonifier | 2692.59 | 0.0807514 | 8885.24ms | 7351818 | 80 | 3.53703e+08 | 2.6039e+06 | 0.0673405 | 0.919505 | 2(Loss) | true |
| simdjson (ondemand) | 2379.8 | 0.0623324 | 10027.2ms | 7351818 | 40 | 1.34895e+08 | 2.94614e+06 | 0.260202 | 1.04036 | 3(Loss) | true |
| Glaze | 2219.82 | 0.0810771 | 5162.89ms | 7351818 | 30 | 1.96731e+08 | 3.15848e+06 | 0.0029412 | 1.11534 | 4(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6853.02 | 0.0420924 | 8765.52ms | 10018896 | 320 | 1.10213e+08 | 1.39424e+06 | 0.123981 | 0.36127 | 1(Win) | true |
| Glaze | 3629.21 | 0.273481 | 8192.21ms | 9930228 | 80 | 4.07416e+09 | 2.60944e+06 | 0.68446 | 0.682194 | 2(Loss) | true |

----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 6842.38 | 0.0576262 | 8985ms | 10018896 | 80 | 5.18031e+07 | 1.39641e+06 | 0.281989 | 0.361833 | 1(Win) | true |
| Glaze | 3760.44 | 0.103996 | 7809.05ms | 9930228 | 30 | 2.05775e+08 | 2.51838e+06 | 0.925182 | 0.658391 | 2(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 813.904 | 0.178556 | 6701.96ms | 1834197 | 80 | 1.17811e+09 | 2.14918e+06 | 0.166116 | 3.04191 | 1(Win) | true |
| Jsonifier (two-stage) | 737.842 | 0.0716026 | 7361.03ms | 1834197 | 80 | 2.30522e+08 | 2.37073e+06 | 0.380131 | 3.3555 | 2(Loss) | true |
| Glaze | 666.129 | 0.129744 | 8228.71ms | 1834197 | 30 | 3.48237e+08 | 2.62596e+06 | 0.114499 | 3.71676 | 3(Loss) | true |
| simdjson (ondemand) | 618.259 | 0.101811 | 9040.01ms | 1834197 | 30 | 2.48922e+08 | 2.82928e+06 | 0.0947606 | 4.00454 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 918.05 | 0.28558 | 6776.93ms | 1834197 | 40 | 1.18433e+09 | 1.90537e+06 | 0.237532 | 2.69682 | 1(Win) | true |
| Jsonifier (two-stage) | 815.143 | 0.066376 | 7344.32ms | 1834197 | 80 | 1.62307e+08 | 2.14591e+06 | 0.754427 | 3.0373 | 2(Loss) | true |
| Glaze | 715.892 | 0.200846 | 8439ms | 1834197 | 30 | 7.22508e+08 | 2.44342e+06 | 0.221677 | 3.45839 | 3(Loss) | true |
| simdjson (ondemand) | 655.003 | 0.0596359 | 9095.91ms | 1834197 | 160 | 4.05828e+08 | 2.67056e+06 | 0.0309352 | 3.77988 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1615.9 | 0.068694 | 7191.17ms | 1922245 | 30 | 1.82199e+07 | 1.13447e+06 | 0.267554 | 1.53215 | 1(Win) | true |
| Glaze | 642.056 | 0.109936 | 8529.22ms | 1833577 | 30 | 2.68937e+08 | 2.72349e+06 | 0.396208 | 3.85611 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1659.72 | 0.0539482 | 7177.44ms | 1922245 | 40 | 1.42023e+07 | 1.10452e+06 | 1.46189 | 1.49169 | 1(Win) | true |
| Glaze | 650.55 | 0.0334745 | 8319.19ms | 1833577 | 80 | 6.47673e+07 | 2.68794e+06 | 0.489645 | 3.80577 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2583.61 | 0.18044 | 8282.04ms | 7351818 | 80 | 1.91819e+09 | 2.71374e+06 | 1.28718 | 0.958284 | 1(Win) | true |
| Jsonifier | 2569.87 | 0.0734256 | 8560.53ms | 7351818 | 80 | 3.21036e+08 | 2.72825e+06 | 0.265925 | 0.963412 | 2(Loss) | true |
| simdjson (ondemand) | 2101.39 | 0.182283 | 10043.3ms | 7351818 | 30 | 1.10967e+09 | 3.33648e+06 | 0.756561 | 1.1782 | 3(Loss) | true |
| Glaze | 2054.71 | 0.177296 | 5187.51ms | 7351818 | 40 | 1.46402e+09 | 3.41228e+06 | 0.261543 | 1.20496 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2930.07 | 0.68139 | 8149.07ms | 7351818 | 80 | 2.12674e+10 | 2.39286e+06 | 0.850629 | 0.844976 | 1(Win) | true |
| Jsonifier | 2851.87 | 0.0948832 | 8477.04ms | 7351818 | 160 | 8.7062e+08 | 2.45847e+06 | 0.715415 | 0.868143 | 2(Loss) | true |
| simdjson (ondemand) | 2465.26 | 0.11349 | 9709.22ms | 7351818 | 160 | 1.66686e+09 | 2.84402e+06 | 0.101269 | 1.0043 | 3(Loss) | true |
| Glaze | 2176.58 | 0.0684064 | 5219.07ms | 7351818 | 40 | 1.9422e+08 | 3.22122e+06 | 1.45761 | 1.13749 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7078.51 | 0.482678 | 8576.48ms | 10018896 | 160 | 6.7919e+09 | 1.34983e+06 | 0.149792 | 0.349762 | 1(Win) | true |
| Glaze | 3204.26 | 0.082245 | 9115.75ms | 9930228 | 160 | 9.45368e+08 | 2.9555e+06 | 0.354115 | 0.772615 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7147.23 | 0.145874 | 8555.78ms | 10018896 | 80 | 3.04234e+08 | 1.33685e+06 | 0.184653 | 0.346397 | 1(Win) | true |
| Glaze | 3902.97 | 0.162774 | 7682.85ms | 9930228 | 40 | 6.2396e+08 | 2.42641e+06 | 0.0205457 | 0.634343 | 2(Loss) | true |

----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1384.43 | 0.119739 | 8221.78ms | 461466 | 160 | 2.31811e+07 | 317885 | 0.357925 | 1.78815 | 1(Win) | true |
| Jsonifier (two-stage) | 1322.19 | 0.0979022 | 8553.82ms | 461466 | 1280 | 1.35922e+08 | 332848 | 0.907143 | 1.87232 | 2(Loss) | true |
| Glaze | 1086.54 | 0.0645148 | 5182.52ms | 461466 | 640 | 4.37003e+07 | 405035 | 0.0134411 | 2.27844 | 3(Loss) | true |
| simdjson (ondemand) | 769.278 | 0.15898 | 7237.99ms | 461466 | 30 | 2.48154e+07 | 572079 | 0.0244548 | 3.2182 | 4(Loss) | true |

----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1951.83 | 0.137441 | 7724.31ms | 461466 | 320 | 3.07313e+07 | 225475 | 0.254073 | 1.26834 | 1(Win) | true |
| Jsonifier (two-stage) | 1893.57 | 0.196986 | 7811.02ms | 461466 | 40 | 8.38389e+06 | 232412 | 0.151326 | 1.30733 | 2(Loss) | true |
| Glaze | 1324.1 | 0.189373 | 5138.11ms | 461466 | 30 | 1.18849e+07 | 332368 | 0.134769 | 1.86969 | 3(Loss) | true |
| simdjson (ondemand) | 976.559 | 0.118813 | 6705.45ms | 461466 | 80 | 2.29351e+07 | 450652 | 0.739137 | 2.53509 | 4(Loss) | true |

----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13854.2 | 0.228854 | 3129.51ms | 461466 | 320 | 1.69117e+06 | 31765.8 | 0.333324 | 0.178531 | 1(Win) | true |
| Glaze | 3013.47 | 0.260287 | 7484.49ms | 461466 | 40 | 5.77978e+06 | 146040 | 0.078013 | 0.82138 | 2(Loss) | true |

----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13682.9 | 0.0801929 | 3243.22ms | 461466 | 2560 | 1.70308e+06 | 32163.4 | 0.10386 | 0.180737 | 1(Win) | true |
| Glaze | 3122.61 | 0.0818583 | 7183.52ms | 461466 | 640 | 8.51822e+06 | 140936 | 0.288631 | 0.792718 | 2(Loss) | true |

----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1850.28 | 0.0931727 | 9594.6ms | 728486 | 160 | 1.95824e+07 | 375477 | 0.0266665 | 1.33796 | 1(Win) | true |
| Jsonifier (two-stage) | 1840.23 | 0.0869669 | 9612.8ms | 728486 | 160 | 1.72475e+07 | 377528 | 0.014899 | 1.34527 | 2(Loss) | true |
| Glaze | 1376.64 | 0.186034 | 6374.87ms | 728486 | 40 | 3.52574e+07 | 504664 | 0.217992 | 1.79836 | 3(Loss) | true |
| simdjson (ondemand) | 1188.73 | 0.0683402 | 7454.7ms | 728486 | 80 | 1.2762e+07 | 584437 | 0.309305 | 2.08263 | 4(Loss) | true |

----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2548.13 | 0.0436647 | 8874.52ms | 728486 | 1280 | 1.81414e+07 | 272646 | 0.0455769 | 0.971533 | 1(Win) | true |
| Jsonifier | 2535.89 | 0.227238 | 8930.68ms | 728486 | 30 | 1.16269e+07 | 273962 | 0.407403 | 0.976223 | 2(Loss) | true |
| Glaze | 1664.29 | 0.040524 | 6173.64ms | 728486 | 640 | 1.83141e+07 | 417437 | 0.193975 | 1.48753 | 3(Loss) | true |
| simdjson (ondemand) | 1529.16 | 0.0919221 | 6754.69ms | 728486 | 160 | 2.79058e+07 | 454325 | 0.0800711 | 1.61897 | 4(Loss) | true |

----
### Random Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17229.5 | 0.0986481 | 4652.36ms | 837491 | 4890 | 1.02259e+07 | 46356.2 | 0.108593 | 0.143592 | 1(Win) | true |
| Glaze | 3720.9 | 0.0480989 | 5553.06ms | 837491 | 1280 | 1.3644e+07 | 214650 | 0.0329606 | 0.66528 | 2(Loss) | true |

----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17447.4 | 0.0525954 | 4578.05ms | 837491 | 4890 | 2.83466e+06 | 45777.1 | 0.726663 | 0.1418 | 1(Win) | true |
| Glaze | 4117.51 | 0.0974091 | 5078.73ms | 837491 | 320 | 1.14246e+07 | 193975 | 0.184372 | 0.601215 | 2(Loss) | true |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9629.62 | 0.0673263 | 4645.44ms | 466906 | 2560 | 2.48113e+06 | 46240.3 | 0.163565 | 0.256888 | 1(Win) | true |
| Jsonifier | 9399.08 | 0.415514 | 4638.75ms | 466906 | 30 | 1.16247e+06 | 47374.5 | 0.391081 | 0.263228 | 2(Loss) | true |
| simdjson (ondemand) | 7565.42 | 0.267453 | 5893.95ms | 466906 | 80 | 1.98235e+06 | 58856.8 | 0.142791 | 0.327056 | 3(Loss) | true |
| Glaze | 3339.94 | 0.105667 | 6686.82ms | 466906 | 320 | 6.35048e+06 | 133319 | 0.00452883 | 0.741135 | 4(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9761.53 | 0.227929 | 4696.02ms | 466906 | 320 | 3.45917e+06 | 45615.4 | 0.891371 | 0.253471 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9752.84 | 0.223902 | 4642.02ms | 466906 | 160 | 1.67199e+06 | 45656.1 | 0.0182375 | 0.253696 | 1(Tie) | true |
| simdjson (ondemand) | 7586.04 | 0.242072 | 5890ms | 466906 | 1280 | 2.58421e+07 | 58696.8 | 0.108207 | 0.326183 | 3(Loss) | true |
| Glaze | 3414.01 | 0.0804686 | 6729.14ms | 466906 | 640 | 7.04958e+06 | 130426 | 0.302735 | 0.725061 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11065.7 | 0.12215 | 5558.83ms | 631514 | 2560 | 1.13144e+07 | 54425.5 | 1.31992 | 0.223583 | 1(Win) | true |
| Jsonifier (two-stage) | 10894.9 | 0.270519 | 5583.08ms | 631514 | 160 | 3.57795e+06 | 55278.9 | 0.204212 | 0.227052 | 2(Loss) | true |
| simdjson (ondemand) | 8741.77 | 0.0854783 | 6991.8ms | 631514 | 1280 | 4.43904e+06 | 68894.4 | 0.0364822 | 0.283031 | 3(Loss) | true |
| Glaze | 4036.14 | 0.132582 | 7601.44ms | 631514 | 160 | 6.26214e+06 | 149217 | 0.671863 | 0.613304 | 4(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 11123.9 | 0.545763 | 5519.27ms | 631514 | 30 | 2.61927e+06 | 54140.8 | 0.0789923 | 0.222448 | 1(Win) | true |
| Jsonifier | 10957.4 | 0.172871 | 5572.11ms | 631514 | 320 | 2.88898e+06 | 54963.7 | 0.350987 | 0.225818 | 2(Loss) | true |
| simdjson (ondemand) | 8829.77 | 0.200802 | 6843.94ms | 631514 | 160 | 3.0014e+06 | 68207.8 | 0.0260716 | 0.280257 | 3(Loss) | true |
| Glaze | 4104.11 | 0.0838765 | 7726.94ms | 631514 | 640 | 9.69594e+06 | 146745 | 0.0238239 | 0.603149 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1989.54 | 0.164776 | 5744.08ms | 466906 | 160 | 2.17599e+07 | 223808 | 0.0828152 | 1.24419 | 1(Win) | true |
| Jsonifier (two-stage) | 1744.73 | 0.401382 | 6719.99ms | 466906 | 80 | 8.39479e+07 | 255212 | 0.553356 | 1.4188 | 2(Loss) | true |
| Glaze | 1660.73 | 0.308222 | 6690.29ms | 466906 | 40 | 2.73181e+07 | 268121 | 0.263909 | 1.4906 | 3(Loss) | true |
| simdjson (ondemand) | 881.022 | 0.0901817 | 6437.26ms | 466906 | 320 | 6.64772e+07 | 505409 | 0.115152 | 2.81 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2498.65 | 0.287618 | 5351.93ms | 466906 | 40 | 1.05085e+07 | 178207 | 0.598413 | 0.990687 | 1(Win) | true |
| Jsonifier (two-stage) | 2136.62 | 0.114911 | 6238.03ms | 466906 | 640 | 3.67037e+07 | 208402 | 0.719074 | 1.15864 | 2(Loss) | true |
| Glaze | 2009.12 | 0.244887 | 6364.96ms | 466906 | 30 | 8.83693e+06 | 221627 | 0.25177 | 1.23212 | 3(Loss) | true |
| simdjson (ondemand) | 967.7 | 0.156405 | 6127.08ms | 466906 | 40 | 2.07176e+07 | 460139 | 0.296545 | 2.55833 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17927.5 | 0.290813 | 2567.96ms | 475954 | 320 | 1.73487e+06 | 25318.9 | 0.169927 | 0.137941 | 1(Win) | true |
| Glaze | 5673.94 | 0.0431603 | 8050.61ms | 475954 | 4890 | 5.82958e+06 | 79998.2 | 0.123497 | 0.436143 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18167.4 | 0.262956 | 2530.37ms | 475954 | 320 | 1.38122e+06 | 24984.6 | 0.282424 | 0.136107 | 1(Win) | true |
| Glaze | 6318.49 | 0.532668 | 7276.42ms | 475954 | 40 | 5.85702e+06 | 71837.6 | 0.414653 | 0.391679 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2541.61 | 0.10899 | 6152ms | 631514 | 160 | 1.06719e+07 | 236959 | 0.0262951 | 0.973973 | 1(Win) | true |
| Jsonifier (two-stage) | 2150.56 | 0.0565261 | 7248.09ms | 631514 | 1280 | 3.20752e+07 | 280047 | 0.180711 | 1.15107 | 2(Loss) | true |
| Glaze | 1821.18 | 0.125594 | 8420.47ms | 631514 | 80 | 1.38003e+07 | 330696 | 0.050576 | 1.35929 | 3(Loss) | true |
| simdjson (ondemand) | 1161.36 | 0.157666 | 6578.3ms | 631514 | 80 | 5.34809e+07 | 518580 | 1.27047 | 2.13171 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3159.04 | 0.112392 | 5819.6ms | 631514 | 160 | 7.34599e+06 | 190646 | 0.278271 | 0.783616 | 1(Win) | true |
| Jsonifier (two-stage) | 2535.75 | 0.252883 | 6937.49ms | 631514 | 40 | 1.44296e+07 | 237508 | 0.265167 | 0.976279 | 2(Loss) | true |
| Glaze | 2125.71 | 0.0817531 | 7731.24ms | 631514 | 640 | 3.43359e+07 | 283322 | 1.00706 | 1.1646 | 3(Loss) | true |
| simdjson (ondemand) | 1301.34 | 0.417266 | 6254.66ms | 631514 | 80 | 2.98334e+08 | 462800 | 0.242617 | 1.90243 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16865.6 | 0.103863 | 4086.8ms | 716365 | 1280 | 2.26565e+06 | 40507.2 | 0.418882 | 0.146699 | 1(Win) | true |
| Glaze | 4561.08 | 0.110052 | 7624.32ms | 716365 | 640 | 1.73906e+07 | 149785 | 0.0987861 | 0.542696 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17407.3 | 0.220767 | 4089.35ms | 716365 | 320 | 2.40227e+06 | 39246.6 | 0.063198 | 0.142127 | 1(Win) | true |
| Glaze | 5305.41 | 0.0673085 | 6582.87ms | 716365 | 1280 | 9.61572e+06 | 128770 | 0.0811221 | 0.466567 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2760.44 | 0.132469 | 95.8414ms | 2632 | 30 | 43.5276 | 909.3 | 0.00366569 | 0.870289 | 1(Win) | true |
| Jsonifier (two-stage) | 2431.59 | 0.214886 | 112.75ms | 2632 | 40 | 196.82 | 1032.28 | 0.0718994 | 0.991033 | 2(Loss) | true |
| Glaze | 1963.68 | 0.0490556 | 129.733ms | 2632 | 80 | 31.4557 | 1278.25 | 0.0880885 | 1.23295 | 3(Loss) | true |
| simdjson (ondemand) | 1454.11 | 0.107795 | 174.654ms | 2632 | 80 | 276.99 | 1726.19 | 0.0964034 | 1.67647 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3176.45 | 0.0963998 | 87.1535ms | 2632 | 80 | 46.4226 | 790.212 | 0.0237222 | 0.753923 | 1(Win) | true |
| Jsonifier (two-stage) | 2818.27 | 0.175581 | 98.952ms | 2632 | 160 | 391.275 | 890.644 | 1.11238 | 0.852049 | 2(Loss) | true |
| Glaze | 2411.29 | 0.104979 | 112.251ms | 2632 | 30 | 35.8264 | 1040.97 | 0.00640471 | 1.00128 | 3(Loss) | true |
| simdjson (ondemand) | 1745.04 | 0.159271 | 159.322ms | 2632 | 40 | 209.938 | 1438.4 | 0.00463456 | 1.39063 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12738.2 | 0.268399 | 24.2417ms | 2632 | 80 | 22.3772 | 197.05 | 0.139754 | 0.16923 | 1(Win) | true |
| Glaze | 3973.64 | 0.0819468 | 66.2122ms | 2632 | 160 | 42.8726 | 631.681 | 0.201257 | 0.59777 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13485.9 | 0.0546085 | 21.2061ms | 2632 | 2560 | 26.4469 | 186.126 | 0.213612 | 0.157047 | 1(Win) | true |
| Glaze | 4406.05 | 0.138899 | 60.2554ms | 2632 | 80 | 50.091 | 569.688 | 0.164294 | 0.537315 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2949.94 | 0.0925247 | 111.696ms | 3370 | 80 | 81.2905 | 1089.47 | 0.0987688 | 0.818257 | 1(Win) | true |
| Jsonifier (two-stage) | 2860.72 | 0.225124 | 114.955ms | 3370 | 4890 | 31279.5 | 1123.45 | 0.067739 | 0.84318 | 2(Loss) | true |
| Glaze | 2179.15 | 0.0932117 | 148.337ms | 3370 | 30 | 56.6954 | 1474.83 | 0.249235 | 1.11407 | 3(Loss) | true |
| simdjson (ondemand) | 1805.79 | 0.103851 | 183.115ms | 3370 | 80 | 273.297 | 1779.76 | 0.119956 | 1.35098 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3225.86 | 0.0540713 | 104.921ms | 3370 | 160 | 46.4325 | 996.288 | 0.00501888 | 0.746942 | 1(Win) | true |
| Jsonifier (two-stage) | 3100.12 | 0.256024 | 113.434ms | 3370 | 4890 | 34448.8 | 1036.7 | 0.439528 | 0.777389 | 2(Loss) | true |
| Glaze | 2568.85 | 0.0449607 | 135.975ms | 3370 | 40 | 12.6564 | 1251.1 | 0.00799361 | 0.942767 | 3(Loss) | true |
| simdjson (ondemand) | 2034.59 | 0.0703081 | 167.568ms | 3370 | 320 | 394.7 | 1579.62 | 0.208752 | 1.19437 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15040.1 | 0.0618354 | 25.4363ms | 3643 | 1280 | 26.1157 | 230.998 | 0.00270572 | 0.146183 | 1(Win) | true |
| Glaze | 4475.08 | 0.0710641 | 93.7251ms | 3682 | 640 | 198.997 | 784.663 | 0.0744193 | 0.534917 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15406.2 | 0.126064 | 25.0628ms | 3643 | 320 | 25.862 | 225.509 | 0.0346318 | 0.142212 | 1(Win) | true |
| Glaze | 4657.14 | 0.101411 | 77.5094ms | 3682 | 80 | 46.772 | 753.987 | 0.114261 | 0.512469 | 2(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 881.657 | 0.138932 | 551.704ms | 4630 | 4890 | 236743 | 5008.2 | 0.166694 | 2.79292 | 1(Win) | true |
| Jsonifier (two-stage) | 835.512 | 0.0790679 | 554.093ms | 4630 | 40 | 698.421 | 5284.8 | 0.284911 | 2.948 | 2(Loss) | true |
| Glaze | 744.254 | 0.0767453 | 606.768ms | 4630 | 80 | 1658.49 | 5932.8 | 0.0341439 | 3.3116 | 3(Loss) | true |
| simdjson (ondemand) | 733.084 | 0.0846108 | 627.979ms | 4630 | 40 | 1038.88 | 6023.2 | 0.149751 | 3.36298 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1058.45 | 0.0695537 | 494.967ms | 4630 | 80 | 673.518 | 4171.66 | 0.0230777 | 2.32357 | 1(Win) | true |
| Jsonifier (two-stage) | 968.89 | 0.187366 | 537.052ms | 4630 | 2560 | 186653 | 4557.29 | 0.0616848 | 2.54008 | 2(Loss) | true |
| Glaze | 844.981 | 0.144187 | 611.295ms | 4630 | 40 | 2270.81 | 5225.57 | 0.154768 | 2.91447 | 3(Loss) | true |
| simdjson (ondemand) | 823.788 | 0.0530099 | 636.603ms | 4630 | 160 | 1291.71 | 5360.01 | 0.147636 | 2.9903 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1589.23 | 0.0652784 | 280.769ms | 4630 | 40 | 131.579 | 2778.4 | 0.277908 | 1.54327 | 1(Win) | true |
| Glaze | 1050.32 | 0.0232251 | 461.187ms | 4630 | 80 | 76.2644 | 4203.96 | 0.0193233 | 2.34265 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1618.69 | 0.0508184 | 270.015ms | 4630 | 40 | 76.866 | 2727.82 | 0.139193 | 1.51504 | 1(Win) | true |
| Glaze | 1085.49 | 0.0414502 | 425.176ms | 4630 | 40 | 113.717 | 4067.78 | 0.0554869 | 2.26614 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1910.61 | 0.277306 | 585.456ms | 11579 | 640 | 164398 | 5779.63 | 0.0774601 | 1.28768 | 1(Win) | true |
| Jsonifier | 1893.78 | 0.120511 | 588.275ms | 11579 | 4890 | 241461 | 5830.98 | 0.385646 | 1.3016 | 2(Loss) | true |
| simdjson (ondemand) | 1750.48 | 0.0505982 | 639.584ms | 11579 | 80 | 815.058 | 6308.32 | 0.249837 | 1.40842 | 3(Loss) | true |
| Glaze | 1553.48 | 0.402973 | 696.136ms | 11579 | 320 | 262564 | 7108.31 | 0.267081 | 1.5876 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 2218.71 | 0.211688 | 579.69ms | 11579 | 1280 | 142083 | 4977.04 | 0.0793175 | 1.11004 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2206.58 | 0.228996 | 591.208ms | 11579 | 640 | 84049.7 | 5004.39 | 0.0234537 | 1.11629 | 1(Tie) | true |
| simdjson (ondemand) | 1973.8 | 0.129663 | 668.15ms | 11579 | 30 | 1578.66 | 5594.6 | 0.0131062 | 1.24816 | 3(Loss) | true |
| Glaze | 1806.15 | 0.270409 | 697.852ms | 11579 | 320 | 87463.7 | 6113.89 | 0.0054688 | 1.3647 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4651.69 | 0.0430771 | 309.631ms | 14795 | 80 | 136.582 | 3033.22 | 0.331602 | 0.527292 | 1(Win) | true |
| Glaze | 3257.44 | 0.382152 | 475.007ms | 14795 | 320 | 87679.5 | 4331.5 | 0.0209179 | 0.755336 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4582.42 | 0.0515664 | 302.173ms | 14795 | 40 | 100.84 | 3079.07 | 0.083699 | 0.535372 | 1(Win) | true |
| Glaze | 3767.39 | 0.0649937 | 383.007ms | 14795 | 30 | 177.752 | 3745.2 | 0.277567 | 0.652439 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1799.76 | 0.118349 | 169.693ms | 3223 | 30 | 122.557 | 1707.83 | 0.212294 | 1.35364 | 1(Win) | true |
| Jsonifier (two-stage) | 1491.11 | 0.166531 | 212.5ms | 3223 | 4890 | 57623.6 | 2061.35 | 0.442444 | 1.63755 | 2(Loss) | true |
| Glaze | 1314.76 | 0.107492 | 282.604ms | 3223 | 30 | 189.454 | 2337.83 | 0.0142562 | 1.86213 | 3(Loss) | true |
| simdjson (ondemand) | 1043 | 0.168347 | 297.9ms | 3223 | 4890 | 120359 | 2946.98 | 0.0846532 | 2.35193 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2307.64 | 0.0802611 | 149.591ms | 3223 | 80 | 91.429 | 1331.96 | 0.376776 | 1.05091 | 1(Win) | true |
| Jsonifier (two-stage) | 1785.89 | 0.211065 | 193.121ms | 3223 | 4890 | 64528.5 | 1721.1 | 0.550314 | 1.36422 | 2(Loss) | true |
| Glaze | 1529.77 | 0.117787 | 219.414ms | 3223 | 40 | 224.038 | 2009.25 | 0.101924 | 1.59645 | 3(Loss) | true |
| simdjson (ondemand) | 1173.32 | 0.0808265 | 283.572ms | 3223 | 80 | 358.661 | 2619.65 | 0.0582478 | 2.08773 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9742.29 | 0.448963 | 34.4553ms | 3223 | 40 | 80.2564 | 315.5 | 0.0634317 | 0.232889 | 1(Win) | true |
| Glaze | 2784.85 | 0.297588 | 111.739ms | 3223 | 4890 | 52754 | 1103.72 | 0.386462 | 0.867407 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11109.9 | 0.14693 | 30.0304ms | 3223 | 160 | 26.4388 | 276.663 | 0.262741 | 0.200741 | 1(Win) | true |
| Glaze | 3069.93 | 0.464736 | 103.288ms | 3223 | 80 | 1732.08 | 1001.23 | 0.681281 | 0.785697 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2547.08 | 0.339249 | 223.745ms | 5839 | 1280 | 70410.9 | 2186.23 | 0.000536022 | 0.959422 | 1(Win) | true |
| Jsonifier | 2467.5 | 0.0522627 | 231.04ms | 5839 | 80 | 111.285 | 2256.74 | 0.0171679 | 0.990912 | 2(Loss) | true |
| simdjson (ondemand) | 1887.23 | 0.104316 | 299.547ms | 5839 | 40 | 378.958 | 2950.62 | 0.260225 | 1.29998 | 3(Loss) | true |
| Glaze | 1753.6 | 0.0802161 | 320.57ms | 5839 | 40 | 259.538 | 3175.47 | 0.0920274 | 1.40006 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3054.58 | 0.299746 | 206.529ms | 5839 | 2560 | 76439.9 | 1823 | 0.0394969 | 0.796493 | 1(Win) | true |
| Jsonifier | 2924 | 0.407642 | 211.173ms | 5839 | 1280 | 77142 | 1904.41 | 0.326747 | 0.834888 | 2(Loss) | true |
| simdjson (ondemand) | 2008.33 | 0.234127 | 295.992ms | 5839 | 40 | 1685.65 | 2772.7 | 0.119159 | 1.21952 | 3(Loss) | true |
| Glaze | 1992.24 | 0.139604 | 303.326ms | 5839 | 30 | 456.783 | 2795.1 | 0.321832 | 1.2306 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11490.4 | 0.168371 | 60.0064ms | 6938 | 80 | 75.2011 | 575.837 | 0.045565 | 0.205344 | 1(Win) | true |
| Glaze | 4211.37 | 0.306732 | 160.452ms | 6960 | 2560 | 59831.3 | 1576.11 | 0.027701 | 0.578228 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12919.6 | 0.0975607 | 54.1366ms | 6938 | 160 | 39.9432 | 512.138 | 0.0731689 | 0.181779 | 1(Win) | true |
| Glaze | 4555.38 | 0.284537 | 149.408ms | 6960 | 4890 | 84053.1 | 1457.08 | 0.000175545 | 0.533481 | 2(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2303.65 | 0.0603998 | 202.009ms | 4857 | 320 | 471.982 | 2010.72 | 0.137045 | 1.06042 | 1(Win) | true |
| Jsonifier (two-stage) | 1776.43 | 0.12543 | 259.026ms | 4857 | 160 | 1711.45 | 2607.47 | 0.0543814 | 1.37928 | 2(Loss) | true |
| Glaze | 1714.93 | 0.232312 | 315.887ms | 4857 | 2560 | 100792 | 2700.98 | 0.222657 | 1.42953 | 3(Loss) | true |
| simdjson (ondemand) | 785.435 | 0.110715 | 585.232ms | 4857 | 30 | 1278.93 | 5897.37 | 0.13096 | 3.13745 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3177.32 | 0.0772769 | 169.842ms | 4857 | 30 | 38.0747 | 1457.83 | 0.0434246 | 0.765823 | 1(Win) | true |
| Jsonifier (two-stage) | 2231.44 | 0.185287 | 230.999ms | 4857 | 4890 | 72337.6 | 2075.79 | 0.0483244 | 1.09523 | 2(Loss) | true |
| Glaze | 2197.21 | 0.0873874 | 238.062ms | 4857 | 40 | 135.753 | 2108.12 | 0.0945651 | 1.11302 | 3(Loss) | true |
| simdjson (ondemand) | 882.47 | 0.161088 | 559.827ms | 4857 | 30 | 2144.78 | 5248.9 | 0.44396 | 2.79039 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12943.4 | 0.271197 | 55.5295ms | 4857 | 30 | 28.2575 | 357.867 | 1.02332 | 0.176453 | 1(Win) | true |
| Glaze | 3548.47 | 0.158965 | 133.371ms | 4857 | 40 | 172.233 | 1305.35 | 0.288107 | 0.683308 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14794.7 | 0.179786 | 33.9567ms | 4857 | 320 | 101.388 | 313.084 | 0.0269569 | 0.152924 | 1(Win) | true |
| Glaze | 4137 | 0.184168 | 117.556ms | 4857 | 40 | 170.079 | 1119.65 | 0.176825 | 0.584805 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2488.23 | 0.118126 | 255.372ms | 6701 | 40 | 368.174 | 2568.32 | 0.21272 | 0.983682 | 1(Win) | true |
| Jsonifier (two-stage) | 2330.16 | 0.233323 | 280.666ms | 6701 | 40 | 1637.89 | 2742.55 | 0.359076 | 1.05187 | 2(Loss) | true |
| Glaze | 1806.27 | 0.126017 | 350.717ms | 6701 | 40 | 795.128 | 3538 | 0.0490159 | 1.36004 | 3(Loss) | true |
| simdjson (ondemand) | 1083.89 | 0.113876 | 599.806ms | 6701 | 4890 | 220437 | 5895.98 | 0.0990864 | 2.27386 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3301.13 | 0.0722806 | 212.099ms | 6701 | 40 | 78.3173 | 1935.88 | 0.0511995 | 0.73971 | 1(Win) | true |
| Jsonifier (two-stage) | 2609.85 | 0.186928 | 261.563ms | 6701 | 30 | 628.516 | 2448.63 | 0.141375 | 0.937283 | 2(Loss) | true |
| Glaze | 2434.78 | 0.0811799 | 289.452ms | 6701 | 40 | 181.6 | 2624.7 | 0.211263 | 1.00703 | 3(Loss) | true |
| simdjson (ondemand) | 1204.67 | 0.205355 | 567.415ms | 6701 | 1280 | 151903 | 5304.85 | 0.133455 | 2.0446 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13665 | 0.235758 | 53.7812ms | 7376 | 30 | 44.1851 | 514.767 | 0.129341 | 0.171068 | 1(Win) | true |
| Glaze | 3505.47 | 0.118227 | 209.865ms | 7376 | 30 | 168.851 | 2006.67 | 0.116414 | 0.697225 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15815.9 | 0.213085 | 46.6208ms | 7376 | 80 | 71.8543 | 444.762 | 0.025288 | 0.147153 | 1(Win) | true |
| Glaze | 3701.73 | 0.0820454 | 198.614ms | 7376 | 40 | 97.2301 | 1900.28 | 0.340139 | 0.659236 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2592.98 | 0.180458 | 64.005ms | 1691 | 30 | 37.7885 | 621.933 | 0.213927 | 0.914291 | 1(Win) | true |
| Jsonifier (two-stage) | 2087.73 | 0.226802 | 78.4218ms | 1691 | 80 | 245.542 | 772.45 | 0.0226501 | 1.14407 | 2(Loss) | true |
| Glaze | 1889.56 | 0.342866 | 87.2124ms | 1691 | 2560 | 21920.7 | 853.46 | 0.262803 | 1.27019 | 3(Loss) | true |
| simdjson (ondemand) | 1427.56 | 0.154397 | 118.771ms | 1691 | 30 | 91.2644 | 1129.67 | 0.00295081 | 1.69026 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3497.93 | 0.12926 | 53.609ms | 1691 | 30 | 10.654 | 461.033 | 0.137184 | 0.667731 | 1(Win) | true |
| Jsonifier (two-stage) | 2645.27 | 0.188063 | 65.6177ms | 1691 | 4890 | 6427.85 | 609.641 | 0.066055 | 0.893389 | 2(Loss) | true |
| Glaze | 2224.06 | 0.156387 | 85.6888ms | 1691 | 30 | 38.5759 | 725.1 | 0.0780891 | 1.07215 | 3(Loss) | true |
| simdjson (ondemand) | 1715.37 | 0.115029 | 102.597ms | 1691 | 40 | 46.7788 | 940.125 | 0.167251 | 1.39914 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14007.5 | 0.287943 | 16.124ms | 1996 | 160 | 24.4981 | 135.894 | 0.31634 | 0.140969 | 1(Win) | true |
| Glaze | 4687.39 | 0.109584 | 44.794ms | 1996 | 320 | 63.373 | 406.097 | 0.0161573 | 0.494231 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16455.9 | 0.473695 | 14.0551ms | 1996 | 80 | 24.0196 | 115.675 | 0.1726 | 0.116326 | 1(Win) | true |
| Glaze | 5032.48 | 0.443544 | 40.479ms | 1996 | 4890 | 13763.8 | 378.249 | 0.000858057 | 0.457627 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2527.2 | 0.0998686 | 83.5885ms | 2158 | 80 | 52.9139 | 814.35 | 0.11064 | 0.946513 | 1(Win) | true |
| Jsonifier (two-stage) | 2414.11 | 0.351655 | 91.0582ms | 2158 | 40 | 359.487 | 852.5 | 0.0156378 | 0.99393 | 2(Loss) | true |
| Glaze | 2097.49 | 0.0751841 | 101.572ms | 2158 | 160 | 87.0715 | 981.188 | 0.11961 | 1.14896 | 3(Loss) | true |
| simdjson (ondemand) | 1705.57 | 0.0619084 | 122.689ms | 2158 | 160 | 89.2855 | 1206.65 | 0.143162 | 1.41752 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3415.9 | 0.0351715 | 70.8345ms | 2158 | 1280 | 57.476 | 602.486 | 0.808777 | 0.692572 | 1(Win) | true |
| Jsonifier (two-stage) | 2938.63 | 0.112842 | 80.6905ms | 2158 | 1280 | 799.394 | 700.335 | 0.609914 | 0.809229 | 2(Loss) | true |
| Glaze | 2398.95 | 0.0858893 | 95.2202ms | 2158 | 160 | 86.8678 | 857.888 | 0.132769 | 1.00002 | 3(Loss) | true |
| simdjson (ondemand) | 2041.8 | 0.0831123 | 110.981ms | 2158 | 160 | 112.287 | 1007.95 | 0.156014 | 1.17694 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15029.7 | 0.0982807 | 20.7647ms | 2866 | 2560 | 81.7767 | 181.855 | 0.0373891 | 0.14083 | 1(Win) | true |
| Glaze | 4526.86 | 0.0407611 | 64.1118ms | 2866 | 1280 | 77.5283 | 603.781 | 0.0439742 | 0.523559 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16465.2 | 0.353803 | 19.1013ms | 2866 | 80 | 27.5949 | 166 | 0.135359 | 0.131625 | 1(Win) | true |
| Glaze | 4891.25 | 0.273898 | 58.3171ms | 2866 | 40 | 93.7026 | 558.8 | 0.35071 | 0.480565 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2159.23 | 0.0749358 | 204.216ms | 4390 | 160 | 337.777 | 1938.94 | 0.0570868 | 1.13118 | 1(Win) | true |
| Jsonifier (two-stage) | 1858.87 | 0.152037 | 226.216ms | 4390 | 80 | 938.038 | 2252.25 | 0.0833194 | 1.31591 | 2(Loss) | true |
| Glaze | 1641.69 | 0.0633638 | 259.21ms | 4390 | 160 | 417.784 | 2550.2 | 0.0426255 | 1.49242 | 3(Loss) | true |
| simdjson (ondemand) | 1058.74 | 0.173177 | 402.805ms | 4390 | 40 | 1875.82 | 3954.35 | 0.231696 | 2.32368 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2399.4 | 0.0969463 | 196.157ms | 4390 | 30 | 85.8437 | 1744.87 | 0.213504 | 1.01666 | 1(Win) | true |
| Jsonifier (two-stage) | 2125.26 | 0.198827 | 217.393ms | 4390 | 4890 | 75017.9 | 1969.93 | 0.00901493 | 1.14963 | 2(Loss) | true |
| Glaze | 1774.17 | 0.133771 | 253.754ms | 4390 | 40 | 398.589 | 2359.78 | 0.0837645 | 1.3792 | 3(Loss) | true |
| simdjson (ondemand) | 1096.69 | 0.201697 | 398.5ms | 4390 | 1280 | 75887.6 | 3817.52 | 0.13213 | 2.24141 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12253.7 | 0.12657 | 35.8432ms | 4390 | 80 | 14.9606 | 341.663 | 0.0622346 | 0.18668 | 1(Win) | true |
| Glaze | 2863.56 | 0.205577 | 150.316ms | 4390 | 80 | 722.695 | 1462.04 | 0.0094038 | 0.849339 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13575.8 | 0.0426429 | 33.3628ms | 4390 | 2560 | 44.2722 | 308.389 | 0.409536 | 0.167248 | 1(Win) | true |
| Glaze | 2854.46 | 0.150193 | 144.448ms | 4390 | 80 | 388.213 | 1466.7 | 0.0170422 | 0.851207 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3454.61 | 0.112337 | 266.355ms | 9378 | 40 | 338.317 | 2588.88 | 0.0498681 | 0.709728 | 1(Win) | true |
| Jsonifier | 3282.44 | 0.121832 | 278.792ms | 9378 | 30 | 330.575 | 2724.67 | 0.161227 | 0.746701 | 2(Loss) | true |
| Glaze | 2431.17 | 0.0726104 | 365.177ms | 9378 | 40 | 285.395 | 3678.7 | 0.0018122 | 1.01124 | 3(Loss) | true |
| simdjson (ondemand) | 2111.19 | 0.088442 | 438.968ms | 9378 | 80 | 1122.98 | 4236.26 | 0.0309729 | 1.16514 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3799.63 | 0.149095 | 263.226ms | 9378 | 30 | 369.476 | 2353.8 | 0.0836227 | 0.644679 | 1(Win) | true |
| Jsonifier | 3617.3 | 0.151482 | 267.809ms | 9378 | 4890 | 68593.1 | 2472.44 | 0.0207748 | 0.677341 | 2(Loss) | true |
| Glaze | 2752.08 | 0.0826258 | 350.481ms | 9378 | 40 | 288.397 | 3249.75 | 0.195782 | 0.892234 | 3(Loss) | true |
| simdjson (ondemand) | 2182.01 | 0.0811185 | 427.585ms | 9378 | 80 | 884.379 | 4098.77 | 0.0109801 | 1.12709 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18605.9 | 0.0420345 | 63.7107ms | 11521 | 320 | 19.7171 | 590.528 | 0.0544766 | 0.127364 | 1(Win) | true |
| Glaze | 5269.43 | 0.122226 | 218.613ms | 11521 | 30 | 194.852 | 2085.1 | 0.0159839 | 0.463603 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19290.3 | 0.138142 | 60.1812ms | 11521 | 40 | 24.7635 | 569.575 | 0.0453349 | 0.12275 | 1(Win) | true |
| Glaze | 5849.51 | 0.103121 | 196.792ms | 11521 | 40 | 150.071 | 1878.33 | 0.204109 | 0.41754 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3243.76 | 0.104969 | 144.922ms | 4669 | 30 | 62.2862 | 1372.7 | 0.242242 | 0.748783 | 1(Win) | true |
| Jsonifier (two-stage) | 2361.55 | 0.132591 | 188.046ms | 4669 | 30 | 187.5 | 1885.5 | 0.176476 | 1.0326 | 2(Loss) | true |
| Glaze | 1608.27 | 0.062511 | 285.466ms | 4669 | 80 | 239.626 | 2768.64 | 0.000451488 | 1.5248 | 3(Loss) | true |
| simdjson (ondemand) | 612.887 | 0.0612253 | 730.087ms | 4669 | 30 | 593.568 | 7265.13 | 0.248835 | 4.02464 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3582.62 | 0.0740382 | 134.519ms | 4669 | 80 | 67.7403 | 1242.86 | 0.061388 | 0.676767 | 1(Win) | true |
| Jsonifier (two-stage) | 2564.61 | 0.199398 | 183.119ms | 4669 | 4890 | 58607.7 | 1736.21 | 0.409043 | 0.950502 | 2(Loss) | true |
| Glaze | 1796.41 | 0.0602551 | 260.949ms | 4669 | 80 | 178.45 | 2478.68 | 0.0786092 | 1.36359 | 3(Loss) | true |
| simdjson (ondemand) | 627.765 | 0.146394 | 712.828ms | 4669 | 2560 | 276020 | 7092.95 | 0.195027 | 3.92853 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19971.2 | 0.161899 | 25.3477ms | 4669 | 160 | 20.8471 | 222.956 | 0.0532332 | 0.110012 | 1(Win) | true |
| Glaze | 3931.77 | 0.0922591 | 120.391ms | 4669 | 160 | 174.667 | 1132.49 | 0.0513511 | 0.615379 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21517.7 | 0.0673354 | 23.461ms | 4669 | 1280 | 24.8515 | 206.932 | 0.422187 | 0.100806 | 1(Win) | true |
| Glaze | 4254.75 | 0.29709 | 110.187ms | 4669 | 40 | 386.666 | 1046.53 | 0.0962579 | 0.56866 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3697.19 | 0.171014 | 239.61ms | 7932 | 4890 | 59868.2 | 2046.03 | 0.06544 | 0.660825 | 1(Win) | true |
| Jsonifier (two-stage) | 3529.61 | 0.125403 | 219.246ms | 7932 | 30 | 216.695 | 2143.17 | 0.704832 | 0.692604 | 2(Loss) | true |
| Glaze | 2112.96 | 0.0645953 | 366.4ms | 7932 | 40 | 213.917 | 3580.07 | 0.0216523 | 1.1633 | 3(Loss) | true |
| simdjson (ondemand) | 993.779 | 0.241137 | 754.112ms | 7932 | 80 | 26952.7 | 7611.9 | 0.0833525 | 2.48248 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3998.33 | 0.0434196 | 196.459ms | 7932 | 160 | 107.969 | 1891.92 | 0.019825 | 0.610542 | 1(Win) | true |
| Jsonifier (two-stage) | 3801.11 | 0.270572 | 203.741ms | 7932 | 2560 | 74224.6 | 1990.09 | 0.16138 | 0.642426 | 2(Loss) | true |
| Glaze | 2244.67 | 0.0346147 | 350.769ms | 7932 | 80 | 108.861 | 3370 | 0.16496 | 1.0945 | 3(Loss) | true |
| simdjson (ondemand) | 1087.47 | 0.060374 | 717.674ms | 7932 | 40 | 705.497 | 6956.12 | 0.0207208 | 2.26826 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20868.4 | 0.049365 | 45.2679ms | 9249 | 1280 | 55.726 | 422.673 | 0.027733 | 0.111448 | 1(Win) | true |
| Glaze | 3828.02 | 0.119766 | 225.258ms | 9249 | 40 | 304.626 | 2304.2 | 0.109823 | 0.63902 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22087.6 | 0.155627 | 42.9646ms | 9249 | 160 | 61.7993 | 399.344 | 0.220189 | 0.10463 | 1(Win) | true |
| Glaze | 4414.96 | 0.0734214 | 204.625ms | 9249 | 80 | 172.136 | 1997.88 | 0.031293 | 0.553425 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 790.054 | 0.0719244 | 579.979ms | 4604 | 80 | 1278.2 | 5557.49 | 0.152937 | 3.11936 | 1(Win) | true |
| Jsonifier (two-stage) | 697.349 | 0.148687 | 627.611ms | 4604 | 2560 | 224365 | 6296.3 | 0.0711903 | 3.53421 | 2(Loss) | true |
| Glaze | 641.418 | 0.35933 | 681.623ms | 4604 | 320 | 193609 | 6845.32 | 0.63112 | 3.84414 | 3(Loss) | true |
| simdjson (ondemand) | 546.767 | 0.106962 | 815.666ms | 4604 | 4890 | 360770 | 8030.33 | 0.17576 | 4.51366 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 898.516 | 0.132812 | 617.112ms | 4604 | 30 | 1263.62 | 4886.63 | 0.0545409 | 2.73928 | 1(Win) | true |
| Jsonifier (two-stage) | 825.215 | 0.112294 | 612.121ms | 4604 | 4890 | 174565 | 5320.69 | 0.305022 | 2.98478 | 2(Loss) | true |
| Glaze | 714.014 | 0.139252 | 694.018ms | 4604 | 4890 | 358569 | 6149.35 | 0.260843 | 3.45218 | 3(Loss) | true |
| simdjson (ondemand) | 586.418 | 0.306845 | 849.33ms | 4604 | 40 | 21113.2 | 7487.35 | 0.320622 | 4.20607 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2305.37 | 0.0206343 | 208.653ms | 4918 | 320 | 56.3928 | 2034.45 | 0.0431813 | 1.05989 | 1(Win) | true |
| Glaze | 877.249 | 0.0267282 | 529.434ms | 4604 | 160 | 286.342 | 5005.1 | 0.103288 | 2.80776 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2348.31 | 0.0668086 | 206.277ms | 4918 | 40 | 71.2179 | 1997.25 | 0.0626253 | 1.04027 | 1(Win) | true |
| Glaze | 859.307 | 0.0512037 | 523.808ms | 4604 | 30 | 205.352 | 5109.6 | 0.0848797 | 2.86597 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2491.5 | 0.0996048 | 697.572ms | 18245 | 40 | 1935.46 | 6983.65 | 0.372575 | 0.9898 | 1(Win) | true |
| Jsonifier | 2017.7 | 0.232611 | 910.506ms | 18245 | 1280 | 515044 | 8623.58 | 0.114064 | 1.22324 | 2(Loss) | true |
| simdjson (ondemand) | 1952.22 | 0.0833594 | 932.433ms | 18245 | 30 | 1656.01 | 8912.83 | 0.229105 | 1.26462 | 3(Loss) | true |
| Glaze | 1715.53 | 0.0613575 | 1032.5ms | 18245 | 40 | 1549.13 | 10142.5 | 0.0183256 | 1.43933 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2866.02 | 0.216062 | 695.602ms | 18245 | 1280 | 220241 | 6071.07 | 0.319425 | 0.859879 | 1(Win) | true |
| Jsonifier | 2189.91 | 0.0665069 | 874.025ms | 18245 | 30 | 837.702 | 7945.43 | 0.0293584 | 1.12664 | 2(Loss) | true |
| simdjson (ondemand) | 1967.01 | 0.175604 | 964.585ms | 18245 | 1280 | 308855 | 8845.81 | 0.130726 | 1.25432 | 3(Loss) | true |
| Glaze | 1893.13 | 0.263687 | 1034.49ms | 18245 | 30 | 17620.8 | 9191 | 0.215893 | 1.30405 | 4(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7762.14 | 0.0673374 | 314.4ms | 24893 | 80 | 339.309 | 3058.41 | 0.019213 | 0.316106 | 1(Win) | true |
| Glaze | 3703.64 | 0.104134 | 628.933ms | 24579 | 30 | 1303.1 | 6329 | 0.0152759 | 0.665675 | 2(Loss) | true |

----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7956.12 | 0.045737 | 298.555ms | 24893 | 160 | 297.994 | 2983.84 | 0.0354115 | 0.308336 | 1(Win) | true |
| Glaze | 4148.26 | 0.119789 | 575.279ms | 24579 | 40 | 1832.69 | 5650.65 | 0.361186 | 0.594011 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 924.425 | 0.0542828 | 475.043ms | 4604 | 80 | 531.792 | 4749.68 | 0.218484 | 2.6626 | 1(Win) | true |
| Jsonifier (two-stage) | 801.796 | 0.128254 | 551.567ms | 4604 | 30 | 1479.82 | 5476.1 | 0.345763 | 3.07229 | 2(Loss) | true |
| Glaze | 648.281 | 0.350421 | 691.548ms | 4604 | 320 | 180250 | 6772.86 | 0.892795 | 3.80395 | 3(Loss) | true |
| simdjson (ondemand) | 523.075 | 0.107108 | 840.873ms | 4604 | 4890 | 395271 | 8394.04 | 0.0715552 | 4.7181 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1191.51 | 0.193212 | 461.963ms | 4604 | 40 | 2027.69 | 3685 | 0.10504 | 2.06278 | 1(Win) | true |
| Jsonifier (two-stage) | 961.752 | 0.143052 | 550.938ms | 4604 | 30 | 1279.54 | 4565.33 | 0.371557 | 2.55969 | 2(Loss) | true |
| Glaze | 701.441 | 0.1566 | 730.603ms | 4604 | 30 | 2882.67 | 6259.57 | 0.0623435 | 3.51407 | 3(Loss) | true |
| simdjson (ondemand) | 592.06 | 0.20096 | 857.574ms | 4604 | 30 | 6663.17 | 7416 | 0.0445182 | 4.16597 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2384.99 | 0.0623859 | 208.446ms | 4918 | 30 | 45.154 | 1966.53 | 0.0118666 | 1.02469 | 1(Win) | true |
| Glaze | 844.986 | 0.0527624 | 537.703ms | 4604 | 80 | 601.327 | 5196.2 | 0.278752 | 2.9153 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2293.16 | 0.0499808 | 205.862ms | 4918 | 80 | 83.5998 | 2045.29 | 0.0726753 | 1.06531 | 1(Win) | true |
| Glaze | 860.059 | 0.0454773 | 512.22ms | 4604 | 30 | 161.706 | 5105.13 | 0.0685115 | 2.86296 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2717.34 | 0.136726 | 636.894ms | 18245 | 2560 | 196221 | 6403.25 | 0.11833 | 0.906756 | 1(Win) | true |
| Jsonifier | 2469.94 | 0.10818 | 710.784ms | 18245 | 4890 | 283999 | 7044.62 | 0.0561088 | 0.998348 | 2(Loss) | true |
| simdjson (ondemand) | 1986.88 | 0.0665349 | 935.361ms | 18245 | 30 | 1018.51 | 8757.33 | 0.0346496 | 1.2424 | 3(Loss) | true |
| Glaze | 1887.53 | 0.212197 | 939.666ms | 18245 | 1280 | 489768 | 9218.31 | 0.134791 | 1.3079 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3238.73 | 0.126107 | 621.196ms | 18245 | 4890 | 224453 | 5372.41 | 0.283595 | 0.760664 | 1(Win) | true |
| Jsonifier | 2778.46 | 0.0563934 | 755.042ms | 18245 | 80 | 997.759 | 6262.39 | 0.522811 | 0.887107 | 2(Loss) | true |
| simdjson (ondemand) | 2066.42 | 0.082336 | 989.211ms | 18245 | 40 | 1922.61 | 8420.27 | 0.33369 | 1.19411 | 3(Loss) | true |
| Glaze | 1990.37 | 0.0769304 | 964.939ms | 18245 | 30 | 1356.86 | 8741.97 | 0.21801 | 1.24031 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8098.28 | 0.0585714 | 292.655ms | 24893 | 80 | 235.847 | 2931.46 | 0.140942 | 0.302996 | 1(Win) | true |
| Glaze | 3758.96 | 0.0606402 | 618.548ms | 24579 | 80 | 1143.94 | 6235.86 | 0.320749 | 0.655759 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8143.62 | 0.0362722 | 291.587ms | 24893 | 160 | 178.891 | 2915.14 | 0.077028 | 0.301286 | 1(Win) | true |
| Glaze | 4177.04 | 0.378929 | 572.991ms | 24579 | 640 | 289393 | 5611.72 | 0.168542 | 0.589876 | 2(Loss) | true |

----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.81 | 0.0672507 | 243.273ms | 5094 | 40 | 105.382 | 2413.55 | 0.0545234 | 1.21663 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.73 | 0.131927 | 267.008ms | 5094 | 80 | 1064.79 | 2765.38 | 0.018084 | 1.39512 | 2(Loss) | true |
| Glaze | 1244.93 | 0.54917 | 390.317ms | 5094 | 320 | 146958 | 3902.24 | 0.191031 | 1.97526 | 3(Loss) | true |
| simdjson (ondemand) | 845.119 | 0.110571 | 567.65ms | 5094 | 4890 | 197548 | 5748.33 | 0.168443 | 2.91478 | 4(Loss) | true |

----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2435.5 | 0.0902065 | 245.475ms | 5094 | 30 | 97.1264 | 1994.67 | 0.0317413 | 1.00342 | 1(Win) | true |
| Jsonifier (two-stage) | 2216.05 | 0.238722 | 323.875ms | 5094 | 30 | 821.614 | 2192.2 | 0.618058 | 1.10349 | 2(Loss) | true |
| Glaze | 1525.02 | 0.0291895 | 366.561ms | 5094 | 160 | 138.338 | 3185.54 | 0.122474 | 1.60967 | 3(Loss) | true |
| simdjson (ondemand) | 1034.44 | 0.101135 | 517.124ms | 5094 | 30 | 676.754 | 4696.27 | 0.0149032 | 2.37968 | 4(Loss) | true |

----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15327.2 | 0.0699261 | 33.9157ms | 5094 | 640 | 31.4375 | 316.953 | 0.156023 | 0.148026 | 1(Win) | true |
| Glaze | 3218.92 | 0.201344 | 152.836ms | 5094 | 4890 | 45152.7 | 1509.21 | 0.0398518 | 0.755399 | 2(Loss) | true |

----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16998 | 0.123178 | 31.4713ms | 5094 | 320 | 39.6589 | 285.8 | 0.22136 | 0.132546 | 1(Win) | true |
| Glaze | 3451.76 | 0.198564 | 143.728ms | 5094 | 4890 | 38189.5 | 1407.4 | 0.0175072 | 0.703666 | 2(Loss) | true |

----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2604.64 | 0.0969735 | 300.864ms | 8051 | 40 | 326.866 | 2947.82 | 0.143685 | 0.941604 | 1(Win) | true |
| Jsonifier (two-stage) | 2374.09 | 0.169043 | 330.504ms | 8051 | 30 | 896.645 | 3234.1 | 0.329758 | 1.03362 | 2(Loss) | true |
| Glaze | 1603.58 | 0.085463 | 478.555ms | 8051 | 30 | 502.34 | 4788.07 | 0.236834 | 1.53493 | 3(Loss) | true |
| simdjson (ondemand) | 1301.26 | 0.417162 | 599.321ms | 8051 | 320 | 193878 | 5900.44 | 0.139783 | 1.89392 | 4(Loss) | true |

----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3187.93 | 0.0881054 | 297.053ms | 8051 | 30 | 135.085 | 2408.47 | 0.0594769 | 0.768037 | 1(Win) | true |
| Jsonifier (two-stage) | 2770.66 | 0.154101 | 329.231ms | 8051 | 4890 | 89176.8 | 2771.19 | 0.0858629 | 0.884461 | 2(Loss) | true |
| Glaze | 1949.53 | 0.0837045 | 445.281ms | 8051 | 40 | 434.708 | 3938.4 | 0.0524473 | 1.26124 | 3(Loss) | true |
| simdjson (ondemand) | 1460.73 | 0.070807 | 581.805ms | 8051 | 80 | 1108.16 | 5256.3 | 0.129059 | 1.68538 | 4(Loss) | true |

----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18823.7 | 0.0500907 | 50.2404ms | 9255 | 320 | 17.6526 | 468.891 | 0.30365 | 0.124106 | 1(Win) | true |
| Glaze | 3884.58 | 0.108406 | 230.496ms | 9255 | 40 | 242.676 | 2272.12 | 0.141005 | 0.629484 | 2(Loss) | true |

----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 19526.3 | 0.0507501 | 47.8845ms | 9255 | 320 | 16.8398 | 452.019 | 0.132914 | 0.119317 | 1(Win) | true |
| Glaze | 4249.38 | 0.178849 | 221.256ms | 9255 | 30 | 413.995 | 2077.07 | 0.338153 | 0.575235 | 2(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 7239.48 | 0.234171 | 40.7951ms | 2889 | 80 | 63.5386 | 380.575 | 0.39911 | 0.318004 | 1(Win) | true |
| Jsonifier | 7187.54 | 0.257575 | 39.8266ms | 2889 | 40 | 38.9942 | 383.325 | 0.01522 | 0.319903 | 2(Loss) | true |
| simdjson (ondemand) | 6313.3 | 0.0901615 | 46.9865ms | 2889 | 160 | 24.771 | 436.406 | 0.0845684 | 0.366619 | 3(Loss) | true |
| Glaze | 3193.84 | 0.0680561 | 89.191ms | 2889 | 160 | 55.1472 | 862.65 | 0.0434518 | 0.751103 | 4(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8016.92 | 0.0857097 | 37.6762ms | 2889 | 320 | 27.7645 | 343.669 | 0.0617946 | 0.286052 | 1(Win) | true |
| Jsonifier (two-stage) | 7786.84 | 0.0428445 | 37.6383ms | 2889 | 1280 | 29.4152 | 353.823 | 0.197344 | 0.294603 | 2(Loss) | true |
| simdjson (ondemand) | 6569.69 | 0.176909 | 44.5357ms | 2889 | 80 | 44.0348 | 419.375 | 0.173176 | 0.351536 | 3(Loss) | true |
| Glaze | 3302.61 | 0.0704244 | 86.9853ms | 2889 | 160 | 55.2263 | 834.237 | 0.0584708 | 0.725675 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8407.25 | 0.0688103 | 46.7475ms | 3808 | 320 | 28.2711 | 431.959 | 0.0122971 | 0.275263 | 1(Win) | true |
| Jsonifier | 8295.36 | 0.0775484 | 46.5686ms | 3808 | 640 | 73.7647 | 437.786 | 0.282397 | 0.280181 | 2(Loss) | true |
| simdjson (ondemand) | 7775.44 | 0.0578483 | 49.6397ms | 3808 | 320 | 23.3601 | 467.059 | 0.160166 | 0.301215 | 3(Loss) | true |
| Glaze | 3760.09 | 0.0754215 | 100.608ms | 3808 | 80 | 42.45 | 965.825 | 0.119211 | 0.64007 | 4(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8919.27 | 0.143194 | 43.3323ms | 3808 | 160 | 54.3885 | 407.163 | 0.298682 | 0.259431 | 1(Win) | true |
| Jsonifier | 8834.85 | 0.0918217 | 44.4534ms | 3808 | 320 | 45.5865 | 411.053 | 0.104045 | 0.261448 | 2(Loss) | true |
| simdjson (ondemand) | 7912.83 | 0.244474 | 49.0447ms | 3808 | 40 | 50.3564 | 458.95 | 0.0181541 | 0.294078 | 3(Loss) | true |
| Glaze | 3830.22 | 0.077 | 97.8501ms | 3808 | 320 | 170.56 | 948.141 | 0.0504531 | 0.627502 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2562.71 | 0.138757 | 110.108ms | 2889 | 40 | 89.0154 | 1075.1 | 0.0217081 | 0.940222 | 1(Win) | true |
| Glaze | 2154.27 | 0.119139 | 138.312ms | 2889 | 30 | 69.6506 | 1278.93 | 0.0234515 | 1.12463 | 2(Loss) | true |
| Jsonifier (two-stage) | 2068.16 | 0.0861594 | 141.423ms | 2889 | 160 | 210.791 | 1332.18 | 0.134467 | 1.17213 | 3(Loss) | true |
| simdjson (ondemand) | 1030.84 | 0.0586818 | 272.822ms | 2889 | 40 | 98.3974 | 2672.75 | 0.251913 | 2.37834 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2914.29 | 0.226635 | 107.224ms | 2889 | 40 | 183.631 | 945.4 | 0.0952885 | 0.826125 | 1(Win) | true |
| Glaze | 2309.95 | 0.0780526 | 130.918ms | 2889 | 80 | 69.3353 | 1192.74 | 0.166912 | 1.04762 | 2(Loss) | true |
| Jsonifier (two-stage) | 2190.29 | 0.158499 | 136.203ms | 2889 | 160 | 636.015 | 1257.9 | 0.108433 | 1.10663 | 3(Loss) | true |
| simdjson (ondemand) | 1094.61 | 0.0746673 | 268.811ms | 2889 | 30 | 105.964 | 2517.03 | 0.0926159 | 2.23696 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11896.1 | 0.165971 | 26.3141ms | 2963 | 320 | 49.7355 | 237.534 | 0.179913 | 0.186001 | 1(Win) | true |
| Glaze | 5299.21 | 0.0847121 | 56.4546ms | 2963 | 160 | 32.6476 | 533.237 | 0.0164119 | 0.444792 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15143.9 | 0.565464 | 20.9499ms | 2963 | 4890 | 5443.83 | 186.592 | 0.220779 | 0.141052 | 1(Win) | true |
| Glaze | 5869.83 | 0.134217 | 51.8153ms | 2963 | 30 | 12.5241 | 481.4 | 0.138293 | 0.40036 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3037.15 | 0.121562 | 119.202ms | 3808 | 40 | 84.5122 | 1195.72 | 0.0522969 | 0.797466 | 1(Win) | true |
| Jsonifier (two-stage) | 2415.47 | 0.183974 | 153.996ms | 3808 | 4890 | 37412.3 | 1503.47 | 0.113017 | 1.00696 | 2(Loss) | true |
| Glaze | 2323.36 | 0.0665252 | 161.819ms | 3808 | 40 | 43.2506 | 1563.08 | 0.158593 | 1.0477 | 3(Loss) | true |
| simdjson (ondemand) | 1351.94 | 0.032566 | 277.342ms | 3808 | 160 | 122.441 | 2686.21 | 0.590039 | 1.8137 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3495.57 | 0.0864188 | 112.707ms | 3808 | 80 | 64.4859 | 1038.91 | 0.131319 | 0.69075 | 1(Win) | true |
| Jsonifier (two-stage) | 2484.92 | 0.242266 | 153.347ms | 3808 | 40 | 501.433 | 1461.45 | 0.521598 | 0.979543 | 2(Loss) | true |
| Glaze | 2410.87 | 0.0393452 | 155.103ms | 3808 | 160 | 56.2018 | 1506.34 | 0.265253 | 1.00865 | 3(Loss) | true |
| simdjson (ondemand) | 1385.5 | 0.0428927 | 288.026ms | 3808 | 160 | 202.242 | 2621.15 | 0.306144 | 1.76815 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10350 | 0.187806 | 41.8358ms | 4300 | 80 | 44.296 | 396.212 | 0.0283858 | 0.223093 | 1(Win) | true |
| Glaze | 4061 | 0.137236 | 104.52ms | 4300 | 30 | 57.6138 | 1009.8 | 0.135157 | 0.593543 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12868.9 | 0.156031 | 36.1842ms | 4300 | 320 | 79.1093 | 318.659 | 0.473938 | 0.176879 | 1(Win) | true |
| Glaze | 4697.1 | 0.0443893 | 90.0657ms | 4300 | 320 | 48.0602 | 873.05 | 0.092434 | 0.511278 | 2(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26772.3 | 0.205421 | 1750.37ms | 466906 | 30 | 35018.7 | 16632 | 0.347713 | 0.0923301 | 1(Win) | true |
| simdjson (ondemand) | 19488.2 | 0.136348 | 2214.91ms | 466906 | 1280 | 1.24229e+06 | 22848.5 | 0.0518366 | 0.126882 | 2(Loss) | true |
| Glaze | 2669.28 | 0.165539 | 8397.93ms | 466906 | 1280 | 9.76068e+07 | 166815 | 0.126003 | 0.927349 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25398.3 | 0.240136 | 1745.88ms | 466906 | 640 | 1.13434e+06 | 17531.8 | 0.080521 | 0.0973285 | 1(Win) | true |
| simdjson (ondemand) | 23359.4 | 0.161572 | 1856.18ms | 466906 | 1280 | 1.21417e+06 | 19062 | 0.00460279 | 0.105835 | 2(Loss) | true |
| Glaze | 2702.14 | 0.315673 | 8470.84ms | 466906 | 30 | 8.1178e+06 | 164786 | 0.172317 | 0.916084 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5645.94 | 0.380467 | 5930.48ms | 699405 | 30 | 6.06095e+06 | 118139 | 0.117401 | 0.438402 | 1(Win) | true |
| Glaze | 3953.72 | 0.122675 | 8906.95ms | 699405 | 320 | 1.37059e+07 | 168703 | 0.177876 | 0.626059 | 2(Loss) | true |
| simdjson (ondemand) | 2521.95 | 0.158451 | 7589.4ms | 767297 | 40 | 8.4548e+06 | 290152 | 0.127987 | 0.98157 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 5621.81 | 0.383539 | 5875.01ms | 699405 | 40 | 8.28293e+06 | 118646 | 0.474256 | 0.440295 | 1(Win) | true |
| Glaze | 3928.83 | 0.244625 | 8917.3ms | 699405 | 40 | 6.89908e+06 | 169772 | 0.457835 | 0.630081 | 2(Loss) | true |
| simdjson (ondemand) | 2518.68 | 0.170277 | 7655.35ms | 767297 | 40 | 9.78938e+06 | 290530 | 0.0894375 | 0.982877 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4050.01 | 0.108264 | 7739.09ms | 631514 | 320 | 8.29408e+06 | 148705 | 0.473741 | 0.611196 | 1(Win) | true |
| Glaze | 2515.13 | 0.104137 | 6137.91ms | 631514 | 320 | 1.98978e+07 | 239454 | 0.365184 | 0.984212 | 2(Loss) | true |
