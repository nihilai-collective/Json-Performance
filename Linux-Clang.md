# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the Clang 24.0.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55c](https://github.com/stephenberry/glaze/commit/5f35c55c)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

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
*Generated with BenchmarkSuite commit: [55f39cf](https://github.com/nihilai-collective/benchmarksuite/commit/55f39cf)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3038.35 | 149947 | 0.13022 | 0.274372 | 1.22007e+07 | 0.814586 | 320 | 7731.29ms | 477723 |
| Glaze | 2(Loss) | true | 1357.87 | 335520 | 0.306513 | 0.232095 | 3.38443e+08 | 1.82312 | 320 | 8551.71ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 492.024 | 925955 | 0.138324 | 0.403666 | 4.92148e+07 | 5.03162 | 30 | 5880.31ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3209.37 | 141957 | 0.251275 | 0.588779 | 1.01789e+07 | 0.771064 | 80 | 7466.1ms | 477723 |
| Glaze | 2(Loss) | true | 22.6311 | 2.01313e+07 | 0.138509 | 0.0906093 | 2.33248e+10 | 109.396 | 30 | 6162.61ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4879.85 | 93362 | 0.112393 | 0.13736 | 2.81877e+07 | 0.507159 | 2560 | 6521.68ms | 477723 |
| Glaze | 2(Loss) | true | 625.313 | 728582 | 0.160906 | 1.2567 | 5.49746e+07 | 3.95884 | 40 | 5255.44ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 797.835 | 1.70584e+06 | 0.107994 | 1.14563 | 1.35748e+08 | 3.1031 | 40 | 5310.13ms | 1427089 |
| Glaze | 2(Loss) | true | 656.506 | 2.07306e+06 | 0.0842016 | 0.280824 | 2.43756e+08 | 3.77113 | 80 | 6437.04ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 433.739 | 3.13778e+06 | 0.105529 | 0.0634313 | 3.28933e+08 | 5.70798 | 30 | 10002.1ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 424.733 | 3.03316e+06 | 0.0918521 | 2.64776 | 1.2419e+09 | 5.829 | 160 | 9660.7ms | 1350860 |
| Glaze | 2(Loss) | true | 60.0994 | 2.14346e+07 | 0.290479 | 1.51022 | 1.16301e+11 | 41.1943 | 30 | 6516.42ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 792.47 | 1.62565e+06 | 0.220074 | 0.99787 | 3.83985e+08 | 3.12409 | 30 | 5363.41ms | 1350860 |
| Glaze | 2(Loss) | true | 760.451 | 1.69401e+06 | 0.241682 | 0.226706 | 5.02849e+08 | 3.25556 | 30 | 5637.3ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 579.536 | 825503 | 0.185442 | 0.117232 | 9.37378e+07 | 4.27186 | 40 | 5164.47ms | 501648 |
| Glaze | 2(Loss) | true | 472.466 | 1.01258e+06 | 0.165418 | 0.000632054 | 2.24447e+08 | 5.23992 | 80 | 6484.38ms | 501648 |
| simdjson (ondemand) | 3(Loss) | true | 241.883 | 1.97785e+06 | 0.128603 | 0.174736 | 1.03516e+09 | 10.2353 | 160 | 6227.31ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 778.839 | 614259 | 0.0905083 | 0.0702951 | 1.97815e+08 | 3.17863 | 640 | 7924.18ms | 501648 |
| Glaze | 2(Loss) | true | 27.5906 | 1.73396e+07 | 0.100106 | 2.36673 | 9.03895e+09 | 89.7319 | 30 | 5322.78ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1003.28 | 476847 | 0.18342 | 0.131399 | 2.44793e+08 | 2.46753 | 320 | 6539.77ms | 501648 |
| Glaze | 2(Loss) | true | 527.85 | 906335 | 0.228565 | 0.13082 | 3.43311e+08 | 4.69003 | 80 | 6509.71ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1783.5 | 3.27629e+06 | 0.284149 | 0.475425 | 3.46671e+09 | 1.38804 | 40 | 10311.1ms | 6127099 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 1140.03 | 5.12554e+06 | 1.22121 | 0.938785 | 1.5672e+11 | 2.17156 | 40 | 7481.29ms | 6127099 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 1134.54 | 5.15035e+06 | 0.164719 | 0.17386 | 5.75773e+09 | 2.18207 | 80 | 7830.63ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3848.9 | 1.51816e+06 | 0.117218 | 0.281093 | 1.01338e+09 | 0.643198 | 320 | 9580.25ms | 6127099 |
| Glaze | 2(Loss) | true | 1921.86 | 3.04041e+06 | 0.173906 | 0.25066 | 1.11828e+09 | 1.28814 | 40 | 9495.6ms | 6127099 |
| simdjson (ondemand) | 3(Loss) | true | 1486.71 | 3.93033e+06 | 0.450415 | 0.798677 | 9.40165e+09 | 1.6652 | 30 | 6146.48ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1373.56 | 4.2541e+06 | 2.08295 | 0.528453 | 3.14074e+11 | 1.80235 | 40 | 6585.47ms | 6127099 |
| Glaze | 2(Loss) | true | 1095.61 | 5.33334e+06 | 0.527298 | 0.537287 | 2.37264e+10 | 2.25967 | 30 | 8224.78ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4277.83 | 1.36594e+06 | 0.247406 | 0.149859 | 1.82727e+09 | 0.578715 | 160 | 9439.7ms | 6127099 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1836.4 | 3.18191e+06 | 0.407796 | 23.2523 | 5.05109e+09 | 1.34814 | 30 | 5502.94ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 613.95 | 779736 | 0.13272 | 0.666102 | 3.21284e+07 | 4.03219 | 30 | 5015.02ms | 501973 |
| Glaze | 2(Loss) | true | 478.71 | 1.00002e+06 | 0.246911 | 0.618088 | 9.75481e+08 | 5.17141 | 160 | 6342.63ms | 501973 |
| simdjson (ondemand) | 3(Loss) | true | 241.971 | 1.97842e+06 | 0.104099 | 0.0200531 | 3.39326e+08 | 10.2315 | 80 | 6165.27ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 788.372 | 607225 | 0.196329 | 0.0318191 | 5.68494e+07 | 3.14016 | 40 | 7657.48ms | 501973 |
| Glaze | 2(Loss) | true | 198.277 | 2.4144e+06 | 0.222788 | 0.479035 | 2.31468e+09 | 12.4863 | 80 | 7561.56ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1066.99 | 448664 | 0.0799657 | 0.0659538 | 8.23814e+07 | 2.32016 | 640 | 6246.97ms | 501973 |
| Glaze | 2(Loss) | true | 556.35 | 860463 | 0.0717215 | 0.734953 | 1.21875e+08 | 4.44972 | 320 | 6106.53ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1524.88 | 59197 | 0.0866907 | 0.121014 | 6.74195e+06 | 1.62283 | 2560 | 5951.83ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 1453.14 | 62119.2 | 0.24586 | 0.540046 | 3.73203e+06 | 1.70295 | 160 | 6382.5ms | 94653 |
| Glaze | 3(Loss) | true | 1351.35 | 66798.4 | 0.140343 | 0.00478609 | 5.62461e+06 | 1.83132 | 640 | 6770.06ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1264.95 | 71360.9 | 0.112671 | 0.0197823 | 8.27479e+06 | 1.95646 | 1280 | 7205.35ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2315.06 | 38991.7 | 0.176169 | 0.0664042 | 3.01986e+06 | 1.06866 | 640 | 5176.11ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2240.56 | 40288.2 | 0.232214 | 0.574706 | 2.80079e+06 | 1.10418 | 320 | 5402.89ms | 94653 |
| Glaze | 3(Loss) | true | 1818.02 | 49651.9 | 0.105217 | 0.0713315 | 3.49343e+06 | 1.36106 | 1280 | 6360.73ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 1753.22 | 51487.2 | 0.39079 | 0.114687 | 1.61937e+06 | 1.41136 | 40 | 6488.22ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19885.8 | 4539.32 | 0.0434579 | 0.156472 | 155.661 | 0.123746 | 40 | 465.303ms | 94653 |
| Glaze | 2(Loss) | true | 5124.24 | 17615.9 | 0.0911494 | 0.0377252 | 1.26074e+06 | 0.482403 | 4890 | 1778.55ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19609.7 | 4603.23 | 0.043556 | 0.6714 | 120.599 | 0.125531 | 30 | 463.494ms | 94653 |
| Glaze | 2(Loss) | true | 5742.44 | 15719.5 | 0.044237 | 0.175905 | 1450.67 | 0.43038 | 30 | 1610.7ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1919.82 | 61893.8 | 0.0513747 | 0.0438482 | 4.94427e+06 | 1.28901 | 4890 | 6274.02ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 1694.88 | 70108.1 | 0.0516294 | 0.467941 | 6.40677e+06 | 1.46012 | 4890 | 7102.28ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 1660.56 | 71557 | 0.331885 | 0.314337 | 4.51201e+06 | 1.49036 | 80 | 7229.68ms | 124597 |
| Glaze | 4(Loss) | true | 1560.64 | 76138.7 | 0.219688 | 0.506816 | 2.23828e+06 | 1.58583 | 80 | 7773.93ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2722.33 | 43648.2 | 0.0912826 | 0.113906 | 4.06395e+06 | 0.908874 | 2560 | 5780.39ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2358.16 | 50388.8 | 0.198008 | 0.335404 | 3.18556e+06 | 1.04928 | 320 | 6412.37ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 2279.13 | 52136 | 0.0727802 | 0.196856 | 3.68589e+06 | 1.08571 | 2560 | 6686.47ms | 124597 |
| Glaze | 4(Loss) | true | 2049.64 | 57973.7 | 0.0701327 | 0.00882462 | 4.23197e+06 | 1.20735 | 2560 | 7224.76ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17985.2 | 7213.43 | 0.062342 | 0.673452 | 808.917 | 0.137141 | 40 | 717.059ms | 136037 |
| Glaze | 2(Loss) | true | 5856.89 | 22157.2 | 0.0852892 | 0.0304593 | 1.74633e+06 | 0.422173 | 4890 | 2237.1ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18772.8 | 6910.78 | 0.470013 | 0.460104 | 168808 | 0.131363 | 160 | 705.163ms | 136037 |
| Glaze | 2(Loss) | true | 6349.36 | 20438.6 | 0.323685 | 0.2556 | 350138 | 0.389409 | 80 | 2056.51ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2533.03 | 35636.4 | 0.215023 | 0.248442 | 1.87892e+06 | 0.976642 | 320 | 3578.47ms | 94653 |
| Jsonifier | 2(Loss) | true | 2500.81 | 36095.6 | 0.461978 | 0.108268 | 2.22454e+06 | 0.989225 | 80 | 3640.94ms | 94653 |
| Glaze | 3(Loss) | true | 2142.17 | 42138.7 | 0.415254 | 0.0246865 | 918567 | 1.15501 | 30 | 4347.4ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2047.65 | 44083.8 | 0.207477 | 0.381371 | 2.677e+06 | 1.20834 | 320 | 4403.81ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3305.4 | 27309.3 | 0.0809145 | 0.311413 | 2.38772e+06 | 0.74822 | 4890 | 3240.25ms | 94653 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3295.08 | 27394.8 | 0.233192 | 0.0696899 | 1.30591e+06 | 0.750535 | 320 | 3297.87ms | 94653 |
| Glaze | 3(Loss) | true | 2628.31 | 34344.5 | 0.170462 | 0.0593391 | 1.67602e+07 | 0.94122 | 4890 | 3979.12ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2591.38 | 34834 | 0.0585237 | 0.144927 | 2.03226e+06 | 0.954593 | 4890 | 4046.52ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2803.81 | 42379.8 | 0.0559358 | 0.369356 | 2.74794e+06 | 0.882441 | 4890 | 4324.6ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 2710.32 | 43841.7 | 0.092282 | 0.142554 | 4.19034e+06 | 0.912884 | 2560 | 4400.98ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 2668.87 | 44522.6 | 0.171185 | 0.288627 | 1.85885e+06 | 0.927096 | 320 | 4496.59ms | 124597 |
| Glaze | 4(Loss) | true | 2234.97 | 53166.1 | 0.733187 | 0.263959 | 6.07799e+06 | 1.10721 | 40 | 5261.41ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3492.88 | 34019.2 | 0.115114 | 0.011146 | 1.96295e+06 | 0.708241 | 1280 | 3929.43ms | 124597 |
| Jsonifier (two-stage) | 2(Loss) | true | 3401.1 | 34937.2 | 0.197588 | 0.0809517 | 1.21993e+07 | 0.727319 | 2560 | 3977.14ms | 124597 |
| simdjson (ondemand) | 3(Loss) | true | 3276.94 | 36260.9 | 0.10949 | 0.302767 | 4.0352e+06 | 0.754821 | 2560 | 4102.53ms | 124597 |
| Glaze | 4(Loss) | true | 2765.8 | 42962.2 | 0.289604 | 0.0628937 | 1.23843e+06 | 0.894569 | 80 | 4954.9ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 853.524 | 2.51516e+06 | 0.227676 | 0.401549 | 9.83749e+08 | 2.90063 | 30 | 7782.52ms | 2251027 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 850.218 | 2.52494e+06 | 0.16548 | 0.334417 | 6.9832e+08 | 2.91186 | 40 | 7834.78ms | 2251027 |
| Glaze | 3(Loss) | true | 736.454 | 2.91498e+06 | 0.119101 | 0.959071 | 4.82129e+08 | 3.36175 | 40 | 9274.92ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 725.541 | 2.95882e+06 | 0.0795204 | 1.59038 | 8.85756e+08 | 3.41231 | 160 | 9203.06ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1040.45 | 2.06328e+06 | 0.21125 | 0.463358 | 3.03971e+09 | 2.3795 | 160 | 7796.93ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 1016.45 | 2.11199e+06 | 0.127757 | 0.294197 | 5.82434e+08 | 2.43568 | 80 | 7964.53ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 892.201 | 2.40613e+06 | 0.260988 | 0.0624681 | 3.15477e+09 | 2.7749 | 80 | 8891.5ms | 2251027 |
| Glaze | 4(Loss) | true | 845.571 | 2.53881e+06 | 0.175789 | 1.39793 | 7.96715e+08 | 2.92792 | 40 | 9306ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1633.13 | 1.22066e+06 | 0.145427 | 0.318265 | 1.26048e+08 | 1.51595 | 40 | 7765.53ms | 2090326 |
| Glaze | 2(Loss) | true | 970.246 | 2.05453e+06 | 0.105254 | 0.169385 | 1.87053e+08 | 2.55167 | 40 | 6374.43ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1595.67 | 1.24931e+06 | 0.0928279 | 0.317222 | 2.15189e+08 | 1.55153 | 160 | 7793.69ms | 2090326 |
| Glaze | 2(Loss) | true | 1001.14 | 1.99114e+06 | 0.137473 | 0.234734 | 1.19883e+09 | 2.47294 | 160 | 6181.16ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1847.86 | 2.7731e+06 | 0.196365 | 0.405283 | 8.89571e+08 | 1.33979 | 30 | 8489.08ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 1820.18 | 2.81527e+06 | 0.144509 | 0.244085 | 1.32409e+09 | 1.36017 | 80 | 8901.26ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1733.35 | 2.9563e+06 | 0.1251 | 0.352875 | 4.10328e+08 | 1.42832 | 30 | 9358.74ms | 5373214 |
| Glaze | 4(Loss) | true | 1545.13 | 3.31641e+06 | 0.191487 | 0.377463 | 1.61316e+09 | 1.6023 | 40 | 5018.21ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2218.77 | 2.30952e+06 | 0.133318 | 0.556528 | 7.58419e+08 | 1.11582 | 80 | 8473.95ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 2118.3 | 2.41906e+06 | 0.150305 | 1.49261 | 2.11525e+09 | 1.16875 | 160 | 8867.84ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 2099.05 | 2.44125e+06 | 0.105961 | 0.111681 | 5.35311e+08 | 1.17947 | 80 | 9248.33ms | 5373214 |
| Glaze | 4(Loss) | true | 1776.45 | 2.88457e+06 | 0.0918685 | 0.20856 | 5.61804e+08 | 1.39365 | 80 | 5060.35ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4506.86 | 1.40971e+06 | 0.0862164 | 0.0698455 | 2.36352e+08 | 0.549324 | 160 | 8901.96ms | 6661989 |
| Glaze | 2(Loss) | true | 3123.09 | 2.03429e+06 | 0.128541 | 0.0844095 | 1.09403e+09 | 0.792711 | 160 | 6333.35ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4565.25 | 1.39168e+06 | 0.0595918 | 1.13196 | 5.50227e+07 | 0.54229 | 80 | 8770.94ms | 6661989 |
| Glaze | 2(Loss) | true | 3401.19 | 1.86796e+06 | 0.0639292 | 0.0321484 | 2.28168e+08 | 0.72791 | 160 | 5779.33ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 55454.2 | 38712 | 0.124816 | 0.288743 | 1.14168e+07 | 0.0446094 | 4890 | 3853.75ms | 2251027 |
| Glaze | 2(Loss) | true | 18825.2 | 114036 | 0.0913884 | 1.23627 | 2.78039e+07 | 0.131484 | 2560 | 5840.71ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 13962.9 | 153746 | 0.117201 | 0.0823472 | 2.07802e+07 | 0.177269 | 640 | 7739.06ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 9756.4 | 220035 | 0.473543 | 1.74709 | 3.25703e+07 | 0.253726 | 30 | 5928.68ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 57370.5 | 37419 | 0.139946 | 2.27031 | 7.02012e+06 | 0.0431193 | 2560 | 3888.12ms | 2251027 |
| Glaze | 2(Loss) | true | 18963.6 | 113204 | 0.100632 | 0.183489 | 3.32224e+07 | 0.13052 | 2560 | 5867.45ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 14016.9 | 153154 | 0.0680697 | 0.0451029 | 2.78231e+07 | 0.176585 | 2560 | 7838.17ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 9386.11 | 228715 | 0.188737 | 0.717089 | 1.49072e+07 | 0.263733 | 80 | 6020.7ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 57141.5 | 89677.3 | 0.102092 | 0.156939 | 4.09884e+07 | 0.0433128 | 4890 | 9004.35ms | 5373214 |
| Glaze | 2(Loss) | true | 18877.4 | 271451 | 0.264301 | 0.178483 | 1.64714e+08 | 0.131138 | 320 | 6935.67ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 17948 | 285508 | 0.307622 | 0.242507 | 3.08553e+07 | 0.137924 | 40 | 7431.27ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 13572.4 | 377551 | 0.0860432 | 0.0144157 | 3.37703e+07 | 0.182398 | 320 | 9947.34ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 59123.9 | 86670.4 | 0.153187 | 0.543752 | 2.2563e+07 | 0.0418594 | 1280 | 8959.54ms | 5373214 |
| Glaze | 2(Loss) | true | 18798.1 | 272596 | 0.0687373 | 0.192914 | 2.247e+07 | 0.13169 | 640 | 6919.85ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 17933.3 | 285743 | 0.259964 | 0.104123 | 3.53149e+08 | 0.138037 | 640 | 7305.47ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 12999 | 394208 | 0.29984 | 0.411837 | 8.94148e+08 | 0.190444 | 640 | 9985.44ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1967.95 | 242447 | 0.151428 | 0.413296 | 2.15659e+07 | 1.25785 | 160 | 6173.75ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 1729.64 | 275851 | 0.315405 | 0.0566811 | 2.27095e+07 | 1.43116 | 30 | 7105.01ms | 500299 |
| Glaze | 3(Loss) | true | 1427.04 | 334345 | 0.0900227 | 0.394164 | 1.15959e+08 | 1.73472 | 1280 | 8467.85ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1369.46 | 348401 | 0.298741 | 0.0238557 | 3.24989e+07 | 1.80766 | 30 | 8878.87ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2435.48 | 195905 | 0.0721515 | 0.249024 | 2.55736e+07 | 1.01639 | 1280 | 5950.33ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 2073.49 | 230106 | 0.258525 | 0.186395 | 1.41554e+07 | 1.19382 | 40 | 6881.03ms | 500299 |
| Glaze | 3(Loss) | true | 1662.39 | 287010 | 0.12559 | 0.289184 | 4.15774e+07 | 1.48913 | 320 | 8260.13ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1638.31 | 291228 | 0.129369 | 0.135488 | 4.54231e+07 | 1.51102 | 320 | 8466.08ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9351.04 | 51023.5 | 0.339592 | 0.061198 | 9.60738e+06 | 0.264593 | 320 | 5090.23ms | 500299 |
| Glaze | 2(Loss) | true | 3587.59 | 132992 | 0.164846 | 0.457329 | 1.53802e+07 | 0.689901 | 320 | 6769.49ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9367.21 | 50935.4 | 0.187101 | 0.0287188 | 2.32505e+07 | 0.264141 | 2560 | 5090.8ms | 500299 |
| Glaze | 2(Loss) | true | 3914.66 | 121881 | 0.0964287 | 0.157718 | 1.76804e+07 | 0.63228 | 1280 | 6190.11ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3546.06 | 309797 | 0.0896157 | 0.377202 | 4.9329e+07 | 0.698072 | 640 | 8021.91ms | 1151920 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3544.61 | 309923 | 0.297735 | 0.0650261 | 6.81174e+07 | 0.698374 | 80 | 8110.93ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 2908.26 | 377737 | 0.177438 | 0.427293 | 7.18773e+07 | 0.851189 | 160 | 9724.23ms | 1151920 |
| Glaze | 4(Loss) | true | 2283.53 | 481079 | 0.375519 | 0.0181591 | 5.22175e+08 | 1.08412 | 160 | 6200.92ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4238.87 | 259163 | 0.156643 | 0.135692 | 2.63685e+07 | 0.58399 | 160 | 7737.66ms | 1151920 |
| Jsonifier | 2(Loss) | true | 4171.7 | 263335 | 0.112194 | 0.804283 | 2.79324e+07 | 0.593401 | 320 | 7840.51ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 3560.12 | 308573 | 0.200706 | 0.515541 | 3.06848e+07 | 0.69535 | 80 | 9174.1ms | 1151920 |
| Glaze | 4(Loss) | true | 2529.46 | 434304 | 0.233796 | 0.509505 | 3.09302e+07 | 0.97871 | 30 | 6034.29ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13415 | 102339 | 0.27278 | 0.0876106 | 1.24688e+07 | 0.184492 | 160 | 5348.78ms | 1439562 |
| Glaze | 2(Loss) | true | 4795.33 | 286298 | 0.345733 | 0.0853044 | 2.93928e+07 | 0.516178 | 30 | 7486.18ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15485.2 | 88657.2 | 0.0660484 | 0.603667 | 8.77796e+06 | 0.159823 | 2560 | 8838.8ms | 1439562 |
| Glaze | 2(Loss) | true | 5813.79 | 236144 | 0.101163 | 0.923985 | 7.30483e+07 | 0.425792 | 1280 | 6051.79ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8833.84 | 54010.7 | 0.127595 | 0.0478722 | 3.03956e+06 | 0.280119 | 640 | 5504.81ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 7788.06 | 61263.3 | 0.220448 | 0.0410711 | 5.83663e+06 | 0.317717 | 320 | 6524.21ms | 500299 |
| Glaze | 3(Loss) | true | 6919.77 | 68950.6 | 0.072719 | 0.467518 | 6.43593e+06 | 0.357646 | 2560 | 6880.53ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4754.23 | 100358 | 0.0876761 | 0.240003 | 1.98199e+07 | 0.520523 | 2560 | 5106.96ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9089.24 | 52493.1 | 0.156102 | 0.177022 | 4.29734e+06 | 0.272248 | 640 | 5347.82ms | 500299 |
| Jsonifier (two-stage) | 2(Loss) | true | 7600.64 | 62773.9 | 0.29797 | 0.645549 | 5.59787e+06 | 0.325581 | 160 | 6341.02ms | 500299 |
| Glaze | 3(Loss) | true | 7144.57 | 66781.1 | 0.281155 | 0.043819 | 1.41013e+06 | 0.346387 | 40 | 6671.53ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4843.6 | 98505.7 | 0.117552 | 0.0251334 | 1.71631e+07 | 0.510991 | 1280 | 5086.4ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20565.7 | 53417 | 0.0754532 | 0.48131 | 7.94372e+06 | 0.120316 | 4890 | 5390.25ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 12050.2 | 91165.2 | 0.0663666 | 0.273669 | 1.79006e+07 | 0.205351 | 4890 | 9190.56ms | 1151920 |
| Glaze | 3(Loss) | true | 11214.7 | 97956.4 | 0.122701 | 0.0233864 | 9.24575e+06 | 0.22069 | 640 | 5140.31ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 8397.75 | 130816 | 0.111988 | 0.115322 | 2.74709e+07 | 0.294717 | 1280 | 6710.54ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20922.3 | 52506.5 | 0.332372 | 0.0703228 | 2.4365e+06 | 0.118268 | 80 | 5233.85ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 12348.8 | 88960.8 | 0.147155 | 0.0027014 | 1.0968e+07 | 0.200406 | 640 | 9058.94ms | 1151920 |
| Glaze | 3(Loss) | true | 11475.3 | 95732.6 | 0.343245 | 0.092099 | 8.63808e+06 | 0.215685 | 80 | 9774.51ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 8495.44 | 129311 | 0.189686 | 0.142023 | 1.92529e+07 | 0.29135 | 320 | 6691.77ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2241.62 | 23981.6 | 0.101103 | 0.127561 | 2.87469e+06 | 1.10319 | 4890 | 2417.26ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2038.03 | 26377.3 | 0.300635 | 0.0152142 | 2.01229e+06 | 1.21351 | 320 | 2687.66ms | 56369 |
| Glaze | 3(Loss) | true | 1567.34 | 34298.7 | 0.0635274 | 0.250068 | 2.3216e+06 | 1.57835 | 4890 | 3446.33ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1461 | 36795.1 | 0.428898 | 0.535526 | 996204 | 1.69326 | 40 | 3767.34ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3065.52 | 17536.2 | 0.14961 | 0.452171 | 881053 | 0.806373 | 1280 | 2114.06ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2626.61 | 20466.6 | 0.165668 | 0.0613238 | 1.47156e+06 | 0.941253 | 1280 | 2397.08ms | 56369 |
| Glaze | 3(Loss) | true | 2030.6 | 26473.8 | 0.505041 | 0.0387026 | 715062 | 1.21795 | 40 | 3057.19ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1831.27 | 29355.3 | 0.165781 | 0.0032576 | 1.51574e+06 | 1.35064 | 640 | 3368.63ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14870.7 | 3614.99 | 0.227948 | 0.269679 | 173831 | 0.165244 | 2560 | 372.11ms | 56369 |
| Glaze | 2(Loss) | true | 3512.98 | 15302.6 | 0.162588 | 0.478789 | 792344 | 0.703487 | 1280 | 1506.79ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15155.6 | 3547.06 | 0.184283 | 0.0265072 | 208939 | 0.162056 | 4890 | 358.836ms | 56369 |
| Glaze | 2(Loss) | true | 3949.39 | 13611.6 | 0.270388 | 0.153125 | 866915 | 0.625644 | 640 | 1392.91ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2774.4 | 28859.8 | 0.0779065 | 0.0221587 | 2.47197e+06 | 0.891503 | 4890 | 2891.97ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2630.06 | 30443.7 | 0.09679 | 0.174662 | 4.24584e+06 | 0.940481 | 4890 | 3051.51ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2088.55 | 38337 | 0.0737524 | 0.435426 | 3.90928e+06 | 1.18454 | 4890 | 3867.35ms | 83958 |
| Glaze | 4(Loss) | true | 1848.1 | 43324.8 | 0.058664 | 0.0239464 | 3.15883e+06 | 1.33877 | 4890 | 4314.53ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3567.4 | 22444.5 | 0.246317 | 0.438351 | 1.95609e+06 | 0.693152 | 640 | 2585.95ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3313.69 | 24163 | 0.0787908 | 0.409438 | 1.77239e+06 | 0.746233 | 4890 | 2827.21ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 2599.37 | 30803.1 | 0.0822357 | 0.198415 | 3.13774e+06 | 0.95157 | 4890 | 3429.79ms | 83958 |
| Glaze | 4(Loss) | true | 2285.49 | 35033.4 | 0.0886572 | 0.00759935 | 2.46964e+06 | 1.08242 | 2560 | 3865.9ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17545.2 | 5129.52 | 0.257369 | 0.42055 | 223087 | 0.140365 | 1280 | 530.739ms | 94370 |
| Glaze | 2(Loss) | true | 3222.92 | 27924.4 | 0.181508 | 0.0883079 | 1.64414e+06 | 0.767435 | 640 | 2801.56ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17694 | 5086.37 | 0.0724334 | 0.0785798 | 407.206 | 0.139168 | 30 | 513.297ms | 94370 |
| Glaze | 2(Loss) | true | 3519.18 | 25573.6 | 0.315604 | 0.263733 | 2.08459e+06 | 0.702779 | 320 | 2611.09ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2728.9 | 19699.4 | 0.122655 | 0.00508992 | 1.49457e+06 | 0.90598 | 2560 | 1992.51ms | 56369 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2724.46 | 19731.5 | 0.210115 | 0.0469919 | 1.10006e+06 | 0.907408 | 640 | 2008.05ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2294.72 | 23426.6 | 0.234303 | 0.155647 | 1.92822e+06 | 1.07749 | 640 | 2337.54ms | 56369 |
| Glaze | 4(Loss) | true | 1525.07 | 35249.4 | 0.0629739 | 0.560406 | 2.40954e+06 | 1.62214 | 4890 | 3549.86ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3479.99 | 15447.6 | 0.231298 | 0.168513 | 817047 | 0.710079 | 640 | 1855.58ms | 56369 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3471.9 | 15483.6 | 0.190312 | 0.244113 | 1.11144e+06 | 0.711798 | 1280 | 1854.77ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2932.48 | 18331.8 | 0.253608 | 0.155197 | 691651 | 0.842878 | 320 | 2142.9ms | 56369 |
| Glaze | 4(Loss) | true | 1774.28 | 30298.4 | 0.244291 | 0.201491 | 1.75309e+06 | 1.39413 | 320 | 3340.1ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3532.18 | 22668.3 | 0.323057 | 0.0205021 | 3.43224e+06 | 0.700085 | 640 | 2252.07ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3505.28 | 22842.2 | 0.0551645 | 0.0501515 | 6351.22 | 0.705378 | 40 | 2354.71ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 3291.51 | 24325.8 | 0.267639 | 0.258699 | 1.35638e+06 | 0.751273 | 320 | 2467ms | 83958 |
| Glaze | 4(Loss) | true | 1921.96 | 41659.8 | 0.212847 | 0.0549576 | 5.03211e+06 | 1.28732 | 640 | 4190.19ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4469.34 | 17915.1 | 0.0451218 | 0.0750397 | 1960.34 | 0.553157 | 30 | 2173.25ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 4296.74 | 18634.7 | 0.159414 | 0.581212 | 564779 | 0.575294 | 640 | 2172.37ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 4128.25 | 19395.3 | 0.250517 | 0.310556 | 1.51094e+06 | 0.598808 | 640 | 2267.99ms | 83958 |
| Glaze | 4(Loss) | true | 2161.66 | 37040.3 | 0.175357 | 0.285928 | 2.70007e+06 | 1.14448 | 640 | 4020.65ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2052.41 | 24780.8 | 0.198051 | 0.267028 | 1.17787e+07 | 1.20493 | 4890 | 2582.99ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 1794.91 | 28335.9 | 0.12073 | 0.0158241 | 2.99602e+06 | 1.37784 | 2560 | 2866.33ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1523.43 | 33385.4 | 0.141701 | 1.40532 | 2.86462e+06 | 1.6238 | 1280 | 3402.93ms | 53331 |
| Glaze | 4(Loss) | true | 1408.11 | 36119.6 | 0.110972 | 0.263896 | 4.11295e+06 | 1.7569 | 2560 | 3704.24ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2577.22 | 19734.6 | 0.288492 | 0.0877128 | 1.03723e+06 | 0.959299 | 320 | 2538ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 2379.31 | 21376.1 | 0.21873 | 0.233222 | 2.79825e+06 | 1.03916 | 1280 | 2603.66ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1910.94 | 26615.5 | 0.197026 | 0.124601 | 1.75993e+06 | 1.29418 | 640 | 3310.16ms | 53331 |
| Glaze | 4(Loss) | true | 1756.76 | 28951.3 | 0.0945903 | 0.0578142 | 3.66724e+06 | 1.40796 | 4890 | 3485.23ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16170.4 | 3454.9 | 0.120052 | 0.0578553 | 516.093 | 0.151877 | 30 | 350.803ms | 58581 |
| Glaze | 2(Loss) | true | 5570.5 | 10029.1 | 0.13586 | 0.386822 | 907862 | 0.443046 | 4890 | 997.856ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16101.3 | 3469.72 | 0.281855 | 0.248655 | 244840 | 0.152549 | 2560 | 344.56ms | 58581 |
| Glaze | 2(Loss) | true | 6340.14 | 8811.67 | 0.0917107 | 0.418142 | 1959.2 | 0.389252 | 30 | 899.665ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2202.34 | 28191.4 | 0.453218 | 0.529963 | 1.30599e+06 | 1.12313 | 80 | 2944.41ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 2104.38 | 29503.7 | 0.455005 | 0.0905422 | 1.4417e+06 | 1.17529 | 80 | 3006.78ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 1893.49 | 32789.8 | 0.335476 | 0.129533 | 3.87215e+06 | 1.30641 | 320 | 3345.61ms | 65103 |
| Glaze | 4(Loss) | true | 1597.92 | 38854.9 | 0.250099 | 0.121988 | 3.0218e+06 | 1.5483 | 320 | 3859.5ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2837.97 | 21877.2 | 0.116373 | 0.232165 | 3.16955e+06 | 0.871286 | 4890 | 2666.83ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 2727.01 | 22767.4 | 0.0946018 | 0.0410928 | 2.26849e+06 | 0.906652 | 4890 | 2850.83ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 2282.62 | 27199.9 | 0.320956 | 0.0173339 | 4.87761e+06 | 1.08349 | 640 | 3316.39ms | 65103 |
| Glaze | 4(Loss) | true | 1943.26 | 31949.9 | 0.179012 | 0.0461825 | 2.09356e+06 | 1.27293 | 640 | 3686.69ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15864.9 | 4735.51 | 0.0765148 | 0.0609383 | 1050.3 | 0.155131 | 80 | 476.284ms | 78778 |
| Glaze | 2(Loss) | true | 4539.44 | 16550.2 | 0.479162 | 0.474478 | 1.00622e+06 | 0.544456 | 160 | 1657.31ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15977.8 | 4702.05 | 0.173801 | 0.207158 | 326581 | 0.154054 | 4890 | 476.429ms | 78778 |
| Glaze | 2(Loss) | true | 5329.18 | 14097.6 | 0.280029 | 0.300152 | 997416 | 0.463658 | 640 | 1451.1ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12961.2 | 3924.06 | 0.198102 | 0.00897676 | 295501 | 0.189642 | 4890 | 395.597ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 10780.3 | 4717.91 | 0.742054 | 0.0790245 | 196106 | 0.22812 | 160 | 464.675ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 7336.54 | 6932.48 | 0.336564 | 0.164982 | 174206 | 0.336021 | 320 | 708.983ms | 53331 |
| Glaze | 4(Loss) | true | 6803.12 | 7476.04 | 0.236372 | 0.056649 | 24982 | 0.362659 | 80 | 751.866ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13872.5 | 3666.28 | 0.0522105 | 0.056629 | 146.563 | 0.177223 | 40 | 391.248ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 11564.8 | 4397.87 | 0.7569 | 1.2921 | 177289 | 0.212696 | 160 | 471.824ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 8241.53 | 6171.23 | 0.0720861 | 0.0804162 | 593.702 | 0.299044 | 30 | 646.47ms | 53331 |
| Glaze | 4(Loss) | true | 7377.45 | 6894.03 | 0.0624438 | 0.0526748 | 555.964 | 0.33418 | 30 | 711.906ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12637.4 | 4912.95 | 0.213146 | 0.0428102 | 140362 | 0.194826 | 1280 | 494.555ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 11208.8 | 5539.14 | 0.120347 | 0.0724916 | 3555.03 | 0.219707 | 80 | 562.827ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 8499.99 | 7304.37 | 0.0577133 | 0.308068 | 533.137 | 0.290179 | 30 | 753.013ms | 65103 |
| Glaze | 4(Loss) | true | 7124.9 | 8714.1 | 0.110144 | 0.264387 | 2763.68 | 0.346423 | 30 | 954.247ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13577.8 | 4572.68 | 0.0599798 | 0.312296 | 300.892 | 0.18127 | 40 | 488.506ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 11564.9 | 5368.57 | 0.555342 | 0.669344 | 568877 | 0.212916 | 640 | 548.459ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 9205.48 | 6744.57 | 0.0679297 | 0.452384 | 1679.26 | 0.267849 | 80 | 703.623ms | 65103 |
| Glaze | 4(Loss) | true | 7369.29 | 8425.1 | 0.258561 | 0.390701 | 1.21483e+06 | 0.334878 | 2560 | 846.539ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2191.09 | 5141.18 | 0.235502 | 0.0981149 | 187639 | 1.12391 | 1280 | 523.448ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 1928.01 | 5842.7 | 0.162483 | 0.105939 | 440707 | 1.27778 | 4890 | 588.323ms | 11812 |
| Glaze | 3(Loss) | true | 1571.7 | 7167.27 | 0.509482 | 0.021718 | 426693 | 1.56932 | 320 | 719.41ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1273.52 | 8845.38 | 0.0524436 | 0.390762 | 1721.5 | 1.93808 | 80 | 898.534ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2420.45 | 4654.01 | 0.111638 | 0.332741 | 2159.58 | 1.01698 | 80 | 516.685ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2079.94 | 5415.94 | 0.19507 | 0.671695 | 285737 | 1.18405 | 2560 | 606.989ms | 11812 |
| Glaze | 3(Loss) | true | 1753.97 | 6422.47 | 0.320385 | 0.116326 | 270975 | 1.40573 | 640 | 684.853ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1320.85 | 8528.42 | 0.585092 | 0.574744 | 398387 | 1.86747 | 160 | 881.018ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11181.1 | 1007.49 | 0.0610182 | 0.0855358 | 120.934 | 0.215257 | 320 | 106.374ms | 11812 |
| Glaze | 2(Loss) | true | 2856.9 | 3943.02 | 0.198731 | 0.0843226 | 300260 | 0.860558 | 4890 | 397.945ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12021.2 | 937.079 | 0.397453 | 0.251396 | 35511.1 | 0.199972 | 2560 | 96.433ms | 11812 |
| Glaze | 2(Loss) | true | 3231.53 | 3485.9 | 0.266144 | 0.0114735 | 2582.16 | 0.759905 | 30 | 358.929ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3524.16 | 6870.26 | 0.0421517 | 0.238141 | 1341.83 | 0.69973 | 160 | 689.338ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3141.21 | 7707.82 | 0.419235 | 0.220574 | 668280 | 0.785138 | 640 | 770.415ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2515.63 | 9624.57 | 0.0753264 | 0.200817 | 1576.81 | 0.981128 | 30 | 974.97ms | 25388 |
| Glaze | 4(Loss) | true | 2304.8 | 10505 | 0.116359 | 0.14981 | 730638 | 1.07125 | 4890 | 1055.88ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3805.53 | 6362.29 | 0.181457 | 0.627141 | 341203 | 0.647823 | 2560 | 678.383ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3376.2 | 7171.35 | 0.0678382 | 0.315438 | 946.695 | 0.73029 | 40 | 769.879ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2682.95 | 9024.35 | 0.0352633 | 0.665124 | 810.154 | 0.919633 | 80 | 957.478ms | 25388 |
| Glaze | 4(Loss) | true | 2475.97 | 9778.75 | 0.163866 | 0.260146 | 657333 | 0.997066 | 2560 | 1019.65ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16210.3 | 1837.59 | 0.102025 | 0.181633 | 562.381 | 0.150407 | 160 | 186.825ms | 31235 |
| Glaze | 2(Loss) | true | 4901.8 | 6076.96 | 0.156403 | 0.625744 | 441743 | 0.502802 | 4890 | 610.782ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17260 | 1725.84 | 0.283699 | 0.854128 | 117227 | 0.141113 | 4890 | 182.209ms | 31235 |
| Glaze | 2(Loss) | true | 5288.88 | 5632.2 | 0.233991 | 0.606716 | 444625 | 0.465787 | 2560 | 562.976ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3439.46 | 3275.16 | 0.0343626 | 0.212134 | 101.328 | 0.713778 | 80 | 333.784ms | 11812 |
| simdjson (ondemand) | 2(Loss) | true | 2844.89 | 3959.67 | 0.0711052 | 0.0513775 | 237.816 | 0.863658 | 30 | 404.816ms | 11812 |
| Jsonifier | 3(Loss) | true | 2833.67 | 3975.33 | 0.0902022 | 0.200837 | 385.747 | 0.867468 | 30 | 448.792ms | 11812 |
| Glaze | 4(Loss) | true | 2349.53 | 4794.5 | 0.13484 | 0.178997 | 1671.79 | 1.04769 | 40 | 514.3ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3458.34 | 3257.29 | 0.284397 | 0.0357244 | 219685 | 0.708947 | 2560 | 333.666ms | 11812 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2887.62 | 3901.06 | 0.0493193 | 0.309531 | 296.135 | 0.850028 | 80 | 400.724ms | 11812 |
| Jsonifier STATISTICAL TIE | 2(Tie) | true | 2878.92 | 3912.86 | 0.209421 | 0.072076 | 171897 | 0.853771 | 2560 | 404.325ms | 11812 |
| Glaze | 4(Loss) | true | 2384.3 | 4724.58 | 0.156551 | 0.0217168 | 267513 | 1.03236 | 4890 | 486.788ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5733 | 4223.25 | 0.323032 | 0.805096 | 476458 | 0.428552 | 2560 | 419.866ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 5119.66 | 4729.2 | 0.0449018 | 0.155528 | 180.369 | 0.480458 | 40 | 493.713ms | 25388 |
| Jsonifier | 3(Loss) | true | 4461.09 | 5427.35 | 0.0405324 | 0.0576119 | 387.142 | 0.552107 | 80 | 546.393ms | 25388 |
| Glaze | 4(Loss) | true | 3427.81 | 7063.37 | 0.0382214 | 0.0892722 | 218.654 | 0.719429 | 30 | 714.105ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5996.97 | 4037.35 | 0.0353897 | 0.0563806 | 163.319 | 0.409974 | 80 | 420.386ms | 25388 |
| simdjson (ondemand) | 2(Loss) | true | 5204.13 | 4652.43 | 0.119912 | 0.0157648 | 933.702 | 0.47177 | 30 | 483.734ms | 25388 |
| Jsonifier | 3(Loss) | true | 4588.73 | 5276.38 | 0.0413819 | 0.121443 | 381.402 | 0.536575 | 80 | 541.235ms | 25388 |
| Glaze | 4(Loss) | true | 3418.25 | 7083.12 | 0.302004 | 0.038619 | 585711 | 0.721489 | 1280 | 710.247ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2665.44 | 38753.5 | 0.0788798 | 0.231775 | 2.39218e+06 | 0.928187 | 2560 | 3934.72ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2493.73 | 41421.9 | 0.193472 | 0.192482 | 4.11034e+06 | 0.992104 | 640 | 4115.62ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 1640.08 | 62981.8 | 0.129241 | 0.0931244 | 4.24041e+06 | 1.50887 | 640 | 6361.18ms | 108313 |
| Glaze | 4(Loss) | true | 1606.66 | 64292.1 | 0.149379 | 0.0230074 | 2.36122e+07 | 1.5403 | 2560 | 6419.38ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3239.02 | 31890.9 | 0.212741 | 0.22883 | 1.47294e+06 | 0.763723 | 320 | 3431.67ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 2941.82 | 35112.7 | 0.0843779 | 0.381194 | 4.29236e+06 | 0.840824 | 4890 | 3645.78ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 1791.38 | 57662.3 | 0.0815053 | 0.134806 | 1.0801e+07 | 1.3814 | 4890 | 6006.59ms | 108313 |
| Glaze | 4(Loss) | true | 1733.23 | 59597 | 0.0540523 | 0.389324 | 5.07441e+06 | 1.42777 | 4890 | 6143.98ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17357.4 | 5951.08 | 0.501628 | 0.0483865 | 285170 | 0.142003 | 320 | 603.177ms | 108313 |
| Glaze | 2(Loss) | true | 3673.18 | 28121.5 | 0.101084 | 0.131949 | 2.0686e+06 | 0.673374 | 2560 | 2821.72ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17267.3 | 5982.15 | 0.458087 | 0.115288 | 480607 | 0.142743 | 640 | 602.806ms | 108313 |
| Glaze | 2(Loss) | true | 3990.78 | 25883.5 | 0.12706 | 0.414533 | 1.38443e+06 | 0.619739 | 1280 | 2594.85ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3784.03 | 46291.4 | 0.586112 | 0.10229 | 2.20842e+06 | 0.653884 | 30 | 4797.79ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3722.36 | 47058.3 | 0.140119 | 0.00699314 | 5.56517e+06 | 0.664709 | 1280 | 4772.39ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 2622.4 | 66796.8 | 0.27509 | 0.225186 | 5.40232e+06 | 0.943689 | 160 | 6693.09ms | 183677 |
| Glaze | 4(Loss) | true | 2153.52 | 81340.4 | 0.381272 | 0.749117 | 2.88539e+06 | 1.14928 | 30 | 8340.84ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 4208.13 | 41626.1 | 0.26116 | 0.0102089 | 945445 | 0.587927 | 80 | 4373.45ms | 183677 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 4193.69 | 41769.4 | 0.282095 | 0.354331 | 4.4428e+06 | 0.589968 | 320 | 4266.3ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 2820.08 | 62114.7 | 0.416966 | 0.0430035 | 2.01238e+06 | 0.877519 | 30 | 6411.61ms | 183677 |
| Glaze | 4(Loss) | true | 2251.09 | 77814.6 | 0.107092 | 0.71043 | 8.88883e+06 | 1.09943 | 1280 | 7969.84ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19610.3 | 10405.3 | 0.329814 | 0.0908567 | 188438 | 0.125921 | 160 | 1066.07ms | 213963 |
| Glaze | 2(Loss) | true | 3765.62 | 54187.9 | 0.338695 | 0.00625101 | 2.69471e+06 | 0.657097 | 80 | 5423.34ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19641.5 | 10388.8 | 0.0626993 | 0.128991 | 1697.12 | 0.125717 | 40 | 1044.53ms | 213963 |
| Glaze | 2(Loss) | true | 4099.54 | 49774.2 | 0.0601458 | 0.183865 | 4.38256e+06 | 0.603583 | 4890 | 4960.94ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6954.17 | 14853.7 | 0.393555 | 0.127656 | 1.09354e+06 | 0.355341 | 320 | 1507.64ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 6210.46 | 16632.5 | 0.568512 | 0.20041 | 268234 | 0.397946 | 30 | 1568.33ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 5330.2 | 19379.3 | 0.12209 | 0.172318 | 1.43308e+06 | 0.463759 | 2560 | 1902.69ms | 108313 |
| Glaze | 4(Loss) | true | 4300.82 | 24017.6 | 0.140966 | 0.0260229 | 1.46723e+06 | 0.57503 | 1280 | 2471.38ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7849.13 | 13160.1 | 0.270262 | 0.0499866 | 809597 | 0.314768 | 640 | 1337.7ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 7349.09 | 14055.5 | 0.590452 | 0.0383671 | 2.20401e+06 | 0.336231 | 320 | 1432.44ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 5859.22 | 17629.5 | 0.214761 | 0.571374 | 917425 | 0.421757 | 640 | 1783.6ms | 108313 |
| Glaze | 4(Loss) | true | 4479.96 | 23057.2 | 0.146866 | 0.340048 | 2.93559e+06 | 0.55199 | 2560 | 2345.19ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9402.04 | 18630.9 | 0.217209 | 0.447969 | 1.04809e+06 | 0.262824 | 640 | 1893.72ms | 183677 |
| Jsonifier | 2(Loss) | true | 9037.29 | 19382.8 | 0.313384 | 0.204626 | 1.18069e+06 | 0.273579 | 320 | 1955.13ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 7648.54 | 22902.2 | 0.370517 | 0.344194 | 576049 | 0.323287 | 80 | 2324.44ms | 183677 |
| Glaze | 4(Loss) | true | 5160.12 | 33946.5 | 0.115276 | 0.0819377 | 1.96011e+06 | 0.47941 | 1280 | 3395.06ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9814.28 | 17848.3 | 0.0354004 | 0.243425 | 1596.87 | 0.251889 | 40 | 1810.65ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 9685.18 | 18086.2 | 0.0508625 | 0.213151 | 3384.93 | 0.255206 | 40 | 1865.17ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 8172.05 | 21435 | 0.247676 | 0.467506 | 1.80383e+06 | 0.302499 | 640 | 2141.49ms | 183677 |
| Glaze | 4(Loss) | true | 5454.74 | 32113 | 0.410602 | 0.174882 | 695445 | 0.453496 | 40 | 3384.11ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 870.758 | 2.00885e+06 | 0.167212 | 0.080499 | 1.80532e+09 | 2.84321 | 160 | 6251.98ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 759.768 | 2.30232e+06 | 0.159065 | 0.481639 | 5.36464e+08 | 3.2585 | 40 | 7195ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 683.332 | 2.55985e+06 | 0.195773 | 0.971134 | 2.0092e+09 | 3.62296 | 80 | 8122.01ms | 1834197 |
| Glaze | 4(Loss) | true | 616.223 | 2.83863e+06 | 0.462787 | 2.05101 | 6.90302e+09 | 4.01736 | 40 | 8946.98ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 970.909 | 1.80164e+06 | 0.401216 | 0.0126817 | 4.18005e+09 | 2.5499 | 80 | 6343.42ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 870.127 | 2.01031e+06 | 0.198508 | 0.306117 | 2.54802e+09 | 2.84514 | 160 | 7076.21ms | 1834197 |
| simdjson (ondemand) | 3(Loss) | true | 784.315 | 2.23026e+06 | 0.105002 | 1.20509 | 8.77458e+08 | 3.15657 | 160 | 7888.74ms | 1834197 |
| Glaze | 4(Loss) | true | 676.828 | 2.58445e+06 | 0.292209 | 0.339372 | 1.71097e+09 | 3.65773 | 30 | 8715.38ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1945.92 | 942071 | 0.146688 | 0.0626206 | 5.72895e+07 | 1.27225 | 30 | 5994.95ms | 1922245 |
| Glaze | 2(Loss) | true | 637.307 | 2.74379e+06 | 0.128447 | 0.0436481 | 3.72625e+08 | 3.88469 | 30 | 8465.64ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1964.33 | 933240 | 0.186385 | 0.0449274 | 9.68184e+08 | 1.26032 | 320 | 5868.64ms | 1922245 |
| Glaze | 2(Loss) | true | 673.879 | 2.59488e+06 | 0.178558 | 0.563196 | 6.44045e+08 | 3.67389 | 30 | 8235.46ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2583.78 | 2.71356e+06 | 0.167837 | 0.138586 | 8.29689e+08 | 0.958115 | 40 | 8479.05ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2481.23 | 2.82571e+06 | 0.1559 | 0.466833 | 3.10507e+09 | 0.997756 | 160 | 8691.12ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 2431.39 | 2.88364e+06 | 0.487299 | 0.0927454 | 1.57965e+10 | 1.01823 | 80 | 9020.4ms | 7351818 |
| Glaze | 4(Loss) | true | 1995.36 | 3.51377e+06 | 0.12953 | 0.377828 | 6.21453e+08 | 1.24073 | 30 | 5281.09ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2916.24 | 2.4042e+06 | 0.66217 | 0.195059 | 2.02755e+10 | 0.848947 | 80 | 8239.48ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2739.96 | 2.55888e+06 | 0.158717 | 0.392545 | 6.59792e+08 | 0.903559 | 40 | 8823.27ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 2677.56 | 2.61852e+06 | 0.419867 | 0.918282 | 4.835e+09 | 0.924628 | 40 | 8930.9ms | 7351818 |
| Glaze | 4(Loss) | true | 2148.58 | 3.26319e+06 | 0.326775 | 0.0743922 | 3.41118e+09 | 1.15227 | 30 | 5296.13ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7993.74 | 1.19528e+06 | 0.152071 | 0.178076 | 1.32157e+08 | 0.309705 | 40 | 7758.57ms | 10018896 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 3063.46 | 3.09134e+06 | 0.482976 | 4.02785 | 1.78335e+10 | 0.808056 | 80 | 9781.53ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7814.67 | 1.22267e+06 | 0.0642441 | 0.0755507 | 4.93599e+07 | 0.316789 | 80 | 7843.92ms | 10018896 |
| Glaze | 2(Loss) | true | 3865.09 | 2.45019e+06 | 0.148957 | 0.919827 | 2.13128e+09 | 0.640521 | 160 | 7814.41ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 44542.9 | 39270.6 | 0.487136 | 0.225517 | 2.92769e+06 | 0.0555364 | 80 | 3997.79ms | 1834197 |
| Glaze | 2(Loss) | true | 19407.5 | 90131.4 | 0.0832193 | 0.0321674 | 7.20129e+06 | 0.127526 | 1280 | 9157.97ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 7650.75 | 228635 | 0.122702 | 0.182909 | 1.00739e+08 | 0.323544 | 1280 | 5797.05ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 5268.28 | 332030 | 0.0951934 | 0.505948 | 1.27873e+08 | 0.469881 | 1280 | 8535.97ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 44261.7 | 39520.1 | 0.734406 | 0.105627 | 2.52714e+06 | 0.0558921 | 30 | 3951.46ms | 1834197 |
| Glaze | 2(Loss) | true | 19125.6 | 91460.1 | 0.316812 | 0.613875 | 1.34334e+07 | 0.129411 | 160 | 9102.57ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 7949.05 | 220055 | 0.435775 | 0.268211 | 2.75872e+07 | 0.311411 | 30 | 5791.02ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 5249.81 | 333198 | 0.084969 | 0.454554 | 1.02597e+08 | 0.471539 | 1280 | 8572.62ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 39529.6 | 177367 | 0.126099 | 0.0643976 | 1.60073e+07 | 0.0626177 | 320 | 9079.23ms | 7351818 |
| Glaze | 2(Loss) | true | 19816.8 | 353803 | 0.19482 | 0.682644 | 1.90042e+07 | 0.12492 | 40 | 9066.25ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 15700.3 | 446567 | 0.128052 | 0.168971 | 5.23201e+07 | 0.157675 | 160 | 5645.63ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 11454.9 | 612073 | 0.573946 | 0.278541 | 9.87276e+08 | 0.216111 | 80 | 7844.52ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 39363.7 | 178115 | 0.106445 | 0.154478 | 2.30052e+07 | 0.0628829 | 640 | 9055.37ms | 7351818 |
| Glaze | 2(Loss) | true | 19810.2 | 353921 | 0.0853654 | 0.761636 | 1.16838e+08 | 0.124966 | 1280 | 9000.12ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 15611 | 449122 | 0.0660174 | 0.155143 | 5.62635e+07 | 0.158573 | 640 | 5778.56ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 11517.5 | 608748 | 0.297405 | 0.501964 | 1.04887e+09 | 0.214944 | 320 | 7850.49ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1415.34 | 438365 | 0.187865 | 0.30557 | 2.71282e+07 | 1.74911 | 40 | 5521.26ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1383.32 | 448511 | 0.17559 | 0.266877 | 4.96178e+07 | 1.78958 | 80 | 5794.23ms | 650573 |
| Glaze | 3(Loss) | true | 1268.2 | 489223 | 0.182187 | 0.24608 | 6.35532e+07 | 1.95203 | 80 | 6226.83ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1174.92 | 528065 | 0.270068 | 0.139419 | 1.6271e+08 | 2.10702 | 80 | 6786.35ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1543.75 | 401900 | 0.177584 | 0.533231 | 1.63003e+08 | 1.60363 | 320 | 5519.62ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1453.13 | 426964 | 0.174461 | 0.376344 | 1.77554e+08 | 1.70361 | 320 | 5799.52ms | 650573 |
| Glaze | 3(Loss) | true | 1414.95 | 438486 | 0.204453 | 0.311167 | 3.21482e+07 | 1.74963 | 40 | 5954.34ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1307.32 | 474585 | 0.115196 | 0.523123 | 1.91286e+08 | 1.89364 | 640 | 6513.95ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1779.77 | 352462 | 0.0655787 | 0.0961147 | 3.41924e+07 | 1.39097 | 640 | 8908.46ms | 657773 |
| Glaze | 2(Loss) | true | 925.624 | 662168 | 0.09608 | 0.544915 | 6.47624e+07 | 2.67455 | 160 | 8459.08ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1881.07 | 333481 | 0.182211 | 0.622685 | 2.95381e+07 | 1.31606 | 80 | 8995.25ms | 657773 |
| Glaze | 2(Loss) | true | 957.382 | 640203 | 0.125889 | 0.10096 | 1.94865e+07 | 2.58589 | 30 | 8131.21ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2155.49 | 471714 | 0.255138 | 1.0564 | 1.15877e+08 | 1.14849 | 80 | 6013.86ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2000.02 | 508383 | 0.173937 | 0.0559484 | 3.12773e+07 | 1.23779 | 40 | 6519.45ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1841.88 | 552031 | 0.117949 | 0.0529943 | 3.39158e+07 | 1.34405 | 80 | 7036.37ms | 1066167 |
| Glaze | 4(Loss) | true | 1752.04 | 580338 | 0.120795 | 0.211969 | 7.86288e+07 | 1.41298 | 160 | 7508.76ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2315.71 | 439077 | 0.168046 | 0.239372 | 4.35541e+07 | 1.06903 | 80 | 6006.64ms | 1066167 |
| Jsonifier | 2(Loss) | true | 2113.68 | 481046 | 0.106952 | 0.00829381 | 1.69406e+08 | 1.17124 | 640 | 6520.63ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2036.13 | 499368 | 0.204138 | 0.124437 | 4.15671e+07 | 1.21585 | 40 | 6727.43ms | 1066167 |
| Glaze | 4(Loss) | true | 1892.96 | 537135 | 0.10789 | 0.032099 | 1.07467e+08 | 1.30782 | 320 | 7167.08ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3152.64 | 375415 | 0.120436 | 0.122731 | 1.63541e+07 | 0.785247 | 80 | 9614.43ms | 1241040 |
| Glaze | 2(Loss) | true | 1723.76 | 678271 | 0.0715112 | 0.0394638 | 1.50569e+08 | 1.4362 | 640 | 8634.65ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3126.45 | 378560 | 0.0912629 | 1.21087 | 1.52781e+08 | 0.791827 | 1280 | 9615.02ms | 1241040 |
| Glaze | 2(Loss) | true | 1777.6 | 657729 | 0.0563775 | 0.201615 | 8.80006e+07 | 1.39271 | 640 | 8539.48ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3411.91 | 181844 | 0.0960995 | 0.232735 | 1.95442e+07 | 0.725509 | 640 | 9544.61ms | 650573 |
| Glaze | 2(Loss) | true | 2988.58 | 207602 | 0.38697 | 0.306254 | 2.58154e+07 | 0.828249 | 40 | 5329.59ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2866.51 | 216443 | 0.243243 | 0.503724 | 1.10873e+07 | 0.863446 | 40 | 5674.66ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2171.02 | 285780 | 0.108326 | 0.0116898 | 6.1335e+07 | 1.1402 | 640 | 7350.3ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3324.69 | 186614 | 0.0822611 | 0.246423 | 1.5082e+07 | 0.744536 | 640 | 9604.46ms | 650573 |
| Glaze | 2(Loss) | true | 3137.13 | 197772 | 0.142243 | 0.655709 | 2.53243e+07 | 0.789075 | 320 | 5072.41ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2784.55 | 222813 | 0.124061 | 0.0817426 | 2.44515e+07 | 0.88896 | 320 | 5710.7ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2222.34 | 279180 | 0.650199 | 0.0230264 | 1.31802e+08 | 1.11384 | 40 | 7051.48ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4305.6 | 236152 | 0.0678548 | 0.0858911 | 3.28665e+07 | 0.574938 | 1280 | 6058.31ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 4137.44 | 245750 | 0.159807 | 0.0434552 | 2.46775e+07 | 0.598269 | 160 | 6331.27ms | 1066167 |
| Glaze | 3(Loss) | true | 3806.15 | 267141 | 0.0673343 | 0.037271 | 4.14155e+07 | 0.650384 | 1280 | 6868.07ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3423.47 | 297001 | 0.329304 | 1.30671 | 2.86968e+07 | 0.72308 | 30 | 7721.42ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4277.04 | 237729 | 0.0670611 | 0.142551 | 3.25323e+07 | 0.578785 | 1280 | 6160.22ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 4198.8 | 242159 | 0.123933 | 0.112608 | 2.8822e+07 | 0.589539 | 320 | 6225.11ms | 1066167 |
| Glaze | 3(Loss) | true | 3926.52 | 258951 | 0.162002 | 0.251582 | 2.81576e+07 | 0.630462 | 160 | 6596.19ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3643.84 | 279040 | 0.372222 | 0.204058 | 3.23637e+07 | 0.679373 | 30 | 7497.54ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1051.4 | 7.79007e+06 | 0.872585 | 3.63932 | 1.38618e+11 | 2.35468 | 30 | 5607.5ms | 8588350 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1006.91 | 8.13428e+06 | 0.414586 | 4.00308 | 3.41184e+10 | 2.45869 | 30 | 5998.93ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 934.322 | 8.76624e+06 | 1.4621 | 2.03799 | 4.92833e+11 | 2.64972 | 30 | 6381.61ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 901.87 | 9.08168e+06 | 1.39656 | 0.328868 | 4.82586e+11 | 2.74508 | 30 | 6747.05ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 1923.51 | 4.2581e+06 | 0.337046 | 4.03713 | 8.23895e+09 | 1.28703 | 40 | 5301.38ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 1842.1 | 4.44627e+06 | 0.231832 | 0.587221 | 4.25008e+09 | 1.344 | 40 | 5405.52ms | 8588350 |
| Glaze | 3(Loss) | true | 1491.71 | 5.49067e+06 | 0.504166 | 2.29983 | 2.2989e+10 | 1.65964 | 30 | 5715.01ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 1428.97 | 5.73176e+06 | 0.30497 | 1.72209 | 9.16669e+09 | 1.73249 | 30 | 6108.43ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | -(Win) | false | 5851.87 | 1.39967e+06 | 1.79901 | 8.26073 | 2.53618e+10 | 0.423042 | 40 | 7654.54ms | 8588566 |
| Glaze | 2(Loss) | true | 2793.55 | 2.932e+06 | 0.220771 | 1.25586 | 1.676e+09 | 0.88617 | 40 | 9451.03ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8167.61 | 1.00283e+06 | 0.39984 | 1.33475 | 5.14486e+09 | 0.303069 | 320 | 6606.66ms | 8588566 |
| Glaze | 2(Loss) | true | 3772.19 | 2.17134e+06 | 0.654792 | 1.31588 | 8.08576e+09 | 0.656248 | 40 | 6439.37ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1499.23 | 6.60149e+06 | 0.539777 | 2.28964 | 3.8092e+10 | 1.65133 | 30 | 9577.74ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 1353.26 | 7.31355e+06 | 0.847163 | 4.85754 | 1.5355e+11 | 1.82944 | 40 | 5164.93ms | 10377903 |
| simdjson (ondemand) DID NOT CONVERGE | -(Loss) | false | 1199.87 | 8.24849e+06 | 0.752332 | 3.66486 | 1.15529e+11 | 2.06331 | 30 | 6045.18ms | 10377903 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 1116.58 | 8.86379e+06 | 0.506062 | 3.8862 | 6.03627e+10 | 2.21722 | 30 | 6336.6ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2536.59 | 3.90175e+06 | 0.454237 | 0.53072 | 1.25645e+10 | 0.975992 | 40 | 8837.51ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 2197.4 | 4.50402e+06 | 0.838049 | 1.24949 | 1.1398e+11 | 1.12668 | 80 | 10217.1ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 1933.3 | 5.1193e+06 | 0.468515 | 2.1988 | 1.72579e+10 | 1.28056 | 30 | 5445.85ms | 10377903 |
| Glaze | 4(Loss) | true | 1692.55 | 5.84748e+06 | 0.359116 | 2.47292 | 1.32291e+10 | 1.46273 | 30 | 6040.99ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3741.6 | 2.82374e+06 | 0.405493 | 1.1006 | 2.09767e+10 | 0.661664 | 160 | 9015.35ms | 11078530 |
| Glaze | 2(Loss) | true | 3158.77 | 3.34475e+06 | 0.289626 | 0.132974 | 7.50747e+09 | 0.783707 | 80 | 5100.16ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8545.9 | 1.2363e+06 | 0.884943 | 0.830991 | 4.78784e+09 | 0.289674 | 40 | 8481.47ms | 11078530 |
| Glaze | 2(Loss) | true | 4338.87 | 2.43504e+06 | 0.639596 | 0.105982 | 7.27686e+09 | 0.570579 | 30 | 7689.03ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7091.09 | 1.15504e+06 | 0.171985 | 0.676222 | 6.31389e+08 | 0.349129 | 160 | 7465.1ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 6219.14 | 1.31698e+06 | 0.230586 | 0.605451 | 3.68881e+08 | 0.398079 | 40 | 8578.46ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 5341.7 | 1.53331e+06 | 0.422069 | 0.457871 | 1.67528e+09 | 0.463468 | 40 | 10073ms | 8588350 |
| Glaze | 4(Loss) | true | 3959.33 | 2.06865e+06 | 0.249841 | 0.343608 | 4.27388e+09 | 0.625268 | 160 | 6394.29ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7577.47 | 1.0809e+06 | 0.541478 | 0.302136 | 2.74045e+09 | 0.32672 | 80 | 7294.68ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 6665.75 | 1.22874e+06 | 0.203164 | 0.526135 | 4.98546e+08 | 0.371409 | 80 | 8431.4ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 5640.41 | 1.45211e+06 | 0.178984 | 0.0880575 | 2.1616e+09 | 0.43893 | 320 | 9826.13ms | 8588350 |
| Glaze | 4(Loss) | true | 4360.44 | 1.87837e+06 | 0.101644 | 0.405988 | 2.91615e+08 | 0.567777 | 80 | 6358.19ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7074.16 | 1.39906e+06 | 0.23839 | 0.0537404 | 1.77977e+09 | 0.349965 | 160 | 9071.43ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 5650.22 | 1.75164e+06 | 0.698926 | 0.631675 | 5.99529e+09 | 0.438118 | 40 | 5624.64ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 4714.23 | 2.09942e+06 | 0.885671 | 1.46721 | 1.0372e+10 | 0.525074 | 30 | 6829.42ms | 10377903 |
| Glaze | 4(Loss) | true | 4118.17 | 2.40329e+06 | 0.418613 | 1.19435 | 1.61941e+10 | 0.601155 | 160 | 7508.44ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7305.92 | 1.35467e+06 | 0.310135 | 0.284623 | 5.29534e+08 | 0.338863 | 30 | 9230.64ms | 10377903 |
| Jsonifier (two-stage) DID NOT CONVERGE | -(Loss) | false | 6198.8 | 1.59662e+06 | 0.376673 | 3.18684 | 5.78699e+09 | 0.399392 | 160 | 5586.65ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5392.91 | 1.83521e+06 | 0.823912 | 1.11274 | 1.82904e+10 | 0.459077 | 80 | 6021.81ms | 10377903 |
| Glaze | 4(Loss) | true | 4397.62 | 2.25056e+06 | 0.336924 | 0.674378 | 9.19956e+09 | 0.562976 | 160 | 7286.99ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1904.07 | 233855 | 0.13769 | 0.0992916 | 1.32712e+08 | 1.3 | 1280 | 6090.87ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 1782.43 | 249815 | 0.225307 | 0.0293216 | 1.01376e+08 | 1.38871 | 320 | 6427.68ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 1698.7 | 262128 | 0.140556 | 0.0698052 | 8.68768e+07 | 1.45719 | 640 | 6709.58ms | 466906 |
| Glaze | 4(Loss) | true | 1618.01 | 275201 | 0.214482 | 0.0561383 | 1.11488e+08 | 1.52987 | 320 | 7103.93ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2432.03 | 183088 | 0.180358 | 0.0217079 | 6.97863e+07 | 1.01781 | 640 | 5491.83ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 2230.59 | 199623 | 0.123782 | 0.223517 | 7.81521e+07 | 1.10975 | 1280 | 5915.93ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 2107.68 | 211263 | 0.147241 | 0.0205341 | 1.23855e+08 | 1.17444 | 1280 | 6302.19ms | 466906 |
| Glaze | 4(Loss) | true | 1969.72 | 226060 | 0.228276 | 0.249875 | 8.52157e+07 | 1.25676 | 320 | 6619.43ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16819.5 | 26986.8 | 0.18677 | 0.0798947 | 1.2423e+07 | 0.147027 | 4890 | 2722.1ms | 475954 |
| Glaze | 2(Loss) | true | 5480.1 | 82827.9 | 0.24718 | 0.366146 | 2.68264e+07 | 0.451533 | 640 | 8423.6ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16896.9 | 26863.2 | 0.159824 | 0.147731 | 9.0138e+06 | 0.146309 | 4890 | 2727.51ms | 475954 |
| Glaze | 2(Loss) | true | 6147.36 | 73837.3 | 0.117513 | 0.263689 | 3.68159e+07 | 0.402564 | 4890 | 7479.89ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2408.83 | 250021 | 0.305812 | 0.103563 | 4.67683e+07 | 1.02757 | 80 | 6452.65ms | 631514 |
| Jsonifier | 2(Loss) | true | 2359.52 | 255247 | 0.285792 | 0.463281 | 8.51411e+07 | 1.04908 | 160 | 6424.13ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 2212.8 | 272171 | 0.0944794 | 0.00833047 | 4.23193e+07 | 1.11865 | 640 | 7039.55ms | 631514 |
| Glaze | 4(Loss) | true | 1811.01 | 332555 | 0.207939 | 0.0622282 | 1.5302e+08 | 1.36688 | 320 | 8513.49ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3044.71 | 197805 | 0.148437 | 0.101711 | 5.51746e+07 | 0.813032 | 640 | 5997.46ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 3007.59 | 200246 | 0.135407 | 0.114363 | 9.41062e+07 | 0.822999 | 1280 | 5941.66ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 2782.08 | 216478 | 0.0927756 | 0.105577 | 2.58151e+07 | 0.889756 | 640 | 6379.87ms | 631514 |
| Glaze | 4(Loss) | true | 2222.75 | 270952 | 0.2498 | 0.00425371 | 3.66486e+07 | 1.1137 | 80 | 7869.71ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8665.11 | 78842.5 | 0.0998725 | 0.126257 | 3.03194e+07 | 0.285563 | 4890 | 7836.75ms | 716365 |
| Glaze | 2(Loss) | true | 4594.93 | 148681 | 0.23717 | 0.445529 | 1.98954e+07 | 0.538631 | 160 | 7666.26ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8693.92 | 78581.2 | 0.124146 | 0.205299 | 4.65385e+07 | 0.284622 | 4890 | 7832.68ms | 716365 |
| Glaze | 2(Loss) | true | 5312.1 | 128608 | 0.129195 | 0.0347617 | 1.76689e+07 | 0.46595 | 640 | 6643.36ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13468.8 | 33059.9 | 0.0924364 | 0.295205 | 2.39073e+06 | 0.183664 | 2560 | 3421.52ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 11841 | 37604.5 | 0.742374 | 0.479974 | 6.23469e+06 | 0.208837 | 80 | 3861.96ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 8093.27 | 55018.1 | 0.259529 | 0.250293 | 1.63107e+06 | 0.305726 | 80 | 5661.45ms | 466906 |
| Glaze | 4(Loss) | true | 3535.37 | 125949 | 0.100225 | 0.258007 | 4.07927e+07 | 0.700121 | 2560 | 6481.96ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13661.4 | 32593.8 | 0.0943151 | 0.532451 | 2.4192e+06 | 0.181074 | 2560 | 3324.77ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 11993 | 37127.9 | 0.409357 | 0.565993 | 1.84797e+06 | 0.206261 | 80 | 3813.78ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 8453.78 | 52671.8 | 0.0881989 | 0.00486972 | 5.52488e+06 | 0.292686 | 2560 | 5463.52ms | 466906 |
| Glaze | 4(Loss) | true | 3637.6 | 122410 | 0.24909 | 0.0442274 | 7.43759e+06 | 0.680463 | 80 | 6387.37ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14906.7 | 40401.8 | 0.192074 | 0.235584 | 3.85405e+06 | 0.165973 | 640 | 4045ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 12814.5 | 46998.1 | 0.08101 | 1.22394 | 7.08839e+06 | 0.193021 | 4890 | 4836.85ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 9672.75 | 62263.4 | 0.40821 | 0.217451 | 5.16801e+06 | 0.255788 | 80 | 6428.93ms | 631514 |
| Glaze | 4(Loss) | true | 4353.57 | 138337 | 0.252894 | 0.13401 | 9.79132e+06 | 0.568571 | 80 | 7339.54ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16070.7 | 37475.7 | 0.483438 | 0.259361 | 1.31293e+06 | 0.153939 | 40 | 3955.98ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 12207 | 49337 | 0.84749 | 0.00121611 | 5.24488e+06 | 0.202688 | 30 | 4692.57ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 9670.62 | 62277.2 | 0.124135 | 0.632648 | 7.64991e+06 | 0.255893 | 1280 | 6330.88ms | 631514 |
| Glaze | 4(Loss) | true | 4385.18 | 137340 | 0.13426 | 0.576721 | 1.08801e+07 | 0.564476 | 320 | 7315.51ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1189.73 | 427214 | 0.823242 | 0.193313 | 3.71079e+08 | 2.08064 | 30 | 5479.82ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 1037.74 | 489787 | 0.148437 | 0.912598 | 3.38284e+08 | 2.3855 | 640 | 6303.66ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 923.411 | 550426 | 0.160101 | 0.76549 | 6.21265e+07 | 2.68089 | 80 | 7189.29ms | 532959 |
| Glaze | 4(Loss) | true | 878.745 | 578403 | 0.0649175 | 0.957295 | 9.02329e+07 | 2.81717 | 640 | 7430.81ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1707.01 | 297755 | 0.115137 | 0.698283 | 3.76095e+07 | 1.4502 | 320 | 5292.01ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 1454.27 | 349501 | 0.104211 | 0.0975088 | 8.48989e+07 | 1.70227 | 640 | 6052.65ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 1319.01 | 385342 | 0.269278 | 0.519915 | 4.30682e+07 | 1.87685 | 40 | 6599.16ms | 532959 |
| Glaze | 4(Loss) | true | 1169.6 | 434566 | 0.10277 | 0.196029 | 3.19128e+07 | 2.11659 | 160 | 7324.12ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11953.7 | 45135.9 | 0.0889242 | 0.276743 | 7.87759e+06 | 0.206912 | 4890 | 4565.99ms | 565748 |
| Glaze | 2(Loss) | true | 3834.69 | 140699 | 0.382275 | 0.702036 | 4.62866e+07 | 0.645422 | 160 | 7265.78ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12009.8 | 44925 | 0.229493 | 0.240342 | 2.72116e+07 | 0.205976 | 2560 | 4506.51ms | 565748 |
| Glaze | 2(Loss) | true | 4618.36 | 116825 | 0.30321 | 0.0170931 | 4.0152e+07 | 0.535851 | 320 | 6046.2ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1395.48 | 481653 | 0.424483 | 0.83313 | 1.67205e+08 | 1.7739 | 40 | 6177.49ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1235.2 | 544150 | 0.244545 | 0.417898 | 5.31221e+07 | 2.00418 | 30 | 7205.07ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 1226.13 | 548176 | 0.156756 | 0.0962318 | 2.36288e+08 | 2.01899 | 320 | 6906.05ms | 704785 |
| Glaze | 4(Loss) | true | 1015.14 | 662111 | 0.192716 | 0.0235127 | 2.60505e+08 | 2.43865 | 160 | 8330.09ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1998.41 | 336335 | 0.224443 | 0.297934 | 4.55876e+07 | 1.23875 | 80 | 5921.25ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1740.41 | 386194 | 0.126763 | 0.173837 | 3.83455e+07 | 1.42241 | 160 | 6500.88ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 1703.53 | 394553 | 0.0876365 | 0.862158 | 3.82588e+07 | 1.45319 | 320 | 6731.78ms | 704785 |
| Glaze | 4(Loss) | true | 1380.92 | 486731 | 0.380445 | 1.92647 | 1.02868e+08 | 1.79267 | 30 | 7994.2ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5335.02 | 147412 | 0.149513 | 0.819032 | 1.55442e+07 | 0.463937 | 320 | 7296.22ms | 824646 |
| Glaze | 2(Loss) | true | 3808.02 | 206523 | 0.310602 | 0.471691 | 1.23442e+07 | 0.650016 | 30 | 5280.01ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5456.99 | 144117 | 0.189416 | 0.623295 | 4.76919e+07 | 0.453574 | 640 | 7269.44ms | 824646 |
| Glaze | 2(Loss) | true | 4446.04 | 176886 | 0.228305 | 0.234606 | 1.30469e+07 | 0.556753 | 80 | 9215.2ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5036.17 | 100924 | 0.60621 | 0.218852 | 1.49724e+07 | 0.491374 | 40 | 5233.8ms | 532959 |
| Jsonifier | 2(Loss) | true | 4530.52 | 112188 | 0.131607 | 0.351033 | 6.97589e+06 | 0.546334 | 320 | 5896.92ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 4138.39 | 122818 | 0.396739 | 0.09632 | 1.51955e+08 | 0.598007 | 640 | 6204.56ms | 532959 |
| Glaze | 4(Loss) | true | 3039.78 | 167206 | 0.0907951 | 0.240853 | 1.47506e+07 | 0.814332 | 640 | 8747.15ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6412.29 | 79264.8 | 0.135834 | 0.316659 | 1.48384e+07 | 0.385904 | 1280 | 9476.78ms | 532959 |
| Jsonifier | 2(Loss) | true | 5279.47 | 96272.7 | 0.126575 | 1.28799 | 9.50349e+06 | 0.468809 | 640 | 5682.34ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 4973.6 | 102193 | 0.55565 | 0.507393 | 1.28976e+07 | 0.497617 | 40 | 5987.67ms | 532959 |
| Glaze | 4(Loss) | true | 3381.87 | 150292 | 0.349422 | 0.0759053 | 8.27365e+06 | 0.731955 | 30 | 8331.36ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5621.92 | 119556 | 0.0892742 | 0.0191662 | 1.45816e+07 | 0.440208 | 1280 | 6128.85ms | 704785 |
| Jsonifier | 2(Loss) | true | 5178.29 | 129799 | 0.102278 | 0.162215 | 1.12793e+07 | 0.47795 | 640 | 6714.18ms | 704785 |
| simdjson (ondemand) | 3(Loss) | true | 5104.76 | 131668 | 0.421664 | 0.0434426 | 1.23298e+07 | 0.484837 | 40 | 6878.3ms | 704785 |
| Glaze | 4(Loss) | true | 3249.27 | 206857 | 0.107286 | 0.00344278 | 1.57608e+07 | 0.761792 | 320 | 5292.16ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6805.22 | 98767.6 | 0.281081 | 0.523192 | 6.1657e+06 | 0.363689 | 80 | 5815.75ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 6529.44 | 102939 | 0.273002 | 0.463011 | 6.31808e+06 | 0.379078 | 80 | 6229.48ms | 704785 |
| Jsonifier | 3(Loss) | true | 5808.1 | 115724 | 0.229491 | 0.146842 | 1.12849e+07 | 0.426156 | 160 | 6555.4ms | 704785 |
| Glaze | 4(Loss) | true | 3636.2 | 184845 | 0.0935921 | 0.0467975 | 1.91547e+07 | 0.680738 | 640 | 5015.45ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3282.96 | 764.575 | 0.211305 | 0.00981033 | 104.404 | 0.728771 | 40 | 80.5624ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2791.79 | 899.089 | 0.300317 | 0.0680692 | 35651.2 | 0.858986 | 4890 | 92.5761ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 2090.51 | 1200.7 | 0.179993 | 0.0958693 | 373.656 | 1.15651 | 80 | 121.931ms | 2632 |
| Glaze | 4(Loss) | true | 2027.66 | 1237.91 | 0.657241 | 0.232713 | 42365.2 | 1.19425 | 640 | 125.317ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3601.99 | 696.856 | 0.0811713 | 0.119144 | 51.193 | 0.6606 | 160 | 76.8319ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 3295.92 | 761.569 | 0.0627986 | 0.0820001 | 73.1928 | 0.724235 | 320 | 85.3519ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 2479.88 | 1012.17 | 0.281023 | 0.430792 | 323.635 | 0.971514 | 40 | 111.81ms | 2632 |
| Glaze | 4(Loss) | true | 2404.8 | 1043.78 | 0.0885609 | 0.0470825 | 34.1788 | 1.00336 | 40 | 112.136ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11062.5 | 226.9 | 0.98369 | 0.0440529 | 199.272 | 0.198252 | 40 | 25.4326ms | 2632 |
| Glaze | 2(Loss) | true | 3855.86 | 650.975 | 0.246626 | 0.259193 | 103.102 | 0.616356 | 40 | 68.3931ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13576.7 | 184.881 | 0.1737 | 0.322187 | 33.0015 | 0.156156 | 320 | 21.2376ms | 2632 |
| Glaze | 2(Loss) | true | 4338.64 | 578.539 | 0.0511545 | 0.321167 | 56.0548 | 0.545033 | 640 | 61.0105ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3196.2 | 1005.53 | 0.154489 | 0.302577 | 72.3954 | 0.753511 | 30 | 115.068ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3050.92 | 1053.41 | 0.18021 | 0.0841791 | 1153.2 | 0.790066 | 320 | 109.535ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 2611.37 | 1230.72 | 0.197188 | 0.317904 | 471.164 | 0.927062 | 80 | 127.063ms | 3370 |
| Glaze | 4(Loss) | true | 2222.91 | 1445.8 | 0.0707691 | 0.0230606 | 31.4069 | 1.09219 | 30 | 151.107ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3649.68 | 880.594 | 0.070297 | 0.0987525 | 61.3119 | 0.657392 | 160 | 99.2842ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3426.86 | 937.85 | 0.0983833 | 0.366536 | 136.216 | 0.702515 | 160 | 101.811ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 3210.11 | 1001.17 | 0.117562 | 0.108505 | 221.655 | 0.748351 | 160 | 111.373ms | 3370 |
| Glaze | 4(Loss) | true | 2627.17 | 1223.33 | 0.0691638 | 0.180194 | 28.6353 | 0.921528 | 40 | 133.759ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13948.9 | 249.069 | 0.115614 | 0.0728241 | 26.5344 | 0.158432 | 320 | 27.9972ms | 3643 |
| Glaze | 2(Loss) | true | 4274.28 | 821.525 | 0.222097 | 0.23983 | 266.328 | 0.560555 | 80 | 85.5953ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14438.7 | 240.619 | 0.745486 | 0.907979 | 15734.3 | 0.152323 | 4890 | 29.5762ms | 3643 |
| Glaze | 2(Loss) | true | 4695.84 | 747.775 | 0.117028 | 0.00334314 | 61.2652 | 0.508216 | 80 | 78.0393ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 4606.06 | 544.95 | 0.0946739 | 0.158021 | 42.5887 | 0.51033 | 160 | 56.5359ms | 2632 |
| Jsonifier | 2(Loss) | true | 4293.9 | 584.567 | 0.224724 | 0.113915 | 51.7713 | 0.549202 | 30 | 61.5741ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 3429.37 | 731.934 | 0.0619674 | 0.0542522 | 65.8295 | 0.690277 | 320 | 75.5458ms | 2632 |
| Glaze | 4(Loss) | true | 2892.2 | 867.875 | 0.0491425 | 0.0792793 | 29.1038 | 0.829075 | 160 | 90.9631ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5073.54 | 494.738 | 0.112088 | 0.354985 | 24.6011 | 0.461156 | 80 | 53.9042ms | 2632 |
| Jsonifier | 2(Loss) | true | 4569.94 | 549.256 | 0.0916207 | 0.0238902 | 40.5188 | 0.513253 | 160 | 59.7175ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 4061.04 | 618.086 | 0.128127 | 0.104296 | 401.381 | 0.578938 | 640 | 66.9032ms | 2632 |
| Glaze | 4(Loss) | true | 3130.84 | 801.725 | 0.435644 | 0.0280724 | 975.898 | 0.763208 | 80 | 83.2429ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5232.84 | 614.175 | 0.100326 | 0.126027 | 30.3741 | 0.451996 | 80 | 65.8781ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 4321.22 | 743.744 | 0.0982157 | 0.19458 | 170.749 | 0.549088 | 320 | 77.4175ms | 3370 |
| Jsonifier | 3(Loss) | true | 4187.47 | 767.5 | 0.189355 | 0.0737783 | 63.3621 | 0.570109 | 30 | 77.7019ms | 3370 |
| Glaze | 4(Loss) | true | 2820.18 | 1139.6 | 0.122522 | 0.0526778 | 155.965 | 0.857311 | 80 | 114.482ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5334.91 | 602.425 | 0.1248 | 0.0787859 | 22.6096 | 0.440534 | 40 | 64.4212ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 4970.28 | 646.62 | 0.287297 | 0.237041 | 16876 | 0.472924 | 4890 | 69.4125ms | 3370 |
| Jsonifier | 3(Loss) | true | 4314.99 | 744.819 | 0.0631478 | 0.0243407 | 35.3946 | 0.552812 | 160 | 78.4542ms | 3370 |
| Glaze | 4(Loss) | true | 3417.45 | 940.433 | 0.228669 | 0.00354434 | 138.737 | 0.703591 | 30 | 100.19ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 954.908 | 4946.6 | 0.0673206 | 0.198731 | 887.154 | 2.57853 | 80 | 509.156ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 933.478 | 5060.16 | 0.0781735 | 0.133464 | 1251.81 | 2.63733 | 80 | 509.824ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 740.894 | 6375.47 | 0.184934 | 0.115032 | 355875 | 3.32607 | 2560 | 647.322ms | 4953 |
| Glaze | 4(Loss) | true | 730.89 | 6462.73 | 0.0987352 | 0.107914 | 1221.51 | 3.37269 | 30 | 652.341ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1147.61 | 4115.98 | 0.03775 | 0.0346332 | 193.139 | 2.14271 | 80 | 503.54ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 1099.43 | 4296.38 | 0.237318 | 0.175245 | 266138 | 2.23732 | 2560 | 521.688ms | 4953 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 837.118 | 5642.63 | 0.33574 | 0.160699 | 229694 | 2.94324 | 640 | 655.264ms | 4953 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 831.513 | 5680.67 | 0.0882738 | 0.0844258 | 754.368 | 2.96133 | 30 | 669.739ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1671.74 | 2641.26 | 0.121979 | 0.387041 | 830.399 | 1.46313 | 80 | 291.231ms | 4630 |
| Glaze | 2(Loss) | true | 981.617 | 4498.2 | 0.19863 | 0.332401 | 204365 | 2.50712 | 2560 | 454.438ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1730.31 | 2551.87 | 0.225572 | 0.10439 | 994.051 | 1.41585 | 30 | 259.105ms | 4630 |
| Glaze | 2(Loss) | true | 1027.78 | 4296.17 | 0.0362851 | 0.0845001 | 72.9023 | 2.39369 | 30 | 438.925ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1970.1 | 5761.46 | 0.129431 | 0.108126 | 271926 | 1.25078 | 4890 | 581.495ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 1937.65 | 5857.93 | 0.29195 | 0.0379683 | 374381 | 1.27121 | 1280 | 588.913ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1699.09 | 6680.43 | 0.0724808 | 0.126399 | 703.357 | 1.45095 | 30 | 675.861ms | 11902 |
| Glaze | 4(Loss) | true | 1480.24 | 7668.1 | 0.0501911 | 0.111051 | 1185 | 1.66669 | 80 | 767.195ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2334.73 | 4861.64 | 0.0375753 | 0.108128 | 266.968 | 1.05456 | 80 | 572.299ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2273.18 | 4993.29 | 0.173863 | 0.146303 | 368551 | 1.08266 | 4890 | 583.858ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1876.48 | 6048.91 | 0.232778 | 0.335246 | 253774 | 1.31295 | 1280 | 705.351ms | 11902 |
| Glaze | 4(Loss) | true | 1704.16 | 6660.55 | 0.0372638 | 0.287685 | 246.408 | 1.44669 | 40 | 763.513ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4735.96 | 2979.25 | 0.0881427 | 0.113692 | 275.833 | 0.5178 | 40 | 300.135ms | 14795 |
| Glaze | 2(Loss) | true | 2982.23 | 4731.22 | 0.30635 | 0.093152 | 134451 | 0.825477 | 640 | 489.74ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4989.67 | 2827.76 | 0.0330153 | 0.0728844 | 69.7277 | 0.491522 | 80 | 290.424ms | 14795 |
| Glaze | 2(Loss) | true | 3468.33 | 4068.13 | 0.179763 | 0.0581419 | 1604.4 | 0.709023 | 30 | 419.42ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26349.3 | 179.267 | 0.311831 | 0.39201 | 9.37471 | 0.0789084 | 30 | 20.9047ms | 4953 |
| Glaze | 2(Loss) | true | 13151.5 | 359.163 | 0.128643 | 0.0992813 | 1043.91 | 0.174351 | 4890 | 38.1009ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 11891.9 | 397.206 | 0.079887 | 0.00786807 | 32.2207 | 0.194244 | 320 | 42.5878ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 7816.81 | 604.281 | 0.252772 | 0.0817755 | 373.298 | 0.299802 | 160 | 63.471ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 28065.2 | 168.306 | 0.187 | 0.256888 | 15.849 | 0.073776 | 160 | 20.2799ms | 4953 |
| Glaze | 2(Loss) | true | 13911.2 | 339.55 | 0.232697 | 0.0833742 | 24.9718 | 0.163901 | 40 | 37.2361ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 12348.5 | 382.519 | 0.0891423 | 0.239609 | 18.6034 | 0.186429 | 160 | 41.3906ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 8034.61 | 587.9 | 0.145285 | 0.0396735 | 21.8862 | 0.294125 | 30 | 63.1772ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 36817.8 | 308.292 | 0.477456 | 0.0471569 | 1386.67 | 0.0612905 | 640 | 32.6164ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 16865.7 | 673 | 0.110369 | 0.448696 | 16.5517 | 0.140682 | 30 | 71.5027ms | 11902 |
| Glaze | 3(Loss) | true | 16203.6 | 700.5 | 0.0477811 | 0.00713827 | 17.9245 | 0.14694 | 160 | 73.523ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 12106.4 | 937.575 | 0.050287 | 0.0493051 | 35.5667 | 0.198048 | 160 | 96.8297ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 37580.4 | 302.036 | 0.525959 | 0.72018 | 12340.4 | 0.0600357 | 4890 | 32.2965ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 17017.4 | 667 | 0.136389 | 0.300752 | 24.8276 | 0.139223 | 30 | 72.2874ms | 11902 |
| Glaze | 3(Loss) | true | 16682.3 | 680.4 | 0.0985543 | 0.141872 | 13.4897 | 0.142424 | 30 | 73.1534ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 12305.2 | 922.428 | 0.0585292 | 0.0321737 | 93.2738 | 0.195177 | 320 | 94.2909ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1908.64 | 1610.41 | 0.388954 | 0.721159 | 50220.4 | 1.27271 | 1280 | 166.247ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1579.04 | 1946.56 | 0.0618536 | 0.0263215 | 231.946 | 1.54473 | 160 | 199.7ms | 3223 |
| Glaze | 3(Loss) | true | 1366.88 | 2248.7 | 0.144268 | 0.401577 | 315.734 | 1.79032 | 30 | 236.937ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 1316 | 2335.64 | 0.0729373 | 0.0433313 | 464.333 | 1.85943 | 160 | 235.08ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2358.94 | 1303 | 0.112517 | 0.10756 | 64.4828 | 1.0285 | 30 | 159.686ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1922.08 | 1599.15 | 0.10826 | 0.0343814 | 239.775 | 1.26659 | 80 | 184.996ms | 3223 |
| Glaze | 3(Loss) | true | 1616.25 | 1901.74 | 0.0788663 | 0.17781 | 359.918 | 1.51147 | 160 | 210.063ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 1572.19 | 1955.04 | 0.0982854 | 0.0875176 | 295.378 | 1.55217 | 80 | 217.75ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9553.79 | 321.725 | 0.20521 | 0.126759 | 17.4353 | 0.238745 | 40 | 34.9838ms | 3223 |
| Glaze | 2(Loss) | true | 3063.75 | 1003.25 | 0.468115 | 0.077036 | 56462.6 | 0.787484 | 2560 | 103.152ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10933.1 | 281.137 | 0.178815 | 0.168118 | 323.487 | 0.205501 | 1280 | 30.7891ms | 3223 |
| Glaze | 2(Loss) | true | 3316.99 | 926.65 | 0.288627 | 0.135077 | 286.131 | 0.725194 | 40 | 97.1109ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2638 | 2110.88 | 0.555484 | 0.10596 | 87993.3 | 0.926199 | 640 | 220.421ms | 5839 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2617.59 | 2127.34 | 0.370956 | 0.473438 | 79712.5 | 0.933106 | 1280 | 216.832ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2309 | 2411.65 | 0.0598787 | 0.13633 | 83.4128 | 1.06031 | 40 | 244.393ms | 5839 |
| Glaze | 4(Loss) | true | 1846.73 | 3015.32 | 0.0727786 | 0.173533 | 192.635 | 1.32926 | 40 | 309.295ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3154.38 | 1765.33 | 0.0495853 | 0.0682835 | 245.192 | 0.773007 | 320 | 198.917ms | 5839 |
| Jsonifier | 2(Loss) | true | 3062.65 | 1818.2 | 0.0892767 | 0.414438 | 105.395 | 0.796254 | 40 | 204.332ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2650.57 | 2100.87 | 0.122789 | 0.0174562 | 199.637 | 0.920843 | 30 | 231.507ms | 5839 |
| Glaze | 4(Loss) | true | 1974.26 | 2820.55 | 0.0601183 | 0.0168379 | 230.023 | 1.24254 | 80 | 309.034ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10376.8 | 637.633 | 0.25999 | 0.151832 | 82.4471 | 0.228462 | 30 | 67.4682ms | 6938 |
| Glaze | 2(Loss) | true | 3946.5 | 1681.89 | 0.298374 | 0.128411 | 2014.68 | 0.617297 | 80 | 180.113ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11464.3 | 577.15 | 0.230927 | 0.397194 | 71.0538 | 0.205726 | 40 | 59.5812ms | 6938 |
| Glaze | 2(Loss) | true | 4346.81 | 1527 | 0.34596 | 0.391389 | 837.241 | 0.559574 | 30 | 160.2ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7404.26 | 415.125 | 0.14433 | 0.066289 | 28.7184 | 0.310774 | 80 | 51.1728ms | 3223 |
| Jsonifier | 2(Loss) | true | 7370.3 | 417.038 | 0.134583 | 0.147085 | 25.2011 | 0.313291 | 80 | 44.9281ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 5235.16 | 587.125 | 0.129683 | 0.0951867 | 23.1891 | 0.449938 | 40 | 61.729ms | 3223 |
| Glaze | 4(Loss) | true | 4506.55 | 682.05 | 0.180254 | 0.143966 | 60.459 | 0.528545 | 40 | 72.3599ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7582.04 | 405.391 | 0.0979206 | 0.0791432 | 201.7 | 0.304692 | 1280 | 43.5786ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 7421.91 | 414.137 | 0.143802 | 0.189793 | 28.3733 | 0.311457 | 80 | 44.763ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 5610.02 | 547.894 | 0.110846 | 0.0353752 | 59.0138 | 0.417519 | 160 | 57.6623ms | 3223 |
| Glaze | 4(Loss) | true | 4698.49 | 654.188 | 0.100393 | 0.282946 | 138.027 | 0.505262 | 320 | 69.2114ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11717.9 | 475.212 | 0.130306 | 0.00263033 | 30.6758 | 0.199187 | 80 | 50.4025ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 10023.7 | 555.533 | 0.206728 | 0.245406 | 39.5678 | 0.232734 | 30 | 59.3963ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 7860.68 | 708.4 | 0.113174 | 0.150801 | 19.2828 | 0.301895 | 30 | 73.3202ms | 5839 |
| Glaze | 4(Loss) | true | 6467.02 | 861.062 | 0.0620594 | 0.146407 | 22.8441 | 0.37129 | 80 | 89.5738ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11872.5 | 469.025 | 0.477923 | 0.0159932 | 401.974 | 0.196247 | 80 | 50.4063ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 10410.1 | 534.912 | 0.348028 | 0.210682 | 16947.3 | 0.224885 | 4890 | 56.7292ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 8279.07 | 672.6 | 0.0705999 | 0.00743329 | 36.078 | 0.287261 | 160 | 70.9611ms | 5839 |
| Glaze | 4(Loss) | true | 6624.44 | 840.6 | 0.139901 | 0.0396699 | 41.4897 | 0.362145 | 30 | 86.6664ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2139.23 | 2165.27 | 0.167573 | 0.1372 | 394.961 | 1.14252 | 30 | 217.474ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 1949.31 | 2376.22 | 0.134291 | 0.268611 | 814.632 | 1.25536 | 80 | 243.109ms | 4857 |
| Glaze | 3(Loss) | true | 1652.14 | 2803.64 | 0.0945594 | 0.0637971 | 1124.53 | 1.484 | 160 | 289.449ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1459.22 | 3174.3 | 0.137754 | 0.151443 | 764.831 | 1.68154 | 40 | 323.091ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2856.08 | 1621.8 | 0.110078 | 0.0390665 | 95.6138 | 0.8522 | 30 | 186.573ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 2507.62 | 1847.17 | 0.127216 | 0.21883 | 165.661 | 0.972473 | 30 | 209.053ms | 4857 |
| Glaze | 3(Loss) | true | 2127.69 | 2177.01 | 0.0446265 | 0.167524 | 302.034 | 1.14972 | 320 | 241.866ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1774.83 | 2609.82 | 0.0513022 | 0.102392 | 143.412 | 1.37989 | 80 | 289.047ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9094.66 | 509.309 | 0.0493768 | 0.0306694 | 80.9503 | 0.258073 | 1280 | 54.0698ms | 4857 |
| Glaze | 2(Loss) | true | 3668.78 | 1262.54 | 0.223624 | 0.107307 | 1275.41 | 0.660716 | 160 | 130.644ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13913.4 | 332.916 | 1.21448 | 0.0764436 | 20924.8 | 0.163754 | 1280 | 35.6526ms | 4857 |
| Glaze | 2(Loss) | true | 4161.91 | 1112.95 | 0.0665539 | 0.235665 | 21.9462 | 0.57973 | 40 | 115.713ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 2487.69 | 2568.88 | 0.219045 | 0.10424 | 1266.52 | 0.984939 | 40 | 264.54ms | 6701 |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 2469.62 | 2587.68 | 0.323211 | 0.195214 | 2798.02 | 0.991919 | 40 | 267.59ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 1922.24 | 3324.55 | 0.24391 | 0.147921 | 5260.35 | 1.27696 | 80 | 337.058ms | 6701 |
| Glaze | 4(Loss) | true | 1807.4 | 3535.78 | 0.491427 | 0.0797455 | 96613.5 | 1.35914 | 320 | 359.995ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3170.63 | 2015.55 | 0.117583 | 0.0405019 | 224.664 | 0.770176 | 40 | 273.611ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 3055.69 | 2091.37 | 0.272462 | 0.151762 | 158774 | 0.799556 | 4890 | 233.303ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 2339.12 | 2732.04 | 0.0686396 | 0.504844 | 281.328 | 1.0475 | 80 | 303.319ms | 6701 |
| Glaze | 4(Loss) | true | 2287.13 | 2794.14 | 0.247156 | 0.74356 | 233211 | 1.07204 | 4890 | 301.66ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12000.4 | 586.172 | 0.072617 | 0.0709553 | 57.9798 | 0.197365 | 320 | 61.569ms | 7376 |
| Glaze | 2(Loss) | true | 3350.23 | 2099.65 | 0.359336 | 0.092288 | 145725 | 0.729334 | 2560 | 214.179ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15669.7 | 448.913 | 0.149285 | 0.114035 | 35.929 | 0.149081 | 80 | 48.2087ms | 7376 |
| Glaze | 2(Loss) | true | 3585.49 | 1961.88 | 0.419865 | 0.508384 | 43425.5 | 0.680844 | 640 | 196.748ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6230.56 | 743.431 | 0.0646851 | 0.0740361 | 74.0015 | 0.383092 | 320 | 90.2384ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 5575.07 | 830.841 | 0.077452 | 0.0710371 | 132.511 | 0.429106 | 320 | 86.1545ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 5050.56 | 917.125 | 0.147522 | 0.114357 | 146.44 | 0.475015 | 80 | 94.5356ms | 4857 |
| Glaze | 4(Loss) | true | 2966.67 | 1561.34 | 0.647429 | 0.0692992 | 16349.4 | 0.820597 | 160 | 163.183ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6696.78 | 691.675 | 0.104591 | 0.202818 | 41.8677 | 0.355096 | 80 | 74.104ms | 4857 |
| Jsonifier (two-stage) | 2(Loss) | true | 6400.45 | 723.698 | 0.0470211 | 0.0602012 | 74.1108 | 0.3726 | 640 | 79.1891ms | 4857 |
| simdjson (ondemand) | 3(Loss) | true | 5423.88 | 854 | 0.209317 | 0.22976 | 95.8621 | 0.442152 | 30 | 89.417ms | 4857 |
| Glaze | 4(Loss) | true | 3062.54 | 1512.47 | 0.1315 | 0.289686 | 1265.83 | 0.79375 | 320 | 157.52ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 6848.39 | 933.15 | 0.107544 | 0.728627 | 40.2846 | 0.350366 | 40 | 96.8345ms | 6701 |
| Jsonifier | 2(Loss) | true | 6797.31 | 940.163 | 0.218364 | 0.0785055 | 337.176 | 0.354231 | 80 | 98.7729ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 6603.02 | 967.825 | 0.111714 | 0.245999 | 187.038 | 0.364636 | 160 | 98.6987ms | 6701 |
| Glaze | 4(Loss) | true | 3019.86 | 2116.18 | 0.643995 | 0.863664 | 237729 | 0.809091 | 1280 | 255.39ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7545.64 | 846.922 | 0.268214 | 0.145536 | 1651.2 | 0.31804 | 320 | 89.6983ms | 6701 |
| Jsonifier | 2(Loss) | true | 7253.15 | 881.075 | 0.169319 | 0.170537 | 178.045 | 0.331089 | 80 | 121.692ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 7144.02 | 894.534 | 0.0761394 | 0.226211 | 148.444 | 0.335879 | 320 | 96.0881ms | 6701 |
| Glaze | 4(Loss) | true | 3360.75 | 1901.53 | 0.0612321 | 0.176737 | 40.6713 | 0.725822 | 30 | 196.797ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2517.82 | 640.5 | 0.601962 | 0.586295 | 594.615 | 0.942076 | 40 | 66.4141ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2174.89 | 741.492 | 0.116589 | 0.031388 | 478.31 | 1.09819 | 640 | 78.013ms | 1691 |
| Glaze | 3(Loss) | true | 2009.47 | 802.533 | 0.133288 | 0.371034 | 34.3264 | 1.19355 | 30 | 85.1291ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 1629.77 | 989.506 | 0.0499808 | 0.336523 | 78.2696 | 1.47762 | 320 | 104.923ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3351.67 | 481.152 | 0.0484868 | 0.304558 | 34.833 | 0.697912 | 640 | 56.5547ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 2828.95 | 570.056 | 0.154981 | 0.149979 | 249.771 | 0.834137 | 320 | 66.9642ms | 1691 |
| Glaze | 3(Loss) | true | 2296.06 | 702.362 | 0.0786897 | 0.00711934 | 48.8741 | 1.03684 | 160 | 78.4524ms | 1691 |
| simdjson (ondemand) | 4(Loss) | true | 2083.19 | 774.133 | 0.178942 | 0.034459 | 57.5678 | 1.14646 | 30 | 88.6054ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13358.1 | 142.5 | 0.47042 | 0.52356 | 35.9494 | 0.151202 | 80 | 17.2913ms | 1996 |
| Glaze | 2(Loss) | true | 4829.77 | 394.125 | 0.244143 | 0.0359317 | 37.0353 | 0.478319 | 40 | 43.0982ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15692.4 | 121.303 | 0.212044 | 0.136725 | 21.1712 | 0.123082 | 320 | 15.3527ms | 1996 |
| Glaze | 2(Loss) | true | 5225 | 364.312 | 0.156605 | 0.00343124 | 26.0403 | 0.440706 | 80 | 39.3372ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2646.34 | 777.688 | 0.0917433 | 0.194866 | 40.7239 | 0.901506 | 80 | 83.2417ms | 2158 |
| Jsonifier | 2(Loss) | true | 2615.61 | 786.825 | 0.5334 | 0.0825423 | 1409.13 | 0.91396 | 80 | 80.6079ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 1959.03 | 1050.53 | 0.0610448 | 0.164822 | 131.604 | 1.23061 | 320 | 109.257ms | 2158 |
| Glaze | 4(Loss) | true | 1911.51 | 1076.65 | 0.152928 | 0.279407 | 108.438 | 1.26231 | 40 | 108.617ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3424.77 | 600.925 | 0.134743 | 0.443174 | 26.225 | 0.690894 | 40 | 70.2612ms | 2158 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3413.55 | 602.9 | 0.202339 | 0.0497843 | 44.6448 | 0.692339 | 30 | 69.5611ms | 2158 |
| Glaze | 3(Loss) | true | 2519.62 | 816.8 | 0.164793 | 0.0897007 | 72.4718 | 0.955341 | 40 | 91.8201ms | 2158 |
| simdjson (ondemand) | 4(Loss) | true | 2408.18 | 854.6 | 0.163531 | 0.0351165 | 58.5931 | 0.993574 | 30 | 94.4982ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12930.7 | 211.375 | 0.156038 | 0.925097 | 17.4057 | 0.16677 | 160 | 24.6291ms | 2866 |
| Glaze | 2(Loss) | true | 4081.84 | 669.608 | 0.0518351 | 0.801379 | 77.1026 | 0.582194 | 640 | 70.0733ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16154.4 | 169.194 | 0.213417 | 0.411721 | 20.8616 | 0.12879 | 160 | 20.5458ms | 2866 |
| Glaze | 2(Loss) | true | 4873.48 | 560.837 | 0.139365 | 0.379679 | 97.747 | 0.48361 | 160 | 61.1411ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7437.63 | 216.825 | 0.286541 | 0.0230548 | 30.8804 | 0.29147 | 80 | 24.715ms | 1691 |
| Jsonifier | 2(Loss) | true | 6378.85 | 252.814 | 0.466708 | 0.354152 | 1781.98 | 0.346526 | 1280 | 26.6663ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 5490.97 | 293.694 | 0.131733 | 0.0361902 | 23.9496 | 0.407329 | 160 | 32.1692ms | 1691 |
| Glaze | 4(Loss) | true | 3913.58 | 412.069 | 0.0718674 | 0.146907 | 28.0642 | 0.590856 | 320 | 44.529ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7308.95 | 220.642 | 0.573983 | 0.0644841 | 1026.49 | 0.297819 | 640 | 24.6367ms | 1691 |
| Jsonifier | 2(Loss) | true | 6884.18 | 234.256 | 0.403387 | 0.106166 | 1142.97 | 0.318555 | 1280 | 34.2577ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 5960.68 | 270.55 | 0.108518 | 0.0971188 | 27.5837 | 0.372313 | 320 | 30.5608ms | 1691 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 4162.38 | 387.438 | 1.34375 | 2.50079 | 2168.35 | 0.553622 | 80 | 46.295ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7554.48 | 272.425 | 0.357752 | 0.00305885 | 37.9942 | 0.296339 | 40 | 30.4774ms | 2158 |
| Jsonifier (two-stage) | 2(Loss) | true | 7358.81 | 279.669 | 0.860249 | 1.81806 | 926.097 | 0.303571 | 160 | 31.4921ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 6574.45 | 313.034 | 0.0851031 | 0.12094 | 22.7104 | 0.343324 | 320 | 34.3265ms | 2158 |
| Glaze | 4(Loss) | true | 4360.46 | 471.975 | 0.353925 | 0.491483 | 111.615 | 0.535797 | 40 | 51.2204ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 7909.98 | 260.181 | 0.230196 | 0.0312185 | 114.788 | 0.278701 | 320 | 29.408ms | 2158 |
| Jsonifier | 2(Loss) | true | 7714.66 | 266.769 | 0.152174 | 0.5252 | 26.3676 | 0.288224 | 160 | 30.9011ms | 2158 |
| simdjson (ondemand) | 3(Loss) | true | 7245.31 | 284.05 | 0.186929 | 0.132194 | 22.5544 | 0.307814 | 80 | 32.105ms | 2158 |
| Glaze | 4(Loss) | true | 5081.59 | 404.997 | 0.0710363 | 0.122536 | 26.4859 | 0.45442 | 320 | 44.1968ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2380.93 | 1758.4 | 0.147876 | 0.16843 | 270.451 | 1.02383 | 40 | 181.492ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2008.55 | 2084.4 | 0.188362 | 0.130961 | 616.605 | 1.21693 | 40 | 213.838ms | 4390 |
| Glaze | 3(Loss) | true | 1631.17 | 2566.65 | 0.462117 | 0.437689 | 5627.26 | 1.50238 | 40 | 265.884ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1308.01 | 3200.78 | 0.0873955 | 0.327553 | 1252.01 | 1.87581 | 160 | 316.581ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2670.68 | 1567.62 | 0.115277 | 0.0637501 | 261.25 | 0.910504 | 80 | 177.031ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2193.47 | 1908.67 | 0.138838 | 0.0466947 | 280.892 | 1.1134 | 40 | 205.602ms | 4390 |
| Glaze | 3(Loss) | true | 1892.69 | 2212 | 0.201827 | 0.0784219 | 597.931 | 1.29248 | 30 | 241.886ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1495.35 | 2799.78 | 0.104591 | 0.0205416 | 342.999 | 1.6395 | 40 | 297.708ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10837.1 | 386.325 | 0.142134 | 0.071133 | 24.1209 | 0.213183 | 80 | 41.7969ms | 4390 |
| Glaze | 2(Loss) | true | 2793.41 | 1498.75 | 0.423499 | 0.232957 | 1611.47 | 0.870735 | 40 | 155.75ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11122.5 | 376.411 | 0.422481 | 0.504005 | 12366.5 | 0.206679 | 4890 | 43.508ms | 4390 |
| Glaze | 2(Loss) | true | 3036.38 | 1378.83 | 0.259545 | 0.125263 | 1024.55 | 0.799738 | 80 | 143.357ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3697.64 | 2418.72 | 0.068978 | 0.325349 | 445.361 | 0.662137 | 160 | 245.941ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3218.89 | 2778.46 | 0.0587219 | 1.24621 | 212.961 | 0.761348 | 80 | 317.516ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2625.54 | 3406.38 | 0.118945 | 0.114868 | 656.651 | 0.935407 | 40 | 343.285ms | 9378 |
| Glaze | 4(Loss) | true | 2450.36 | 3649.9 | 0.0752863 | 0.00273988 | 604.066 | 1.00285 | 80 | 373.4ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4026.24 | 2221.32 | 0.0371976 | 0.0244727 | 109.237 | 0.607345 | 160 | 239.92ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3490.34 | 2562.38 | 0.0881525 | 0.0849543 | 204.087 | 0.701493 | 40 | 272.204ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2919.55 | 3063.33 | 0.129856 | 0.0206704 | 474.713 | 0.840321 | 30 | 322.959ms | 9378 |
| Glaze | 4(Loss) | true | 2574.37 | 3474.07 | 0.0937805 | 0.271516 | 424.584 | 0.953927 | 40 | 399.78ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14605.7 | 752.261 | 0.309568 | 0.152952 | 26519 | 0.163458 | 4890 | 77.1589ms | 11521 |
| Glaze | 2(Loss) | true | 4263.35 | 2577.15 | 0.142106 | 0.189288 | 2145.96 | 0.574492 | 160 | 263.009ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17970 | 611.425 | 0.115335 | 0.0259025 | 19.8917 | 0.131783 | 40 | 64.6359ms | 11521 |
| Glaze | 2(Loss) | true | 5472.69 | 2007.66 | 0.25456 | 0.117641 | 127723 | 0.446184 | 4890 | 204.317ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3382.77 | 1237.63 | 0.279559 | 0.0873825 | 30645.8 | 0.715032 | 2560 | 126.685ms | 4390 |
| Jsonifier | 2(Loss) | true | 2877.46 | 1454.97 | 0.341893 | 0.287834 | 1979.62 | 0.844462 | 80 | 152.956ms | 4390 |
| simdjson (ondemand) | 3(Loss) | true | 2820.8 | 1484.2 | 0.0990648 | 0.0651729 | 64.8552 | 0.859954 | 30 | 157.171ms | 4390 |
| Glaze | 4(Loss) | true | 2329.79 | 1797 | 0.161085 | 0.0334001 | 251.379 | 1.04668 | 30 | 181.47ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3481.03 | 1202.7 | 0.0497 | 0.0561552 | 57.1673 | 0.695134 | 160 | 125.294ms | 4390 |
| simdjson (ondemand) | 2(Loss) | true | 2963.09 | 1412.92 | 0.0891068 | 0.179564 | 63.4045 | 0.818776 | 40 | 146.271ms | 4390 |
| Jsonifier | 3(Loss) | true | 2847.1 | 1470.49 | 0.0614237 | 0.371788 | 65.2657 | 0.852614 | 80 | 183.262ms | 4390 |
| Glaze | 4(Loss) | true | 2402.29 | 1742.77 | 0.822274 | 0.0212894 | 1.0042e+06 | 1.01462 | 4890 | 178.291ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5966.3 | 1499.01 | 0.045862 | 0.762152 | 37.81 | 0.406787 | 80 | 155.45ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 5142.86 | 1739.03 | 0.0864636 | 0.0273067 | 90.4353 | 0.473113 | 40 | 177.864ms | 9378 |
| Jsonifier | 3(Loss) | true | 4542.7 | 1968.78 | 0.220356 | 0.305572 | 92034.5 | 0.537282 | 4890 | 199.559ms | 9378 |
| Glaze | 4(Loss) | true | 3401.24 | 2629.5 | 0.0894702 | 0.047515 | 442.785 | 0.720511 | 80 | 267.014ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5996.85 | 1491.38 | 0.0252669 | 0.264296 | 45.4389 | 0.40533 | 320 | 155.295ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 5369.57 | 1665.6 | 0.0518916 | 0.260342 | 59.762 | 0.453047 | 80 | 172.334ms | 9378 |
| Jsonifier | 3(Loss) | true | 4599.39 | 1944.51 | 0.293639 | 0.0804191 | 41731 | 0.530534 | 1280 | 200.409ms | 9378 |
| Glaze | 4(Loss) | true | 3527.53 | 2535.36 | 0.0334386 | 0.0705525 | 57.4998 | 0.694556 | 80 | 262.18ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2798.38 | 1591.17 | 0.0963917 | 0.00680885 | 94.0968 | 0.869533 | 40 | 160.989ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2526.29 | 1762.55 | 0.0988633 | 0.0212715 | 242.909 | 0.964749 | 80 | 183.297ms | 4669 |
| Glaze | 3(Loss) | true | 1685.27 | 2642.12 | 0.0706084 | 0.0609932 | 556.852 | 1.45488 | 160 | 272.32ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1562.41 | 2849.9 | 0.0991231 | 0.22523 | 239.403 | 1.5694 | 30 | 290.921ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3032.08 | 1468.53 | 0.118743 | 0.136005 | 91.223 | 0.801321 | 30 | 158.621ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 2598.35 | 1713.67 | 0.311538 | 0.590906 | 855.057 | 0.936453 | 30 | 176.835ms | 4669 |
| Glaze | 3(Loss) | true | 1816.82 | 2450.82 | 0.458558 | 0.216275 | 80833.4 | 1.34842 | 640 | 259.043ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1715.02 | 2596.29 | 0.0921573 | 0.032027 | 915.982 | 1.42676 | 160 | 282.591ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15642.7 | 284.65 | 0.277178 | 0.0761749 | 24.9 | 0.14336 | 40 | 31.1784ms | 4669 |
| Glaze | 2(Loss) | true | 3649.64 | 1220.04 | 0.355016 | 0.130971 | 24013.5 | 0.663279 | 1280 | 125.784ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16137.7 | 275.919 | 0.767903 | 0.00453052 | 1436.56 | 0.138669 | 320 | 29.2302ms | 4669 |
| Glaze | 2(Loss) | true | 4098.71 | 1086.37 | 0.374715 | 0.0582643 | 497.137 | 0.589876 | 30 | 111.772ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3991.37 | 1895.22 | 0.0425532 | 0.102335 | 208.131 | 0.611817 | 320 | 200.581ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3943.98 | 1918 | 0.0691895 | 0.12398 | 140.886 | 0.618644 | 80 | 199.104ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 2507.9 | 3016.28 | 0.228789 | 0.0420715 | 121914 | 0.977925 | 2560 | 304.725ms | 7932 |
| Glaze | 4(Loss) | true | 1987.87 | 3805.35 | 0.162823 | 0.110146 | 187729 | 1.23642 | 4890 | 380.261ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4055.89 | 1865.08 | 0.0680755 | 0.0845184 | 64.4814 | 0.601557 | 40 | 194.281ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3914.23 | 1932.58 | 0.0715073 | 0.0581786 | 152.779 | 0.623077 | 80 | 198.564ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 2737.33 | 2763.47 | 0.192873 | 0.10814 | 1136.36 | 0.89502 | 40 | 284.962ms | 7932 |
| Glaze | 4(Loss) | true | 2190.39 | 3453.52 | 0.0375412 | 0.125981 | 268.943 | 1.12149 | 160 | 356.542ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15581.2 | 566.1 | 0.221403 | 0.586354 | 47.1276 | 0.151508 | 30 | 59.3703ms | 9249 |
| Glaze | 2(Loss) | true | 3664.03 | 2407.33 | 0.239071 | 0.0650366 | 993.678 | 0.668097 | 30 | 240.762ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18555.9 | 475.35 | 0.569952 | 0.64533 | 18790.7 | 0.125824 | 2560 | 49.4079ms | 9249 |
| Glaze | 2(Loss) | true | 4170.79 | 2114.84 | 0.153805 | 0.359839 | 846.416 | 0.586211 | 80 | 217.477ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8670.86 | 513.525 | 0.137164 | 0.183037 | 19.8455 | 0.270213 | 40 | 56.1269ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 7120.7 | 625.319 | 0.697106 | 0.468059 | 24322.6 | 0.332352 | 1280 | 68.317ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 5354.38 | 831.6 | 0.122115 | 0.0802311 | 30.9379 | 0.446034 | 30 | 84.9687ms | 4669 |
| Glaze | 4(Loss) | true | 4007.96 | 1110.97 | 0.520569 | 0.47632 | 1003.41 | 0.602856 | 30 | 112.337ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8729.3 | 510.087 | 0.0983515 | 0.205424 | 40.269 | 0.268288 | 160 | 53.4808ms | 4669 |
| Jsonifier (two-stage) | 2(Loss) | true | 7480.6 | 595.233 | 0.28961 | 0.334877 | 89.1506 | 0.316663 | 30 | 64.3249ms | 4669 |
| simdjson (ondemand) | 3(Loss) | true | 6078.78 | 732.5 | 0.162715 | 0.507649 | 227.296 | 0.391979 | 160 | 78.2701ms | 4669 |
| Glaze | 4(Loss) | true | 4310.77 | 1032.92 | 0.0483114 | 0.0121001 | 39.8434 | 0.559594 | 160 | 107.815ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10799.9 | 700.426 | 0.365515 | 0.255407 | 32051.1 | 0.220382 | 4890 | 72.7059ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 9714.32 | 778.7 | 0.169459 | 0.0256772 | 69.6513 | 0.246385 | 40 | 80.7264ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 7335.67 | 1031.2 | 0.0994399 | 0.194326 | 31.5448 | 0.327131 | 30 | 99.4702ms | 7932 |
| Glaze | 4(Loss) | true | 5431.76 | 1392.65 | 0.0850606 | 0.00837661 | 56.1308 | 0.446599 | 40 | 142.794ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11082.8 | 682.55 | 0.105092 | 0.109761 | 41.162 | 0.214397 | 80 | 71.926ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 9706.28 | 779.345 | 0.0437567 | 0.116218 | 74.4267 | 0.246028 | 640 | 80.9125ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 8599.33 | 879.667 | 0.094143 | 0.418852 | 20.5747 | 0.278942 | 30 | 92.8195ms | 7932 |
| Glaze | 4(Loss) | true | 5798.07 | 1304.67 | 0.142015 | 0.487805 | 102.989 | 0.418243 | 30 | 137.359ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1043.27 | 4208.62 | 0.167798 | 0.0695485 | 1994.86 | 2.35743 | 40 | 422.388ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 905.751 | 4847.6 | 0.176761 | 0.0405864 | 2202.66 | 2.71633 | 30 | 522.144ms | 4604 |
| simdjson (ondemand) | 3(Loss) | true | 607.879 | 7223.01 | 0.299751 | 0.263068 | 600023 | 4.05526 | 1280 | 724.325ms | 4604 |
| Glaze | 4(Loss) | true | 602.996 | 7281.5 | 0.204268 | 0.130638 | 8849.13 | 4.08946 | 40 | 726.132ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1293.23 | 3395.17 | 0.102732 | 0 | 364.971 | 1.89915 | 30 | 411.889ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 1080.01 | 4065.43 | 0.0931123 | 0.46024 | 573.174 | 2.27639 | 40 | 491.235ms | 4604 |
| Glaze | 3(Loss) | true | 716.274 | 6129.94 | 0.0758221 | 0.844668 | 3456.41 | 3.44093 | 160 | 706.2ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 676.994 | 6485.61 | 0.237901 | 0.321621 | 304722 | 3.64026 | 1280 | 724.265ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2948.55 | 1590.67 | 0.0329379 | 0.0624347 | 43.921 | 0.82621 | 160 | 164.774ms | 4918 |
| Glaze | 2(Loss) | true | 810.617 | 5416.51 | 0.330358 | 0.0135311 | 204923 | 3.0389 | 640 | 538.015ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2935.39 | 1597.8 | 0.0789608 | 0.213246 | 47.7517 | 0.829287 | 30 | 165.471ms | 4918 |
| Glaze | 2(Loss) | true | 881.971 | 4978.3 | 0.441058 | 0.185207 | 154278 | 2.79266 | 320 | 513.176ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3136.38 | 5547.73 | 0.11905 | 0.073357 | 1308.62 | 0.785106 | 30 | 548.052ms | 18245 |
| Jsonifier | 2(Loss) | true | 2854.43 | 6095.71 | 0.129796 | 0.200543 | 306112 | 0.86364 | 4890 | 629.414ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 2231.63 | 7796.9 | 0.67994 | 0.0624034 | 449681 | 1.10577 | 160 | 776.947ms | 18245 |
| Glaze | 4(Loss) | true | 1756.13 | 9908.02 | 0.295536 | 0.519434 | 548749 | 1.40588 | 640 | 981.258ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3686.84 | 4719.43 | 0.12481 | 0.068558 | 1040.87 | 0.667443 | 30 | 544.442ms | 18245 |
| Jsonifier | 2(Loss) | true | 3327.75 | 5228.7 | 0.0974506 | 0.1833 | 1038.52 | 0.740263 | 40 | 645.813ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 2507.09 | 6940.23 | 0.0839668 | 0.0344728 | 1358.38 | 0.98342 | 40 | 811.971ms | 18245 |
| Glaze | 4(Loss) | true | 2045.42 | 8506.7 | 0.0543045 | 0.0660807 | 1707.2 | 1.20664 | 80 | 937.417ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9045.46 | 2624.5 | 0.118111 | 0.0953471 | 384.359 | 0.270904 | 40 | 297.116ms | 24893 |
| Glaze | 2(Loss) | true | 3712.02 | 6314.71 | 0.197164 | 0.0102305 | 396830 | 0.664259 | 2560 | 646.876ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9182.26 | 2585.4 | 0.0814964 | 0.213565 | 177.579 | 0.266962 | 40 | 261.483ms | 24893 |
| Glaze | 2(Loss) | true | 4341.48 | 5399.17 | 0.252866 | 0.0240836 | 5591.87 | 0.567616 | 30 | 562.297ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14041.3 | 312.7 | 0.341534 | 0.064 | 34.2172 | 0.160194 | 30 | 33.5219ms | 4604 |
| Glaze | 2(Loss) | true | 7294.69 | 601.906 | 0.0549561 | 0.00311501 | 17.5069 | 0.325076 | 160 | 64.4458ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 6293.13 | 697.7 | 0.126182 | 0.0956434 | 23.2517 | 0.377223 | 30 | 72.9893ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 4890.94 | 897.725 | 0.222035 | 0.211199 | 317.847 | 0.490948 | 80 | 91.4555ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15054.7 | 291.65 | 0.220832 | 0.177467 | 16.5923 | 0.147665 | 40 | 32.9773ms | 4604 |
| Glaze | 2(Loss) | true | 7375.64 | 595.3 | 0.0988121 | 0.18444 | 27.681 | 0.320604 | 80 | 62.2915ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 6548.18 | 670.525 | 0.130364 | 0.120407 | 30.5635 | 0.363923 | 40 | 71.5058ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 4905.69 | 895.025 | 0.319743 | 0.0740963 | 20965.9 | 0.488817 | 2560 | 92.4454ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29395.4 | 591.922 | 0.054704 | 0.0395799 | 33.5519 | 0.0805471 | 320 | 62.7976ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 15133.2 | 1149.77 | 0.47721 | 0.146439 | 38534.8 | 0.159752 | 1280 | 117.832ms | 18245 |
| Glaze | 3(Loss) | true | 13505.7 | 1288.33 | 0.0460404 | 0.0717471 | 28.1462 | 0.179619 | 80 | 129.662ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 10826.9 | 1607.09 | 0.0751011 | 0.0241178 | 116.537 | 0.224744 | 80 | 160.545ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29356.2 | 592.712 | 0.068933 | 0.0716529 | 26.7093 | 0.0805354 | 160 | 62.9589ms | 18245 |
| Jsonifier (two-stage) | 2(Loss) | true | 15378.5 | 1131.43 | 0.0802568 | 0.141214 | 24.7368 | 0.157181 | 30 | 117.499ms | 18245 |
| Glaze | 3(Loss) | true | 14015 | 1241.51 | 0.0259312 | 0.080231 | 33.1661 | 0.17302 | 320 | 128.55ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 11510.4 | 1511.65 | 0.116937 | 0.113622 | 999.908 | 0.211218 | 320 | 155.795ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1230.42 | 944.825 | 0.200883 | 0.23472 | 1152.77 | 1.9573 | 320 | 97.7748ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1135.84 | 1023.5 | 0.152067 | 0.428057 | 72.6724 | 2.12081 | 30 | 105.238ms | 1219 |
| Glaze | 3(Loss) | true | 890.953 | 1304.82 | 0.155212 | 0.110764 | 1312.5 | 2.72293 | 320 | 135.265ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 842.138 | 1380.45 | 0.252202 | 0.263569 | 31029.8 | 2.88367 | 2560 | 142.191ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1418.32 | 819.65 | 0.0547467 | 0.141266 | 64.4351 | 1.68912 | 320 | 93.9162ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1292.21 | 899.641 | 0.0460678 | 0.099096 | 54.9645 | 1.85633 | 320 | 99.2957ms | 1219 |
| Glaze | 3(Loss) | true | 1153.84 | 1007.53 | 0.194339 | 0.0364058 | 115.016 | 2.09013 | 30 | 119.938ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 1147.27 | 1013.3 | 0.199427 | 0.105378 | 163.344 | 2.10507 | 40 | 123.104ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1886.99 | 632.25 | 0.0837602 | 0.16635 | 11.2179 | 1.25983 | 40 | 65.4918ms | 1251 |
| Glaze | 2(Loss) | true | 772.366 | 1458.23 | 0.197844 | 0.0708118 | 249.702 | 3.14951 | 30 | 149.491ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1965.76 | 606.913 | 0.103431 | 0.245695 | 31.5239 | 1.2038 | 80 | 65.1655ms | 1251 |
| Glaze | 2(Loss) | true | 829.454 | 1357.87 | 0.0509119 | 0.46659 | 76.4669 | 2.92642 | 160 | 139.787ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1936.5 | 1062.27 | 0.100414 | 0.468486 | 34.1333 | 1.24709 | 30 | 110.241ms | 2157 |
| Jsonifier | 2(Loss) | true | 1813.57 | 1134.27 | 0.0619555 | 0.104251 | 79.0154 | 1.33481 | 160 | 117.599ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1481.06 | 1388.92 | 0.166765 | 0.100696 | 858.397 | 1.64045 | 160 | 141.969ms | 2157 |
| Glaze | 4(Loss) | true | 1296.66 | 1586.44 | 0.181552 | 0.255814 | 1327.3 | 1.87629 | 160 | 155.811ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2311.97 | 889.75 | 0.045852 | 0.108294 | 53.2602 | 1.0404 | 320 | 99.1967ms | 2157 |
| Jsonifier | 2(Loss) | true | 1987.96 | 1034.77 | 0.0454238 | 0.0645862 | 35.3487 | 1.21324 | 160 | 114.214ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1846.65 | 1113.95 | 0.139367 | 0.0104721 | 96.4077 | 1.3075 | 40 | 123.617ms | 2157 |
| Glaze | 4(Loss) | true | 1675.31 | 1227.88 | 0.179811 | 0.102376 | 194.984 | 1.44583 | 40 | 138.808ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3377.15 | 724.612 | 0.0826168 | 0.174535 | 28.6707 | 0.705324 | 80 | 75.6795ms | 2566 |
| Glaze | 2(Loss) | true | 1614.1 | 1481.23 | 0.0809025 | 0.110147 | 43.0816 | 1.50823 | 30 | 153.168ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3576.53 | 684.219 | 0.372963 | 0.0804483 | 2083.87 | 0.665753 | 320 | 71.8562ms | 2566 |
| Glaze | 2(Loss) | true | 1703.2 | 1403.75 | 0.177235 | 0.0552398 | 990.377 | 1.42756 | 160 | 146.313ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1(Tie) | true | 3608.84 | 322.133 | 0.293458 | 0 | 26.8092 | 0.627728 | 30 | 35.0524ms | 1219 |
| Jsonifier STATISTICAL TIE | 1(Tie) | true | 3592.63 | 323.587 | 0.0931754 | 0.0657132 | 29.0895 | 0.631581 | 320 | 35.4327ms | 1219 |
| Glaze | 3(Loss) | true | 3249.22 | 357.788 | 0.385953 | 0.21357 | 152.549 | 0.704604 | 80 | 39.1675ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 2791.5 | 416.453 | 0.0721235 | 0.141622 | 28.8693 | 0.828245 | 320 | 44.782ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3884.57 | 299.269 | 0.132952 | 0.645309 | 25.3298 | 0.579297 | 160 | 32.6852ms | 1219 |
| Jsonifier | 2(Loss) | true | 3714.22 | 312.994 | 0.498751 | 0.358717 | 389.906 | 0.608624 | 160 | 33.6414ms | 1219 |
| Glaze | 3(Loss) | true | 3651.18 | 318.398 | 0.0581588 | 0.0554226 | 21.9459 | 0.62053 | 640 | 33.7326ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 3328.29 | 349.288 | 0.0993706 | 0.11465 | 19.2753 | 0.683849 | 160 | 37.7651ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5605.11 | 367 | 0.128637 | 0.750456 | 35.6604 | 0.407841 | 160 | 50.1485ms | 2157 |
| Jsonifier | 2(Loss) | true | 5536.1 | 371.575 | 0.265982 | 0.0920356 | 39.0712 | 0.417293 | 40 | 39.964ms | 2157 |
| Glaze | 3(Loss) | true | 4675.67 | 439.953 | 0.0391272 | 0.0177544 | 18.9649 | 0.497585 | 640 | 47.4265ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 4559.25 | 451.188 | 0.151737 | 0.119272 | 37.496 | 0.511213 | 80 | 48.0267ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5977.85 | 344.116 | 0.321583 | 0.420627 | 5988.34 | 0.381373 | 4890 | 37.3887ms | 2157 |
| Jsonifier | 2(Loss) | true | 5515.87 | 372.938 | 0.160867 | 0.157782 | 28.7935 | 0.415676 | 80 | 42.4571ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 5288.96 | 388.938 | 0.0618583 | 0.671977 | 18.5227 | 0.437035 | 320 | 42.2101ms | 2157 |
| Glaze | 4(Loss) | true | 5112.65 | 402.35 | 0.180534 | 0.0620964 | 21.1051 | 0.452295 | 40 | 43.3973ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3739.58 | 879.825 | 0.217217 | 0.622176 | 146.097 | 0.640391 | 40 | 91.784ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2928.29 | 1123.58 | 0.34786 | 0.29782 | 2444.21 | 0.825379 | 160 | 115.362ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2133.88 | 1541.88 | 0.307334 | 0.181266 | 57485.8 | 1.13908 | 2560 | 157.391ms | 3450 |
| Glaze | 4(Loss) | true | 2023.46 | 1626.01 | 0.259312 | 0.0833869 | 86936.8 | 1.20406 | 4890 | 164.62ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4479.68 | 734.467 | 0.347384 | 0.217372 | 195.292 | 0.532522 | 30 | 86.0828ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 3391 | 970.267 | 0.897394 | 0.281156 | 48521 | 0.710241 | 640 | 107.871ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 2554.16 | 1288.16 | 0.0558974 | 0.171945 | 165.911 | 0.947989 | 320 | 143.334ms | 3450 |
| Glaze | 4(Loss) | true | 2299.36 | 1430.91 | 0.0725887 | 0.0113577 | 86.3087 | 1.05627 | 80 | 155.124ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11682.2 | 281.641 | 0.159424 | 0.62848 | 129.026 | 0.192427 | 640 | 30.8093ms | 3450 |
| Glaze | 2(Loss) | true | 5427.99 | 606.15 | 0.105534 | 0.409989 | 32.7367 | 0.43658 | 80 | 63.6416ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18660.4 | 176.319 | 0.179416 | 0.370015 | 32.0235 | 0.112889 | 320 | 20.4596ms | 3450 |
| Glaze | 2(Loss) | true | 6441.54 | 510.775 | 0.129706 | 0.0440313 | 35.1133 | 0.365819 | 80 | 54.569ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4077.81 | 1010.55 | 0.123095 | 0.0609857 | 61.8949 | 0.590569 | 40 | 110.059ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 3642.22 | 1131.41 | 0.124268 | 0.126342 | 316.28 | 0.663035 | 160 | 117.781ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 2543.02 | 1620.45 | 0.082122 | 0.400601 | 566.681 | 0.955909 | 320 | 162.802ms | 4321 |
| Glaze | 4(Loss) | true | 2184.38 | 1886.5 | 0.17843 | 0.267856 | 339.914 | 1.11656 | 30 | 197.309ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4511.11 | 913.484 | 0.0612056 | 0.0112905 | 100.031 | 0.532811 | 320 | 106.213ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 3965.91 | 1039.06 | 0.212406 | 0.169337 | 389.68 | 0.60727 | 80 | 114.701ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 3160.48 | 1303.86 | 0.0844258 | 0.409593 | 193.88 | 0.76668 | 160 | 142.344ms | 4321 |
| Glaze | 4(Loss) | true | 2487.26 | 1656.77 | 0.0234025 | 0.138544 | 96.2116 | 0.979492 | 640 | 180.376ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16709 | 265.63 | 0.370081 | 0.644707 | 1236.97 | 0.133999 | 1280 | 27.8899ms | 4654 |
| Glaze | 2(Loss) | true | 4666.92 | 951.033 | 0.166101 | 0.0982353 | 74.8609 | 0.516344 | 30 | 99.4754ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18667.1 | 237.766 | 0.0860896 | 0.608264 | 26.8151 | 0.118294 | 640 | 26.7389ms | 4654 |
| Glaze | 2(Loss) | true | 5382.41 | 824.612 | 0.108884 | 0.083303 | 64.4935 | 0.445858 | 80 | 85.8377ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9059.32 | 363.181 | 0.0993151 | 0.0773807 | 20.816 | 0.253743 | 160 | 38.8659ms | 3450 |
| Jsonifier | 2(Loss) | true | 8388.76 | 392.212 | 0.128189 | 0.254315 | 40.4451 | 0.276197 | 160 | 42.4777ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 7662.26 | 429.4 | 0.147148 | 0.122413 | 31.9392 | 0.302192 | 80 | 45.6553ms | 3450 |
| Glaze | 4(Loss) | true | 3604.02 | 912.919 | 0.0362604 | 0.0486315 | 35.0655 | 0.667741 | 320 | 98.6053ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9798.75 | 335.775 | 0.259783 | 0.0272926 | 30.4353 | 0.233391 | 40 | 37.8846ms | 3450 |
| Jsonifier | 2(Loss) | true | 9042.71 | 363.848 | 0.0592312 | 0.360735 | 29.725 | 0.254277 | 640 | 40.2927ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 8160.25 | 403.195 | 0.499318 | 0.00930157 | 10375.9 | 0.283219 | 2560 | 45.4061ms | 3450 |
| Glaze | 4(Loss) | true | 3627.4 | 907.033 | 0.233395 | 0.475476 | 134.447 | 0.661923 | 30 | 95.5935ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9565.52 | 430.8 | 0.122593 | 0.133295 | 22.3139 | 0.242334 | 80 | 46.5718ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 8720.98 | 472.519 | 0.192453 | 0.0991041 | 132.314 | 0.266893 | 160 | 50.1753ms | 4321 |
| Jsonifier | 3(Loss) | true | 8077.23 | 510.178 | 0.0575402 | 0.0801772 | 27.5763 | 0.290416 | 320 | 53.9478ms | 4321 |
| Glaze | 4(Loss) | true | 3889.04 | 1059.6 | 0.221658 | 0.318743 | 165.49 | 0.620551 | 30 | 107.025ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9986.86 | 412.625 | 0.113195 | 0.0726524 | 17.4525 | 0.231795 | 80 | 45.3838ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 9106.11 | 452.534 | 0.343504 | 0.280268 | 773.246 | 0.255413 | 320 | 48.3467ms | 4321 |
| Jsonifier | 3(Loss) | true | 8403.63 | 490.363 | 0.118348 | 0.124752 | 26.9429 | 0.278871 | 80 | 53.0771ms | 4321 |
| Glaze | 4(Loss) | true | 4042.2 | 1019.45 | 0.2326 | 1.25661 | 27495.5 | 0.596872 | 4890 | 105.768ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2748.91 | 1002.27 | 0.121042 | 0.277639 | 58.8712 | 0.876532 | 40 | 104.242ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 2359.35 | 1167.77 | 0.0555253 | 0.441077 | 134.537 | 1.02368 | 320 | 120.733ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 2187.24 | 1259.66 | 0.109653 | 0.00942806 | 305.258 | 1.10836 | 160 | 129.573ms | 2889 |
| Glaze | 4(Loss) | true | 2149.61 | 1281.7 | 0.533727 | 0.521411 | 59899.7 | 1.12767 | 1280 | 129.26ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3044.89 | 904.85 | 0.0861698 | 0.0552273 | 48.6354 | 0.788002 | 80 | 98.8772ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 2664.3 | 1034.11 | 0.0905643 | 0.109274 | 140.335 | 0.906096 | 160 | 113.387ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 2341.23 | 1176.8 | 0.146754 | 0.0311677 | 89.4759 | 1.03226 | 30 | 125.708ms | 2889 |
| Glaze DID NOT CONVERGE | -(Loss) | false | 2002.98 | 1375.53 | 2.08402 | 9.35132 | 24652.8 | 1.19543 | 30 | 167.165ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11242.2 | 251.35 | 0.285103 | 1.1989 | 20.541 | 0.196541 | 40 | 27.7937ms | 2963 |
| Glaze | 2(Loss) | true | 5066.54 | 557.725 | 0.171379 | 0.0672827 | 73.088 | 0.464706 | 80 | 58.4819ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12826 | 220.312 | 0.281869 | 0.00567408 | 30.8505 | 0.170414 | 80 | 24.6886ms | 2963 |
| Glaze | 2(Loss) | true | 4159.62 | 679.325 | 0.560537 | 0.0220856 | 4639.96 | 0.571045 | 320 | 56.6324ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3140.16 | 1156.5 | 0.0871492 | 0.349248 | 81.2658 | 0.770132 | 80 | 118.27ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 2975.5 | 1220.5 | 0.0792314 | 0.232967 | 74.8101 | 0.812237 | 80 | 123.789ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 2702.78 | 1343.65 | 0.0743311 | 0.00744186 | 79.8 | 0.898405 | 80 | 139.103ms | 3808 |
| Glaze | 4(Loss) | true | 2233.87 | 1625.69 | 0.0403462 | 0.349776 | 137.668 | 1.08959 | 320 | 163.746ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3638.8 | 998.019 | 0.0648027 | 0.236651 | 66.9242 | 0.663263 | 160 | 107.667ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 3409.59 | 1065.11 | 0.0598326 | 0.0457489 | 64.981 | 0.708021 | 160 | 112.717ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 2896.01 | 1254 | 0.096727 | 0.457757 | 44.1379 | 0.835259 | 30 | 133.82ms | 3808 |
| Glaze | 4(Loss) | true | 2377.67 | 1527.37 | 0.441818 | 0.0130961 | 58289.1 | 1.01498 | 1280 | 160.558ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10305.5 | 397.923 | 0.0712364 | 0.0906231 | 51.4261 | 0.224076 | 640 | 42.9431ms | 4300 |
| Glaze | 2(Loss) | true | 4014.32 | 1021.54 | 0.0681215 | 0.196009 | 77.4824 | 0.600689 | 160 | 106.515ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12455.2 | 329.244 | 0.17952 | 0.272194 | 55.8962 | 0.182924 | 160 | 35.7709ms | 4300 |
| Glaze | 2(Loss) | true | 4595.54 | 892.344 | 0.318881 | 0.560663 | 1295.51 | 0.522535 | 160 | 93.8635ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9135.45 | 301.591 | 0.0782099 | 0.148393 | 17.8037 | 0.247783 | 320 | 33.3177ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 8899.11 | 309.6 | 0.0875806 | 0.157214 | 11.7635 | 0.253485 | 160 | 34.0702ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 7171.41 | 384.188 | 0.143548 | 0.0227805 | 24.3315 | 0.321478 | 80 | 41.1023ms | 2889 |
| Glaze | 4(Loss) | true | 3547.1 | 776.737 | 0.0592104 | 0.0402486 | 33.8426 | 0.676309 | 160 | 81.4684ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 8851.14 | 311.278 | 0.0739314 | 0.0451562 | 16.9475 | 0.256159 | 320 | 34.6092ms | 2889 |
| Jsonifier | 2(Loss) | true | 8706.4 | 316.453 | 0.674585 | 0.331809 | 11666.3 | 0.260292 | 2560 | 34.0892ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 7293.62 | 377.75 | 0.151754 | 0.0165481 | 52.5786 | 0.314168 | 160 | 40.6857ms | 2889 |
| Glaze | 4(Loss) | true | 3466.2 | 794.867 | 0.126346 | 0.168025 | 30.2575 | 0.69047 | 30 | 82.8405ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 9706.68 | 374.133 | 0.26904 | 0.204499 | 30.3954 | 0.237115 | 30 | 46.7969ms | 3808 |
| Jsonifier | 2(Loss) | true | 9479.8 | 383.087 | 0.128541 | 0.232208 | 38.7973 | 0.242691 | 160 | 41.6024ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 7863.67 | 461.819 | 0.0673583 | 0.0527526 | 15.4827 | 0.295203 | 160 | 48.5222ms | 3808 |
| Glaze | 4(Loss) | true | 4122.83 | 880.85 | 0.107282 | 0.209584 | 35.7205 | 0.582858 | 40 | 97.1358ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 10261.3 | 353.913 | 0.161253 | 0.257169 | 26.0555 | 0.223336 | 80 | 38.6228ms | 3808 |
| Jsonifier | 2(Loss) | true | 9629.04 | 377.15 | 0.368221 | 0.12248 | 1234.32 | 0.238912 | 640 | 40.5074ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 8820.9 | 411.703 | 0.0608508 | 0.0676004 | 20.084 | 0.262269 | 320 | 45.9361ms | 3808 |
| Glaze | 4(Loss) | true | 4271.05 | 850.281 | 0.0658786 | 0.162711 | 50.2034 | 0.562106 | 160 | 94.1785ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4214.91 | 1031.08 | 0.994486 | 0.07837 | 269166 | 0.570774 | 2560 | 105.217ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 3150.75 | 1379.32 | 0.190985 | 0.527025 | 1110.32 | 0.769385 | 160 | 141.352ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 2934.21 | 1481.11 | 0.135343 | 0.526378 | 321.468 | 0.827225 | 80 | 155.384ms | 4557 |
| Glaze | 4(Loss) | true | 2373.37 | 1831.11 | 0.255299 | 0.11632 | 55945.7 | 1.02778 | 2560 | 187.142ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6207.05 | 700.155 | 0.124324 | 0.26919 | 484.932 | 0.384071 | 640 | 84.3188ms | 4557 |
| Jsonifier (two-stage) | 2(Loss) | true | 4228.35 | 1027.8 | 0.187158 | 0.297484 | 148.01 | 0.570529 | 40 | 121.142ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 3253.95 | 1335.58 | 0.0802154 | 0.305104 | 183.642 | 0.744875 | 160 | 151.88ms | 4557 |
| Glaze | 4(Loss) | true | 2728.6 | 1592.72 | 0.539869 | 0.285901 | 47318.9 | 0.892182 | 640 | 172.734ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18429.2 | 245.441 | 0.13254 | 0.230985 | 67.7273 | 0.11976 | 640 | 27.7396ms | 4743 |
| Glaze | 2(Loss) | true | 6256.98 | 722.917 | 0.53993 | 0.1148 | 39002.4 | 0.380971 | 2560 | 74.0561ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 23470.1 | 192.725 | 0.18454 | 0.62655 | 20.2384 | 0.090768 | 160 | 23.2541ms | 4743 |
| Glaze | 2(Loss) | true | 8036.62 | 562.833 | 0.230492 | 0.00592207 | 50.4885 | 0.293977 | 30 | 60.8805ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4179.98 | 1211.95 | 0.382298 | 0.394348 | 104974 | 0.578889 | 4890 | 124.214ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 3417.98 | 1482.14 | 0.561143 | 0.244967 | 44269.4 | 0.710474 | 640 | 151.927ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 3331.74 | 1520.5 | 0.14011 | 0.271103 | 181.538 | 0.728789 | 40 | 155.287ms | 5312 |
| Glaze | 4(Loss) | true | 2410.18 | 2101.88 | 0.276081 | 0.143507 | 164664 | 1.01373 | 4890 | 212.691ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5943.36 | 852.367 | 0.233795 | 0.443839 | 119.137 | 0.404255 | 30 | 109.425ms | 5312 |
| Jsonifier (two-stage) | 2(Loss) | true | 4490.48 | 1128.15 | 0.0716529 | 0.248534 | 209.097 | 0.537372 | 320 | 128.424ms | 5312 |
| simdjson (ondemand) | 3(Loss) | true | 3636.57 | 1393.05 | 0.150181 | 0.0800956 | 175.074 | 0.665903 | 40 | 154.208ms | 5312 |
| Glaze | 4(Loss) | true | 2863.84 | 1768.92 | 0.0638295 | 0.161847 | 50.9942 | 0.851991 | 40 | 195.516ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19422.9 | 287.975 | 0.241573 | 0.0723966 | 19.3583 | 0.115136 | 40 | 31.6495ms | 5865 |
| Glaze | 2(Loss) | true | 4944.42 | 1131.23 | 0.227411 | 0.218035 | 2117.77 | 0.489398 | 320 | 116.024ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21449.4 | 260.767 | 0.289369 | 0.78588 | 17.0816 | 0.104155 | 30 | 30.0589ms | 5865 |
| Glaze | 2(Loss) | true | 6335.5 | 882.85 | 0.174782 | 0.258354 | 761.934 | 0.379007 | 320 | 93.2054ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 11183.5 | 388.6 | 0.18946 | 0.180459 | 21.6821 | 0.206095 | 40 | 41.9295ms | 4557 |
| Jsonifier | 2(Loss) | true | 10147.4 | 428.275 | 0.133111 | 0.0933108 | 25.9994 | 0.227998 | 80 | 45.9513ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 9574.56 | 453.9 | 0.0449337 | 0.00963776 | 26.6222 | 0.243102 | 640 | 48.0936ms | 4557 |
| Glaze | 4(Loss) | true | 6266.16 | 693.55 | 0.637145 | 0.218204 | 781.074 | 0.37997 | 40 | 72.2775ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 11610.3 | 374.312 | 0.146373 | 0.19664 | 24.015 | 0.198661 | 80 | 41.9106ms | 4557 |
| Jsonifier | 2(Loss) | true | 10876.6 | 399.562 | 0.106068 | 0.0125121 | 28.7382 | 0.212752 | 160 | 43.3982ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 9695.52 | 448.238 | 0.105703 | 0.122854 | 35.9181 | 0.239225 | 160 | 50.461ms | 4557 |
| Glaze | 4(Loss) | true | 6206.12 | 700.259 | 0.0441056 | 0.342561 | 30.525 | 0.383887 | 320 | 72.6328ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10412.7 | 486.516 | 0.0721846 | 0.0186239 | 39.4668 | 0.225187 | 320 | 52.0443ms | 5312 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 10254.4 | 494.025 | 0.193325 | 0.0151791 | 36.4865 | 0.227706 | 40 | 52.9076ms | 5312 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 10253.9 | 494.046 | 0.786154 | 0.0684788 | 73766.5 | 0.228143 | 4890 | 51.402ms | 5312 |
| Glaze | 4(Loss) | true | 5974.1 | 847.981 | 0.311787 | 0.268309 | 34181.9 | 0.401909 | 4890 | 88.0199ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 11175.3 | 453.312 | 0.16078 | 0.195399 | 42.496 | 0.208803 | 80 | 50.5116ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 10749.7 | 471.262 | 0.0436409 | 0.121864 | 27.0703 | 0.21715 | 640 | 50.9606ms | 5312 |
| Jsonifier | 3(Loss) | true | 10356.8 | 489.137 | 0.37594 | 0.249785 | 1082.06 | 0.22612 | 320 | 51.6613ms | 5312 |
| Glaze | 4(Loss) | true | 5651.97 | 896.31 | 0.370962 | 0.027115 | 28301.9 | 0.424845 | 2560 | 93.3575ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27893.2 | 15963.6 | 0.5135 | 0.183128 | 537570 | 0.0885881 | 80 | 1647.57ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 24598.2 | 18102 | 0.125831 | 0.512005 | 1.3282e+06 | 0.100492 | 2560 | 1894.97ms | 466906 |
| Glaze | 3(Loss) | true | 2745.87 | 162162 | 0.128978 | 0.0403964 | 2.7997e+07 | 0.90148 | 640 | 8570.84ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 27007.6 | 16487.1 | 0.105633 | 0.297018 | 1.48319e+06 | 0.0914974 | 4890 | 1668.85ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 20923.3 | 21281.4 | 0.128914 | 0.302749 | 1.9268e+06 | 0.118165 | 2560 | 2158.66ms | 466906 |
| Glaze | 3(Loss) | true | 2637.39 | 168832 | 0.202398 | 0.0226256 | 3.73659e+07 | 0.938575 | 320 | 8608.99ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5947.68 | 112145 | 0.268032 | 0.214082 | 5.78253e+07 | 0.416135 | 640 | 5746.64ms | 699405 |
| Glaze | 2(Loss) | true | 3630.84 | 183705 | 0.108802 | 0.16483 | 1.02271e+08 | 0.681756 | 2560 | 9223.1ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2770.43 | 264129 | 0.0680018 | 0.322269 | 4.12937e+07 | 0.893476 | 1280 | 6827.32ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5966.93 | 111784 | 0.329347 | 0.0866112 | 4.06617e+06 | 0.414804 | 30 | 5821.25ms | 699405 |
| Glaze | 2(Loss) | true | 3736.19 | 178525 | 0.209689 | 0.0100982 | 8.96875e+07 | 0.662553 | 640 | 9075.24ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2705.17 | 270501 | 0.116618 | 0.575932 | 3.18433e+07 | 0.915068 | 320 | 6782.63ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6513.53 | 92462.7 | 0.0851406 | 0.0508544 | 3.96631e+06 | 0.379974 | 640 | 9537.6ms | 631514 |
| Glaze | 2(Loss) | true | 2598.31 | 231788 | 0.161711 | 0.120823 | 4.49585e+07 | 0.952744 | 320 | 6100.27ms | 631514 |
