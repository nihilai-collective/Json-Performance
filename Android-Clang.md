# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (SVE2, Pixel 10)
Just a bit of performance profiling of some JSON libraries (compiled and run on Android 16 using the Clang 23.1.6 compiler).  

Latest results: (Dec 31, 2026)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55](https://github.com/stephenberry/glaze/commit/5f35c55)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `SVE2` |
| **simdjson (ondemand)** | `arm64` |
| **Glaze** | utf8: `NEON64`, escape: `NEON`, float: `NEON`, struct-skip: `NEON64` |

> **How the sampling/convergence works (Google Tensor G5 (Cortex-X4)-SVE2):**  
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
*Generated with BenchmarkSuite commit: [32342cd](https://github.com/nihilai-collective/benchmarksuite/commit/32342cd)*

----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1388.71 | 0.643214 | 8234.11ms | 477723 | 160 | 7.12458e+08 | 328068 | 0.0815281 | 1(Win) | true |
| Glaze | 937.8 | 0.26128 | 6049.31ms | 477723 | 640 | 1.03115e+09 | 485810 | 0.204623 | 2(Loss) | true |
| simdjson (ondemand) | 348.945 | 0.283658 | 8286.78ms | 477723 | 80 | 1.09728e+09 | 1.30563e+06 | 0.398986 | 3(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 428.001 | 0.189335 | 6688.36ms | 477723 | 320 | 1.29979e+09 | 1.06446e+06 | 0.19091 | 1(Win) | true |
| Glaze | 10.3461 | 0.141102 | 13115.6ms | 477723 | 30 | 1.15821e+11 | 4.40353e+07 | 1.12894 | 2(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 956.381 | 0.0460331 | 6855.39ms | 477723 | 640 | 3.07759e+07 | 476371 | 0.0326264 | 1(Win) | true |
| Glaze | 248.737 | 0.253517 | 6726.41ms | 477723 | 80 | 1.72494e+09 | 1.83162e+06 | 0.295798 | 2(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 665.001 | 0.0924193 | 6348.52ms | 1427089 | 160 | 5.72404e+08 | 2.04658e+06 | 0.0952934 | 1(Win) | true |
| Glaze | 562.123 | 0.147353 | 7496.72ms | 1427089 | 30 | 3.81837e+08 | 2.42114e+06 | 0.135953 | 2(Loss) | true |
| simdjson (ondemand) | 326.89 | 0.0877198 | 6259.64ms | 1427089 | 30 | 4.00144e+08 | 4.16342e+06 | 0.0171203 | 3(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 94.4948 | 0.521032 | 9653.17ms | 1350860 | 30 | 1.51375e+11 | 1.36334e+07 | 0.914665 | 1(Win) | true |
| Glaze | 29.5299 | 0.500948 | 13039.6ms | 1350784 | 30 | 1.4327e+12 | 4.36239e+07 | 0.319363 | 2(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 574.948 | 0.154811 | 7556.52ms | 1350860 | 40 | 4.81316e+08 | 2.24069e+06 | 0.170986 | 1(Win) | true |
| Glaze | 567.849 | 0.142401 | 8165.3ms | 1350784 | 160 | 1.66975e+09 | 2.26857e+06 | 0.0100406 | 2(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 556.438 | 0.190714 | 5417.62ms | 501648 | 320 | 8.60354e+08 | 859770 | 0.216968 | 1(Win) | true |
| Glaze | 405.575 | 0.246491 | 7441.22ms | 501648 | 80 | 6.7631e+08 | 1.17958e+06 | 0.00940712 | 2(Loss) | true |
| simdjson (ondemand) | 212.041 | 0.0579604 | 7001.43ms | 501648 | 160 | 2.73617e+08 | 2.25621e+06 | 0.139032 | 3(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 255.216 | 0.194571 | 5807.44ms | 501648 | 160 | 2.12841e+09 | 1.87452e+06 | 0.278866 | 1(Win) | true |
| Glaze | 10.9555 | 0.103689 | 13141.4ms | 501648 | 30 | 6.15065e+10 | 4.36684e+07 | 0.342529 | 2(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 379.944 | 0.0771847 | 8330.24ms | 501648 | 160 | 1.51127e+08 | 1.25915e+06 | 0.197567 | 1(Win) | true |
| Glaze | 244.165 | 0.171275 | 7126.95ms | 501648 | 160 | 1.80193e+09 | 1.95936e+06 | 0.0483115 | 2(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 450.2 | 0.265492 | 9113.21ms | 6127099 | 40 | 4.74965e+10 | 1.29793e+07 | 0.33942 | 1(Win) | true |
| Glaze | 419.409 | 0.208332 | 9766.21ms | 6127099 | 40 | 3.36984e+10 | 1.39321e+07 | 0.0510743 | 2(Loss) | true |
| simdjson (ondemand) | 405.251 | 0.339187 | 10039.7ms | 6127099 | 40 | 9.56753e+10 | 1.44189e+07 | 0.38882 | 3(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1855.94 | 0.294507 | 9804.31ms | 6127099 | 80 | 6.878e+09 | 3.1484e+06 | 0.260716 | 1(Win) | true |
| Glaze | 1271.91 | 0.14538 | 6904.08ms | 6127099 | 80 | 3.56858e+09 | 4.59406e+06 | 0.169366 | 2(Loss) | true |
| simdjson (ondemand) | 740.914 | 0.28107 | 5515.24ms | 6127099 | 30 | 1.47409e+10 | 7.88655e+06 | 0.34077 | 3(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 186.86 | 0.211484 | 9383.04ms | 6127099 | 30 | 1.31206e+11 | 3.12708e+07 | 0.387919 | 1(Win) | true |
| Glaze | 119.943 | 0.14731 | 14615ms | 6127095 | 30 | 1.54508e+11 | 4.87171e+07 | 0.149364 | 2(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2244.35 | 0.393929 | 8979.17ms | 6127099 | 40 | 4.2075e+09 | 2.60354e+06 | 0.114678 | 1(Win) | true |
| Glaze | 1433.62 | 0.166843 | 6888.63ms | 6127095 | 80 | 3.69953e+09 | 4.07586e+06 | 0.167199 | 2(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 583.783 | 0.185604 | 5157.29ms | 501973 | 320 | 7.4128e+08 | 820028 | 0.508223 | 1(Win) | true |
| Glaze | 451.171 | 0.309468 | 6732.27ms | 501973 | 30 | 3.23468e+08 | 1.06106e+06 | 0.39716 | 2(Loss) | true |
| simdjson (ondemand) | 213.218 | 0.0461993 | 6970.42ms | 501973 | 160 | 1.72149e+08 | 2.24521e+06 | 0.00951059 | 3(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 264.018 | 0.187098 | 5606.03ms | 501973 | 160 | 1.84141e+09 | 1.8132e+06 | 0.459175 | 1(Win) | true |
| Glaze | 10.7319 | 0.152206 | 13373.2ms | 501973 | 30 | 1.38291e+11 | 4.4607e+07 | 0.103392 | 2(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 401.038 | 0.0496354 | 7930.58ms | 501973 | 320 | 1.12337e+08 | 1.1937e+06 | 0.0221915 | 1(Win) | true |
| Glaze | 246.277 | 0.391678 | 7078.45ms | 501973 | 40 | 2.31862e+09 | 1.94382e+06 | 0.178919 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 816.464 | 0.1574 | 5690.08ms | 94653 | 40 | 1.21133e+06 | 110560 | 0.0636863 | 1(Win) | true |
| Jsonifier (two-stage) | 788.362 | 0.154772 | 5838.57ms | 94653 | 320 | 1.00497e+07 | 114501 | 0.0103967 | 2(Loss) | true |
| Glaze | 663.059 | 0.221587 | 6904.37ms | 94653 | 320 | 2.91209e+07 | 136139 | 0.0289288 | 3(Loss) | true |
| simdjson (ondemand) | 642.154 | 0.102621 | 7188.24ms | 94653 | 2560 | 5.32729e+07 | 140571 | 0.527187 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1263.15 | 0.0304291 | 5460.28ms | 94653 | 2560 | 1.21054e+06 | 71463 | 0.0171678 | 1(Win) | true |
| simdjson (ondemand) | 1157.75 | 0.0300552 | 5789.39ms | 94653 | 2560 | 1.40578e+06 | 77968.4 | 0.0206797 | 2(Loss) | true |
| Glaze | 1138.34 | 0.0397447 | 5809.11ms | 94653 | 1280 | 1.27144e+06 | 79298.1 | 0.0178807 | 3(Loss) | true |
| Jsonifier (two-stage) | 1128.64 | 0.0219968 | 5910.22ms | 94653 | 2560 | 792345 | 79979.4 | 0.0512057 | 4(Loss) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2963.84 | 0.725484 | 3146.35ms | 94653 | 160 | 7.81154e+06 | 30456.5 | 0.867394 | 1(Win) | true |
| Glaze | 1212.65 | 0.109981 | 7455.48ms | 94653 | 4890 | 3.27752e+07 | 74438.9 | 0.126844 | 2(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11583.2 | 0.26135 | 817.595ms | 94653 | 80 | 33185.3 | 7793.01 | 0.0431663 | 1(Win) | true |
| Glaze | 2848.06 | 0.144722 | 3145.86ms | 94653 | 4890 | 1.02884e+07 | 31694.6 | 0.865714 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 987.179 | 0.0610833 | 6134.47ms | 124597 | 2560 | 1.38391e+07 | 120368 | 0.11084 | 1(Win) | true |
| Jsonifier (two-stage) | 888.427 | 0.100394 | 6828.5ms | 124597 | 640 | 1.15389e+07 | 133748 | 0.186459 | 2(Loss) | true |
| simdjson (ondemand) | 846.976 | 0.0569262 | 7155.04ms | 124597 | 2560 | 1.63282e+07 | 140293 | 0.112062 | 3(Loss) | true |
| Glaze | 781.813 | 0.13829 | 7684.92ms | 124597 | 1280 | 5.65457e+07 | 151986 | 0.205194 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1468.29 | 0.0470612 | 5952.6ms | 124597 | 1280 | 1.85663e+06 | 80927.3 | 0.01467 | 1(Win) | true |
| Jsonifier | 1451.97 | 0.0319502 | 6001.52ms | 124597 | 2560 | 1.75021e+06 | 81837.3 | 0.0898424 | 2(Loss) | true |
| Glaze | 1314.92 | 0.0456301 | 6430.62ms | 124597 | 1280 | 2.17635e+06 | 90366.8 | 0.0103487 | 3(Loss) | true |
| Jsonifier (two-stage) | 1304.66 | 0.0314761 | 6470.75ms | 124597 | 2560 | 2.10387e+06 | 91077.1 | 0.0356533 | 4(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2963.77 | 0.190404 | 4352.9ms | 136037 | 2560 | 1.77834e+07 | 43773.6 | 0.966856 | 1(Win) | true |
| Glaze | 1363.14 | 0.0908914 | 9499.66ms | 136076 | 4890 | 3.66132e+07 | 95201 | 0.0838604 | 2(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11033.1 | 0.276482 | 1164.76ms | 136037 | 1280 | 1.35288e+06 | 11758.7 | 0.344333 | 1(Win) | true |
| Glaze | 2989.42 | 0.107166 | 4315.25ms | 136076 | 4890 | 1.05831e+07 | 43410.4 | 0.0058679 | 2(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1564.4 | 0.0792122 | 5752.04ms | 94653 | 4890 | 1.02157e+07 | 57701.5 | 0.0689454 | 1(Win) | true |
| Jsonifier | 1530.85 | 0.0757851 | 5929.24ms | 94653 | 320 | 639032 | 58966.1 | 0.0593542 | 2(Loss) | true |
| simdjson (ondemand) | 1490.57 | 0.078032 | 6028.74ms | 94653 | 4890 | 1.092e+07 | 60559.7 | 0.0721992 | 3(Loss) | true |
| Glaze | 1407.44 | 0.0437145 | 6463.61ms | 94653 | 1280 | 1.00616e+06 | 64136.3 | 0.166029 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2022.7 | 0.0506733 | 5419.17ms | 94653 | 1280 | 654601 | 44627.6 | 0.00749724 | 1(Win) | true |
| Jsonifier | 1970.8 | 0.0394061 | 5551.07ms | 94653 | 2560 | 833976 | 45802.9 | 0.0555413 | 2(Loss) | true |
| simdjson (ondemand) | 1870.12 | 0.0317946 | 5731.46ms | 94653 | 4890 | 1.15172e+06 | 48268.7 | 0.0408205 | 3(Loss) | true |
| Glaze | 1779.66 | 0.110247 | 6023.28ms | 94653 | 160 | 500323 | 50722.2 | 0.0112266 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1877 | 0.0739192 | 6311.58ms | 124597 | 4890 | 1.0708e+07 | 63305.7 | 0.19076 | 1(Win) | true |
| Jsonifier (two-stage) | 1763.5 | 0.12247 | 6700.28ms | 124597 | 1280 | 8.71636e+06 | 67380.4 | 0.072972 | 2(Loss) | true |
| Jsonifier | 1697.77 | 0.0658734 | 6988.53ms | 124597 | 4890 | 1.03941e+07 | 69988.9 | 0.0292392 | 3(Loss) | true |
| Glaze | 1576.65 | 0.0830797 | 7507.49ms | 124597 | 2560 | 1.00364e+07 | 75365.7 | 0.105225 | 4(Loss) | true |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2330.76 | 0.0485985 | 6001ms | 124597 | 2560 | 1.57147e+06 | 50981.3 | 0.00653077 | 1(Win) | true |
| Jsonifier (two-stage) | 2175.52 | 0.0304778 | 6454.47ms | 124597 | 4890 | 1.35508e+06 | 54619 | 0.0521918 | 2(Loss) | true |
| Jsonifier | 2131.46 | 0.0329327 | 6554.73ms | 124597 | 2560 | 862890 | 55748.1 | 0.00218832 | 3(Loss) | true |
| Glaze | 1939.83 | 0.0399604 | 7112.86ms | 124597 | 2560 | 1.53386e+06 | 61255.3 | 0.024465 | 4(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 370.85 | 0.243644 | 8732.75ms | 2251027 | 80 | 1.59136e+10 | 5.78872e+06 | 0.407136 | 1(Win) | true |
| Jsonifier (two-stage) | 327.111 | 0.352795 | 9842.8ms | 2251027 | 80 | 4.2885e+10 | 6.56275e+06 | 0.127558 | 2(Loss) | true |
| Glaze | 250.303 | 0.592185 | 6002.4ms | 2251027 | 30 | 7.73869e+10 | 8.57661e+06 | 0.173057 | 3(Loss) | true |
| simdjson (ondemand) | 208.805 | 0.649154 | 7024.77ms | 2251027 | 30 | 1.33628e+11 | 1.02811e+07 | 0.366061 | 4(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 536.188 | 0.388812 | 8897.91ms | 2251027 | 80 | 1.93864e+10 | 4.00372e+06 | 0.00464203 | 1(Win) | true |
| Jsonifier (two-stage) | 424.925 | 0.804796 | 10541.1ms | 2251027 | 40 | 6.61254e+10 | 5.05206e+06 | 0.041048 | 2(Loss) | true |
| Glaze | 317.619 | 0.581187 | 6106.86ms | 2251027 | 40 | 6.17221e+10 | 6.75887e+06 | 0.197333 | 3(Loss) | true |
| simdjson (ondemand) | 247.877 | 0.537273 | 7386.94ms | 2251027 | 40 | 8.66042e+10 | 8.66053e+06 | 0.566826 | 4(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 841.685 | 0.172802 | 7349.87ms | 2090326 | 160 | 2.68006e+09 | 2.36845e+06 | 0.167904 | 1(Win) | true |
| Glaze | 696.097 | 0.143932 | 8878.63ms | 2090234 | 80 | 1.35912e+09 | 2.86369e+06 | 0.0528414 | 2(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1234.72 | 0.177767 | 5015.18ms | 2090234 | 40 | 3.29471e+08 | 1.61446e+06 | 0.0436359 | 1(Win) | true |
| Jsonifier | 1106.38 | 0.125839 | 5585.22ms | 2090326 | 160 | 8.22559e+08 | 1.80181e+06 | 0.00194739 | 2(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 773.54 | 0.307175 | 9973.83ms | 5373214 | 30 | 1.24221e+10 | 6.62448e+06 | 0.170587 | 1(Win) | true |
| Jsonifier (two-stage) | 635.065 | 0.300735 | 5651.45ms | 5373214 | 30 | 1.76653e+10 | 8.06893e+06 | 0.0595493 | 2(Loss) | true |
| Glaze | 494.551 | 0.495837 | 7177.28ms | 5373214 | 30 | 7.91856e+10 | 1.03615e+07 | 1.03843 | 3(Loss) | true |
| simdjson (ondemand) | 419.011 | 0.319626 | 8570.29ms | 5373214 | 30 | 4.58378e+10 | 1.22295e+07 | 0.108554 | 4(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1088.52 | 0.275985 | 10035.6ms | 5373214 | 80 | 1.35039e+10 | 4.70758e+06 | 0.0142819 | 1(Win) | true |
| Jsonifier (two-stage) | 936.584 | 0.223595 | 5376.57ms | 5373214 | 40 | 5.98629e+09 | 5.47126e+06 | 0.344973 | 2(Loss) | true |
| Glaze | 636.944 | 0.515036 | 7042.53ms | 5373214 | 40 | 6.86754e+10 | 8.04513e+06 | 0.135337 | 3(Loss) | true |
| simdjson (ondemand) | 529.157 | 0.372255 | 8220.5ms | 5373214 | 40 | 5.19806e+10 | 9.68389e+06 | 0.731789 | 4(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1643.7 | 0.611711 | 5813.35ms | 6661989 | 80 | 4.47243e+10 | 3.86528e+06 | 0.0016082 | 1(Win) | true |
| Glaze | 870.447 | 0.232847 | 5106.34ms | 6661897 | 40 | 1.15535e+10 | 7.29887e+06 | 0.444119 | 2(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3162.12 | 0.249736 | 6243.64ms | 6661989 | 30 | 7.55324e+08 | 2.00921e+06 | 0.119293 | 1(Win) | true |
| Glaze | 2458.32 | 0.0864435 | 8009.59ms | 6661897 | 160 | 7.98553e+08 | 2.5844e+06 | 0.0663838 | 2(Loss) | true |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9683.37 | 0.0576748 | 5657.21ms | 2251027 | 1280 | 2.09262e+07 | 221694 | 0.0522561 | 1(Win) | true |
| Jsonifier (two-stage) | 5363.37 | 0.12034 | 5075.53ms | 2251027 | 320 | 7.42433e+07 | 400260 | 0.145293 | 2(Loss) | true |
| simdjson (ondemand) | 4169.24 | 0.0584739 | 6571.37ms | 2251027 | 640 | 5.80165e+07 | 514901 | 0.0669683 | 3(Loss) | true |
| Jsonifier | 1398.76 | 0.0456242 | 9675.05ms | 2251027 | 320 | 1.56898e+08 | 1.53475e+06 | 0.00946781 | 4(Loss) | true |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9665.65 | 0.0566317 | 5659.33ms | 2251027 | 1280 | 2.02502e+07 | 222101 | 0.0151263 | 1(Win) | true |
| Jsonifier (two-stage) | 5380.33 | 0.0971261 | 5064.37ms | 2251027 | 320 | 4.80581e+07 | 398999 | 0.000794964 | 2(Loss) | true |
| simdjson (ondemand) | 4112.76 | 0.101283 | 6598.27ms | 2251027 | 320 | 8.94373e+07 | 521973 | 0.0847225 | 3(Loss) | true |
| Jsonifier | 1399.78 | 0.0564143 | 9666.54ms | 2251027 | 160 | 1.19768e+08 | 1.53363e+06 | 0.0734614 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9483.66 | 0.137652 | 6887.59ms | 5373214 | 640 | 3.54049e+08 | 540329 | 0.530315 | 1(Win) | true |
| Jsonifier (two-stage) | 7268.51 | 0.150091 | 8995.58ms | 5373214 | 640 | 7.1658e+08 | 705000 | 0.19688 | 2(Loss) | true |
| simdjson (ondemand) | 5674.26 | 0.175162 | 5697.84ms | 5373214 | 320 | 8.00715e+08 | 903077 | 0.17511 | 3(Loss) | true |
| Jsonifier | 1778.91 | 0.179505 | 8977.05ms | 5373214 | 160 | 4.27792e+09 | 2.88058e+06 | 0.103308 | 4(Loss) | true |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9494.94 | 0.133268 | 6895.71ms | 5373214 | 640 | 3.31067e+08 | 539687 | 0.128186 | 1(Win) | true |
| Jsonifier (two-stage) | 7286.74 | 0.279354 | 8957.29ms | 5373214 | 160 | 6.17494e+08 | 703235 | 0.0520944 | 2(Loss) | true |
| simdjson (ondemand) | 5684.28 | 0.175698 | 5685.99ms | 5373214 | 320 | 8.02785e+08 | 901485 | 0.286304 | 3(Loss) | true |
| Jsonifier | 1767.54 | 0.276393 | 8983.31ms | 5373214 | 80 | 5.13658e+09 | 2.89911e+06 | 0.102259 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1360.98 | 0.0687644 | 8958.48ms | 500299 | 320 | 1.85965e+07 | 350572 | 0.0988031 | 1(Win) | true |
| Jsonifier (two-stage) | 1039.68 | 0.104159 | 5842.11ms | 500299 | 160 | 3.65569e+07 | 458911 | 0.0731599 | 2(Loss) | true |
| Glaze | 766.499 | 0.0774305 | 7893.75ms | 500299 | 160 | 3.7169e+07 | 622469 | 0.0456902 | 3(Loss) | true |
| simdjson (ondemand) | 614.662 | 0.131354 | 9846.48ms | 500299 | 80 | 8.31697e+07 | 776235 | 0.00582654 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1758.3 | 0.0435467 | 8774.01ms | 500299 | 640 | 8.93646e+06 | 271355 | 0.0621711 | 1(Win) | true |
| Jsonifier (two-stage) | 1266.25 | 0.058653 | 5761.15ms | 500299 | 640 | 3.12596e+07 | 376801 | 0.0841456 | 2(Loss) | true |
| Glaze | 874.878 | 0.0477592 | 7820.52ms | 500299 | 320 | 2.17085e+07 | 545359 | 0.00989068 | 3(Loss) | true |
| simdjson (ondemand) | 698.884 | 0.0558663 | 9597.43ms | 500299 | 320 | 4.65478e+07 | 682692 | 0.104255 | 4(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2593.12 | 0.133928 | 9376.78ms | 500299 | 2560 | 1.55452e+08 | 183996 | 0.284934 | 1(Win) | true |
| Glaze | 1063.04 | 0.16419 | 5729.55ms | 500299 | 640 | 3.47564e+08 | 448828 | 0.464937 | 2(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7098.19 | 0.0702549 | 6709.5ms | 500299 | 4890 | 1.0905e+07 | 67217.4 | 0.00709459 | 1(Win) | true |
| Glaze | 2341.33 | 0.0724184 | 5196.42ms | 500299 | 640 | 1.39383e+07 | 203782 | 0.0882761 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2463.77 | 0.153052 | 5665.78ms | 1151920 | 80 | 3.72573e+07 | 445884 | 0.0239021 | 1(Win) | true |
| Jsonifier (two-stage) | 2122.04 | 0.061114 | 6580.61ms | 1151920 | 640 | 6.40618e+07 | 517689 | 0.0236521 | 2(Loss) | true |
| Glaze | 1378.39 | 0.107724 | 5016.02ms | 1151920 | 160 | 1.17937e+08 | 796988 | 0.0173653 | 3(Loss) | true |
| simdjson (ondemand) | 1325.03 | 0.135009 | 5216.86ms | 1151920 | 80 | 1.00232e+08 | 829081 | 0.0746745 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3030.54 | 0.0908424 | 5535.41ms | 1151920 | 320 | 3.47002e+07 | 362495 | 0.0179643 | 1(Win) | true |
| Jsonifier (two-stage) | 2531.57 | 0.103995 | 6499.44ms | 1151920 | 320 | 6.5169e+07 | 433943 | 0.0597555 | 2(Loss) | true |
| Glaze | 1538.31 | 0.052985 | 10007.5ms | 1151920 | 640 | 9.16307e+07 | 714130 | 0.073301 | 3(Loss) | true |
| simdjson (ondemand) | 1499.03 | 0.0737757 | 5099.06ms | 1151920 | 320 | 9.35402e+07 | 732843 | 0.0315161 | 4(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3032.66 | 0.192786 | 5735.97ms | 1439562 | 640 | 4.87466e+08 | 452696 | 0.0354458 | 1(Win) | true |
| Glaze | 1052.09 | 0.248996 | 8205.07ms | 1439584 | 80 | 8.44581e+08 | 1.30492e+06 | 0.116161 | 2(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12475.6 | 0.124072 | 5627.53ms | 1439562 | 640 | 1.19307e+07 | 110045 | 0.0473909 | 1(Win) | true |
| Glaze | 3790.65 | 0.0407855 | 9242.71ms | 1439584 | 1280 | 2.79298e+07 | 362179 | 0.0010397 | 2(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4617.59 | 0.123731 | 5250.49ms | 500299 | 640 | 1.04609e+07 | 103327 | 0.0131936 | 1(Win) | true |
| Jsonifier (two-stage) | 3089.65 | 0.0576844 | 7886.03ms | 500299 | 1280 | 1.01571e+07 | 154426 | 0.0509197 | 2(Loss) | true |
| simdjson (ondemand) | 2429.82 | 0.0459525 | 5004.89ms | 500299 | 1280 | 1.04217e+07 | 196361 | 0.0439737 | 3(Loss) | true |
| Jsonifier | 1771.94 | 0.0828679 | 6855.94ms | 500299 | 320 | 1.59326e+07 | 269266 | 0.0425585 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4690.03 | 0.0449509 | 5202.17ms | 500299 | 2560 | 5.35334e+06 | 101731 | 0.00665619 | 1(Win) | true |
| Jsonifier (two-stage) | 3107.25 | 0.0551011 | 7837.62ms | 500299 | 1280 | 9.16299e+06 | 153551 | 0.0236627 | 2(Loss) | true |
| simdjson (ondemand) | 2443.27 | 0.0332323 | 9981.64ms | 500299 | 2560 | 1.07815e+07 | 195281 | 0.0397403 | 3(Loss) | true |
| Jsonifier | 1783.06 | 0.047984 | 6818.43ms | 500299 | 640 | 1.05511e+07 | 267586 | 0.00969644 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 6612.67 | 0.0481599 | 8493.5ms | 1151920 | 1280 | 8.19357e+06 | 166129 | 0.0425317 | 1(Win) | true |
| Jsonifier (two-stage) | 5483.22 | 0.0833073 | 5105.32ms | 1151920 | 640 | 1.78287e+07 | 200349 | 0.0143567 | 2(Loss) | true |
| simdjson (ondemand) | 4519.17 | 0.0514765 | 6197.18ms | 1151920 | 1280 | 2.00426e+07 | 243088 | 0.00602602 | 3(Loss) | true |
| Jsonifier | 2007.79 | 0.0421815 | 6954.66ms | 1151920 | 320 | 1.70453e+07 | 547148 | 0.077821 | 4(Loss) | true |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 6645.7 | 0.0377823 | 8456.41ms | 1151920 | 2560 | 9.98575e+06 | 165303 | 0.000848116 | 1(Win) | true |
| Jsonifier (two-stage) | 5522.29 | 0.0516297 | 5075.63ms | 1151920 | 1280 | 1.35026e+07 | 198932 | 0.0762663 | 2(Loss) | true |
| simdjson (ondemand) | 4548.3 | 0.043951 | 6160.19ms | 1151920 | 1280 | 1.44243e+07 | 241531 | 0.0208958 | 3(Loss) | true |
| Jsonifier | 2012.01 | 0.0359402 | 6934.92ms | 1151920 | 640 | 2.46447e+07 | 545998 | 0.0779243 | 4(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1810.91 | 0.189886 | 2949.25ms | 56369 | 2560 | 8.13417e+06 | 29685.5 | 0.38128 | 1(Win) | true |
| Jsonifier (two-stage) | 1378.74 | 0.112897 | 3877.06ms | 56369 | 4890 | 9.4753e+06 | 38990.5 | 0.258902 | 2(Loss) | true |
| Glaze | 970.992 | 0.124728 | 5508.99ms | 56369 | 2560 | 1.22073e+07 | 55363.6 | 0.0962819 | 3(Loss) | true |
| simdjson (ondemand) | 815.754 | 0.159907 | 6602.88ms | 56369 | 2560 | 2.84272e+07 | 65899.3 | 0.097641 | 4(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2382.94 | 0.0670629 | 2510.66ms | 56369 | 1280 | 292974 | 22559.4 | 0.00200863 | 1(Win) | true |
| Jsonifier (two-stage) | 1703.03 | 0.0359326 | 3424.8ms | 56369 | 4890 | 629103 | 31565.9 | 0.0377422 | 2(Loss) | true |
| Glaze | 1609.69 | 0.0836282 | 3577.44ms | 56369 | 320 | 249605 | 33396.3 | 0.0131581 | 3(Loss) | true |
| simdjson (ondemand) | 1247.3 | 0.0305697 | 4569.79ms | 56369 | 4890 | 848854 | 43099.4 | 0.0260702 | 4(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2608.26 | 0.227248 | 2037.16ms | 56369 | 4890 | 1.07273e+07 | 20610.6 | 0.17907 | 1(Win) | true |
| Glaze | 1487.66 | 0.165385 | 3607.49ms | 56369 | 4890 | 1.74652e+07 | 36135.7 | 0.270863 | 2(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11240.3 | 0.0902782 | 505.94ms | 56369 | 40 | 745.682 | 4782.6 | 0.39394 | 1(Win) | true |
| Glaze | 2620.67 | 0.197563 | 2006.95ms | 56369 | 4890 | 8.03115e+06 | 20513 | 0.139845 | 2(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2211.71 | 0.176715 | 3586.58ms | 83958 | 2560 | 1.04774e+07 | 36202.1 | 0.201761 | 1(Win) | true |
| Jsonifier (two-stage) | 1849.18 | 0.195249 | 4311.71ms | 83958 | 1280 | 9.14856e+06 | 43299.5 | 0.0498206 | 2(Loss) | true |
| Glaze | 1243.88 | 0.0768811 | 6419.91ms | 83958 | 4890 | 1.19762e+07 | 64370.1 | 0.0684168 | 3(Loss) | true |
| simdjson (ondemand) | 1177.47 | 0.113211 | 6813.58ms | 83958 | 4890 | 2.89807e+07 | 68000.7 | 0.0242863 | 4(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2763.94 | 0.0405895 | 3161.32ms | 83958 | 4890 | 676089 | 28969 | 0.0584338 | 1(Win) | true |
| Jsonifier (two-stage) | 2217.43 | 0.0251522 | 3884.55ms | 83958 | 40 | 3299.4 | 36108.7 | 0.0188054 | 2(Loss) | true |
| Glaze | 1898.09 | 0.0321997 | 4487.52ms | 83958 | 4890 | 902201 | 42183.7 | 0.0190307 | 3(Loss) | true |
| simdjson (ondemand) | 1780.61 | 0.0280595 | 4757.65ms | 83958 | 4890 | 778497 | 44967 | 0.0401963 | 4(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2980.84 | 0.387681 | 3025.78ms | 94370 | 1280 | 1.75368e+07 | 30192.2 | 0.169344 | 1(Win) | true |
| Glaze | 1190.84 | 0.155428 | 7620.31ms | 94370 | 2560 | 3.53233e+07 | 75575.5 | 0.401199 | 2(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11851.6 | 0.208669 | 788.005ms | 94370 | 40 | 10043.6 | 7593.77 | 0.367987 | 1(Win) | true |
| Glaze | 2676.44 | 0.126557 | 3339.91ms | 94370 | 4890 | 8.85599e+06 | 33626.1 | 0.260914 | 2(Loss) | true |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1858.45 | 0.304765 | 2857.84ms | 56369 | 1280 | 9.94766e+06 | 28926.1 | 0.129281 | 1(Win) | true |
| simdjson (ondemand) | 1675.02 | 0.18428 | 3188.53ms | 56369 | 2560 | 8.95437e+06 | 32093.7 | 0.0255923 | 2(Loss) | true |
| Jsonifier | 1434.94 | 0.164263 | 3714.26ms | 56369 | 2560 | 9.69462e+06 | 37463.2 | 0.0973003 | 3(Loss) | true |
| Glaze | 1152.06 | 0.148574 | 4601.56ms | 56369 | 2560 | 1.23042e+07 | 46662.2 | 0.143015 | 4(Loss) | true |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2114.91 | 0.0453974 | 2735.73ms | 56369 | 1280 | 170439 | 25418.5 | 0.0496226 | 1(Win) | true |
| simdjson (ondemand) | 1935.04 | 0.0358897 | 2957.57ms | 56369 | 40 | 3976.51 | 27781.2 | 0.096351 | 2(Loss) | true |
| Jsonifier | 1590.33 | 0.0235088 | 3625.83ms | 56369 | 30 | 1894.48 | 33802.9 | 0.0181477 | 3(Loss) | true |
| Glaze | 1278.34 | 0.0283209 | 4458.41ms | 56369 | 4890 | 693608 | 42052.8 | 0.0863087 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2375.01 | 0.130022 | 3336.89ms | 83958 | 4890 | 9.39589e+06 | 33712.9 | 0.0520719 | 1(Win) | true |
| simdjson (ondemand) | 2340.94 | 0.186051 | 3382.38ms | 83958 | 2560 | 1.03669e+07 | 34203.6 | 0.117934 | 2(Loss) | true |
| Jsonifier | 1764.66 | 0.138519 | 4516.53ms | 83958 | 2560 | 1.01126e+07 | 45373.5 | 0.0438533 | 3(Loss) | true |
| Glaze | 1429.99 | 0.112413 | 5583.56ms | 83958 | 2560 | 1.01422e+07 | 55992.2 | 0.124659 | 4(Loss) | true |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2680.3 | 0.133845 | 3166.18ms | 83958 | 640 | 1.02316e+06 | 29873 | 0.0121937 | 1(Win) | true |
| Jsonifier (two-stage) | 2665.36 | 0.0262796 | 3203.88ms | 83958 | 4890 | 304760 | 30040.4 | 0.00427597 | 2(Loss) | true |
| Jsonifier | 1917.83 | 0.035725 | 4382.75ms | 83958 | 4890 | 1.08783e+06 | 41749.6 | 0.0365419 | 3(Loss) | true |
| Glaze | 1553.28 | 0.0274832 | 5388.5ms | 83958 | 4890 | 981448 | 51548 | 0.000799685 | 4(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 671.154 | 0.094084 | 7576.35ms | 53331 | 2560 | 1.30133e+07 | 75780.6 | 0.0187786 | 1(Win) | true |
| Jsonifier (two-stage) | 651.119 | 0.0663719 | 7860.67ms | 53331 | 4890 | 1.31437e+07 | 78112.3 | 0.00636784 | 2(Loss) | true |
| simdjson (ondemand) | 644.906 | 0.183974 | 7946.1ms | 53331 | 320 | 6.73641e+06 | 78864.8 | 0.138406 | 3(Loss) | true |
| Glaze | 641.602 | 0.0932649 | 7905.71ms | 53331 | 2560 | 1.39928e+07 | 79270.9 | 0.0610807 | 4(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1562.89 | 0.0515289 | 4810.6ms | 53331 | 2560 | 719857 | 32542.6 | 0.0220696 | 1(Win) | true |
| Jsonifier (two-stage) | 1463.48 | 0.0459912 | 5040.48ms | 53331 | 2560 | 653995 | 34753 | 0.0214088 | 2(Loss) | true |
| simdjson (ondemand) | 1419.93 | 0.020872 | 5145.42ms | 53331 | 160 | 8942.74 | 35818.9 | 0.0469945 | 3(Loss) | true |
| Glaze | 1405.32 | 0.0598568 | 5177.82ms | 53331 | 2560 | 1.20136e+06 | 36191.2 | 0.034231 | 4(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2364.59 | 0.209004 | 2367.07ms | 58581 | 4890 | 1.19239e+07 | 23626.5 | 0.241357 | 1(Win) | true |
| Glaze | 1922.8 | 0.150883 | 2890.84ms | 58581 | 4890 | 9.39801e+06 | 29055.1 | 0.223189 | 2(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8441.07 | 0.173094 | 643.627ms | 58581 | 4890 | 641785 | 6618.49 | 0.964223 | 1(Win) | true |
| Glaze | 4328.54 | 0.102306 | 1292.41ms | 58581 | 4890 | 852595 | 12906.7 | 0.26505 | 2(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 770.439 | 0.0634528 | 8067.11ms | 65103 | 4890 | 1.2786e+07 | 80586.6 | 0.0275944 | 1(Win) | true |
| Glaze | 753.381 | 0.0634425 | 8238.64ms | 65103 | 4890 | 1.33672e+07 | 82411.2 | 0.146344 | 2(Loss) | true |
| Jsonifier | 737.264 | 0.101214 | 8427.56ms | 65103 | 4890 | 3.55258e+07 | 84212.8 | 0.208499 | 3(Loss) | true |
| Jsonifier (two-stage) | 708.838 | 0.099638 | 8767.36ms | 65103 | 4890 | 3.72449e+07 | 87589.9 | 0.22629 | 4(Loss) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1726.1 | 0.0577697 | 5151.37ms | 65103 | 2560 | 1.10538e+06 | 35969.6 | 0.0019559 | 1(Win) | true |
| simdjson (ondemand) | 1674.91 | 0.0396467 | 5262.93ms | 65103 | 4890 | 1.05619e+06 | 37068.8 | 0.0549778 | 2(Loss) | true |
| Glaze | 1594.27 | 0.0569825 | 5455.61ms | 65103 | 1280 | 630336 | 38943.9 | 0.0073348 | 3(Loss) | true |
| Jsonifier (two-stage) | 1579.6 | 0.0514404 | 5493.85ms | 65103 | 2560 | 1.04654e+06 | 39305.5 | 0.0205534 | 4(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2369.74 | 0.165302 | 3170.35ms | 78778 | 4890 | 1.34299e+07 | 31703.3 | 0.446516 | 1(Win) | true |
| Glaze | 1306.81 | 0.18728 | 5729.08ms | 78778 | 1280 | 1.48379e+07 | 57489.9 | 0.0165614 | 2(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9401.25 | 0.153678 | 844.401ms | 78778 | 30 | 4524.64 | 7991.33 | 0.53933 | 1(Win) | true |
| Glaze | 3734.21 | 0.275713 | 2072.9ms | 78778 | 30 | 92309.8 | 20119 | 0.311786 | 2(Loss) | true |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5446.95 | 0.278596 | 957.277ms | 53331 | 160 | 108274 | 9337.41 | 0.12707 | 1(Win) | true |
| Glaze | 4087.32 | 0.221103 | 1213.85ms | 53331 | 4890 | 3.70151e+06 | 12443.4 | 0.122439 | 2(Loss) | true |
| simdjson (ondemand) | 4000.53 | 0.157356 | 1265.11ms | 53331 | 4890 | 1.95704e+06 | 12713.4 | 0.135833 | 3(Loss) | true |
| Jsonifier | 3443.56 | 0.281114 | 1502.49ms | 53331 | 640 | 1.10329e+06 | 14769.7 | 0.283948 | 4(Loss) | true |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5601.43 | 0.0795312 | 952.132ms | 53331 | 30 | 1564.44 | 9079.9 | 0.0861968 | 1(Win) | true |
| Glaze | 4665.33 | 0.0393063 | 1147.04ms | 53331 | 4890 | 89790.3 | 10901.8 | 0.00864342 | 2(Loss) | true |
| simdjson (ondemand) | 4402.58 | 0.1073 | 1222.39ms | 53331 | 80 | 12292.4 | 11552.4 | 0.857767 | 3(Loss) | true |
| Jsonifier | 3553.08 | 0.0180765 | 1504.43ms | 53331 | 160 | 1071.27 | 14314.5 | 0.0504115 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5442.57 | 0.326462 | 1148.83ms | 65103 | 640 | 887647 | 11407.7 | 0.228108 | 1(Win) | true |
| simdjson (ondemand) | 4593.86 | 0.129282 | 1368.39ms | 65103 | 320 | 97695.1 | 13515.2 | 0.941847 | 2(Loss) | true |
| Glaze | 4512.27 | 0.288934 | 1471.77ms | 65103 | 30 | 47416.7 | 13759.6 | 0.219967 | 3(Loss) | true |
| Jsonifier | 3055.84 | 0.121888 | 2027.29ms | 65103 | 4890 | 2.99896e+06 | 20317.5 | 0.00958797 | 4(Loss) | true |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5667.3 | 0.0683922 | 1141.77ms | 65103 | 1280 | 71857.7 | 10955.3 | 0.0791298 | 1(Win) | true |
| simdjson (ondemand) | 4844.97 | 0.0652947 | 1333.28ms | 65103 | 2560 | 179232 | 12814.7 | 0.29496 | 2(Loss) | true |
| Glaze | 4709.23 | 0.0404345 | 1357.84ms | 65103 | 2560 | 72752.4 | 13184.1 | 0.0245265 | 3(Loss) | true |
| Jsonifier | 3142.81 | 0.0479733 | 2030.81ms | 65103 | 30 | 2694.55 | 19755.3 | 0.00067493 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1436.37 | 0.449979 | 779.483ms | 11812 | 640 | 797041 | 7842.57 | 1.04511 | 1(Win) | true |
| Jsonifier (two-stage) | 1218.25 | 0.0311494 | 982.585ms | 11812 | 40 | 331.846 | 9246.73 | 0.409364 | 2(Loss) | true |
| Glaze | 814.452 | 0.270575 | 1307.59ms | 11812 | 4890 | 6.84857e+06 | 13831.1 | 0.873278 | 3(Loss) | true |
| simdjson (ondemand) | 747.399 | 0.904408 | 1466.22ms | 11812 | 320 | 5.94594e+06 | 15072 | 0.307508 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1730.93 | 0.0235182 | 753.495ms | 11812 | 160 | 374.814 | 6507.94 | 0.0132548 | 1(Win) | true |
| Jsonifier (two-stage) | 1264.35 | 0.0334551 | 992.059ms | 11812 | 40 | 355.382 | 8909.55 | 0.00617353 | 2(Loss) | true |
| Glaze | 1032.46 | 0.128163 | 1237.82ms | 11812 | 640 | 125143 | 10910.6 | 0.0273741 | 3(Loss) | true |
| simdjson (ondemand) | 884.328 | 0.130341 | 1386.68ms | 11812 | 640 | 176425 | 12738.3 | 0.0818088 | 4(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6804.3 | 0.253608 | 167.128ms | 11812 | 4890 | 86201.8 | 1655.54 | 0.23687 | 1(Win) | true |
| Glaze | 1599.34 | 0.212616 | 690.03ms | 11812 | 4890 | 1.09664e+06 | 7043.39 | 0.101267 | 2(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8286.19 | 0.142641 | 149.46ms | 11812 | 30 | 112.809 | 1359.47 | 0.251914 | 1(Win) | true |
| Glaze | 1595.33 | 0.22481 | 663.307ms | 11812 | 4890 | 1.23222e+06 | 7061.13 | 0.202652 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2535.95 | 0.289722 | 1028.63ms | 25388 | 40 | 30605.4 | 9547.45 | 0.492459 | 1(Win) | true |
| Jsonifier (two-stage) | 1980.52 | 0.307327 | 1205.94ms | 25388 | 2560 | 3.61358e+06 | 12225 | 0.775481 | 2(Loss) | true |
| simdjson (ondemand) | 1535.42 | 0.250786 | 1550.4ms | 25388 | 4890 | 7.64755e+06 | 15768.9 | 0.030101 | 3(Loss) | true |
| Glaze | 1378.95 | 0.316301 | 1727.74ms | 25388 | 2560 | 7.89594e+06 | 17558.2 | 0.104602 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2646.06 | 0.145505 | 1016.92ms | 25388 | 30 | 5317.87 | 9150.17 | 0.036807 | 1(Win) | true |
| Jsonifier (two-stage) | 2194.06 | 0.020018 | 1211.78ms | 25388 | 80 | 390.382 | 11035.2 | 0.035895 | 2(Loss) | true |
| simdjson (ondemand) | 1759.33 | 0.0451076 | 1470.75ms | 25388 | 4890 | 188439 | 13762 | 0.0429255 | 3(Loss) | true |
| Glaze | 1624.42 | 0.0433414 | 1630.38ms | 25388 | 160 | 6677.11 | 14905 | 0.0170216 | 4(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11070 | 0.18318 | 273.012ms | 31235 | 4890 | 118810 | 2690.88 | 0.27737 | 1(Win) | true |
| Glaze | 2687.59 | 0.214956 | 1097.23ms | 31235 | 2560 | 1.4531e+06 | 11083.5 | 0.103212 | 2(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13386.4 | 0.0688133 | 232.516ms | 31235 | 80 | 187.582 | 2225.25 | 0.26332 | 1(Win) | true |
| Glaze | 3148.1 | 0.338721 | 943.565ms | 31235 | 640 | 657430 | 9462.21 | 0.108956 | 2(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1854.13 | 0.0688288 | 669.618ms | 11812 | 80 | 1398.94 | 6075.52 | 0.334005 | 1(Win) | true |
| Jsonifier | 1295.6 | 0.191997 | 808.942ms | 11812 | 4890 | 1.36271e+06 | 8694.66 | 0.189348 | 2(Loss) | true |
| simdjson (ondemand) | 1065.02 | 0.227115 | 1013.49ms | 11812 | 4890 | 2.82187e+06 | 10577.1 | 1.65542 | 3(Loss) | true |
| Glaze | 967.111 | 0.576866 | 1053.74ms | 11812 | 1280 | 5.77902e+06 | 11647.9 | 0.494942 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1952.02 | 0.0338391 | 688.865ms | 11812 | 80 | 305.075 | 5770.84 | 0.0231823 | 1(Win) | true |
| Jsonifier | 1613.22 | 0.0157859 | 815.912ms | 11812 | 320 | 388.82 | 6982.82 | 0.0671734 | 2(Loss) | true |
| simdjson (ondemand) | 1283.2 | 0.0251021 | 991.574ms | 11812 | 80 | 388.48 | 8778.66 | 0.0229302 | 3(Loss) | true |
| Glaze | 1250.69 | 0.0299304 | 1025.85ms | 11812 | 80 | 581.378 | 9006.84 | 0.0317915 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3295.34 | 0.112388 | 784.821ms | 25388 | 30 | 2045.6 | 7347.3 | 0.309002 | 1(Win) | true |
| simdjson (ondemand) | 2348.03 | 0.188304 | 1085.08ms | 25388 | 80 | 30161.7 | 10311.6 | 0.651426 | 2(Loss) | true |
| Jsonifier | 1905.71 | 0.357784 | 1235.99ms | 25388 | 2560 | 5.28962e+06 | 12704.9 | 1.46064 | 3(Loss) | true |
| Glaze | 1884.34 | 0.252061 | 1408.62ms | 25388 | 30 | 31468.2 | 12849 | 0.590805 | 4(Loss) | true |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3442.51 | 0.0245023 | 793.762ms | 25388 | 80 | 237.58 | 7033.2 | 0.018125 | 1(Win) | true |
| simdjson (ondemand) | 2480.33 | 0.0411698 | 1084.26ms | 25388 | 4890 | 78977.8 | 9761.57 | 0.0394637 | 2(Loss) | true |
| Jsonifier | 2201.99 | 0.0275469 | 1233.61ms | 25388 | 40 | 366.974 | 10995.5 | 0.00810874 | 3(Loss) | true |
| Glaze | 1979.29 | 0.0421923 | 1368.66ms | 25388 | 30 | 799.145 | 12232.6 | 0.0400729 | 4(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1762.97 | 0.112026 | 5837.78ms | 108313 | 2560 | 1.10294e+07 | 58591.7 | 0.0626383 | 1(Win) | true |
| Jsonifier (two-stage) | 1394.47 | 0.0869617 | 7382.75ms | 108313 | 2560 | 1.06229e+07 | 74075.2 | 0.052612 | 2(Loss) | true |
| Glaze | 1254.69 | 0.0625185 | 8208.77ms | 108313 | 4890 | 1.29543e+07 | 82327.3 | 0.107035 | 3(Loss) | true |
| simdjson (ondemand) | 948.311 | 0.0674758 | 5549.47ms | 108313 | 2560 | 1.38291e+07 | 108926 | 0.0608535 | 4(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2236.07 | 0.0281065 | 5284.97ms | 108313 | 4890 | 824354 | 46195 | 0.0447795 | 1(Win) | true |
| Jsonifier (two-stage) | 1666.75 | 0.0384011 | 6880.88ms | 108313 | 2560 | 1.44994e+06 | 61974.2 | 0.0196851 | 2(Loss) | true |
| Glaze | 1488.31 | 0.0333831 | 7612.12ms | 108313 | 2560 | 1.37426e+06 | 69404.5 | 0.00412004 | 3(Loss) | true |
| simdjson (ondemand) | 1076.5 | 0.0319446 | 5229ms | 108313 | 2560 | 2.4053e+06 | 95954.7 | 0.0367031 | 4(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2921.19 | 0.150395 | 3571.18ms | 108313 | 4890 | 1.38298e+07 | 35360.6 | 0.271952 | 1(Win) | true |
| Glaze | 1158.65 | 0.101069 | 8918.56ms | 108313 | 4890 | 3.97006e+07 | 89151.2 | 0.00645414 | 2(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10703.1 | 0.0542999 | 995.782ms | 108313 | 80 | 2197.01 | 9651 | 0.283414 | 1(Win) | true |
| Glaze | 2478.23 | 0.109871 | 4150.39ms | 108313 | 4890 | 1.02554e+07 | 41681.1 | 0.0602906 | 2(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2510.5 | 0.0707702 | 6963.26ms | 183677 | 4890 | 1.19234e+07 | 69774.3 | 0.0498159 | 1(Win) | true |
| Jsonifier (two-stage) | 2155.97 | 0.083031 | 8096.97ms | 183677 | 2560 | 1.16505e+07 | 81247.7 | 0.088551 | 2(Loss) | true |
| Glaze | 1618.01 | 0.0920944 | 5518.73ms | 183677 | 1280 | 1.2724e+07 | 108261 | 0.0706943 | 3(Loss) | true |
| simdjson (ondemand) | 1543.77 | 0.0623274 | 5784.32ms | 183677 | 2560 | 1.28039e+07 | 113468 | 0.0499537 | 4(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3053.83 | 0.0164931 | 6423.11ms | 183677 | 40 | 3580 | 57360.1 | 0.0103741 | 1(Win) | true |
| Jsonifier (two-stage) | 2539.85 | 0.0580812 | 7601.24ms | 183677 | 30 | 48137.8 | 68967.9 | 0.0150289 | 2(Loss) | true |
| Glaze | 1830.25 | 0.0340349 | 5226.51ms | 183677 | 2560 | 2.7163e+06 | 95707.2 | 0.0137914 | 3(Loss) | true |
| simdjson (ondemand) | 1740.04 | 0.0344593 | 5475.48ms | 183677 | 1280 | 1.54033e+06 | 100669 | 0.120598 | 4(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3251.87 | 0.17643 | 6259.78ms | 213963 | 2560 | 3.13758e+07 | 62748.9 | 0.151496 | 1(Win) | true |
| Glaze | 1153.72 | 0.054094 | 9018.95ms | 213963 | 2560 | 2.34323e+07 | 176864 | 0.138565 | 2(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12525.8 | 0.31154 | 1598.09ms | 213963 | 2560 | 6.59378e+06 | 16290.5 | 0.426039 | 1(Win) | true |
| Glaze | 2886.13 | 0.0643693 | 7059.43ms | 213963 | 4890 | 1.01277e+07 | 70700.5 | 0.0043597 | 2(Loss) | true |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2834.19 | 0.150917 | 3634.06ms | 108313 | 2560 | 7.74498e+06 | 36446.2 | 0.242713 | 1(Win) | true |
| simdjson (ondemand) | 2362.95 | 0.100045 | 4350.64ms | 108313 | 4890 | 9.353e+06 | 43714.6 | 0.180898 | 2(Loss) | true |
| Glaze | 2225.42 | 0.103366 | 4612ms | 108313 | 4890 | 1.12564e+07 | 46416.1 | 0.455856 | 3(Loss) | true |
| Jsonifier | 1889.86 | 0.100391 | 5458.78ms | 108313 | 2560 | 7.70779e+06 | 54657.5 | 0.0724986 | 4(Loss) | true |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2873.54 | 0.154301 | 3583.77ms | 108313 | 2560 | 7.87592e+06 | 35947 | 0.568373 | 1(Win) | true |
| simdjson (ondemand) | 2444.71 | 0.104088 | 4209ms | 108313 | 4890 | 9.45844e+06 | 42252.6 | 0.00559829 | 2(Loss) | true |
| Glaze | 2331.16 | 0.0588338 | 4440.56ms | 108313 | 4890 | 3.32338e+06 | 44310.8 | 0.119091 | 3(Loss) | true |
| Jsonifier | 1921.18 | 0.0552622 | 5376.82ms | 108313 | 4890 | 4.31707e+06 | 53766.5 | 0.0316984 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4101.33 | 0.100979 | 4251.37ms | 183677 | 4890 | 9.09563e+06 | 42710.1 | 0.121848 | 1(Win) | true |
| simdjson (ondemand) | 3593.18 | 0.181356 | 4840.73ms | 183677 | 1280 | 1.00052e+07 | 48750.1 | 0.0326319 | 2(Loss) | true |
| Glaze | 3016.19 | 0.11055 | 5786.26ms | 183677 | 2560 | 1.05523e+07 | 58075.9 | 0.0640777 | 3(Loss) | true |
| Jsonifier | 2083.76 | 0.0540649 | 8387.37ms | 183677 | 4890 | 1.01008e+07 | 84063.5 | 0.0767304 | 4(Loss) | true |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4151.69 | 0.102439 | 4209.76ms | 183677 | 4890 | 9.13484e+06 | 42192 | 0.0684357 | 1(Win) | true |
| simdjson (ondemand) | 3710.73 | 0.0934141 | 4705.91ms | 183677 | 4890 | 9.5088e+06 | 47205.9 | 0.0543155 | 2(Loss) | true |
| Glaze | 3113.63 | 0.0839398 | 5619.15ms | 183677 | 2560 | 5.70888e+06 | 56258.4 | 0.0318837 | 3(Loss) | true |
| Jsonifier | 2105.45 | 0.0441217 | 8317.67ms | 183677 | 4890 | 6.58919e+06 | 83197.3 | 0.00956328 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 416.963 | 0.223389 | 6330.03ms | 1834197 | 40 | 3.51302e+09 | 4.19516e+06 | 0.033891 | 1(Win) | true |
| Jsonifier (two-stage) | 321.317 | 0.420144 | 8332.42ms | 1834197 | 40 | 2.09258e+10 | 5.44393e+06 | 1.4881 | 2(Loss) | true |
| Glaze | 223.308 | 0.265461 | 5504.73ms | 1834197 | 30 | 1.29719e+10 | 7.83323e+06 | 0.179312 | 3(Loss) | true |
| simdjson (ondemand) | 220.998 | 0.11973 | 5766.24ms | 1834197 | 40 | 3.59236e+09 | 7.91511e+06 | 0.0778715 | 4(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 547.169 | 0.267278 | 6430.11ms | 1834197 | 80 | 5.8407e+09 | 3.19687e+06 | 0.428374 | 1(Win) | true |
| Jsonifier (two-stage) | 394.566 | 0.48772 | 8182.98ms | 1834197 | 40 | 1.87005e+10 | 4.43329e+06 | 0.804362 | 2(Loss) | true |
| Glaze | 268.554 | 0.296971 | 5343.98ms | 1834197 | 30 | 1.12248e+10 | 6.5135e+06 | 0.0943383 | 3(Loss) | true |
| simdjson (ondemand) | 261.884 | 0.187492 | 5398.84ms | 1834197 | 40 | 6.27334e+09 | 6.6794e+06 | 0.406486 | 4(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1097.6 | 0.582967 | 5140.92ms | 1922245 | 40 | 3.79207e+09 | 1.67018e+06 | 0.18541 | 1(Win) | true |
| Glaze | 469.917 | 0.137953 | 5577.28ms | 1833577 | 80 | 2.10819e+09 | 3.72116e+06 | 0.127101 | 2(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1645.91 | 0.263484 | 7028.69ms | 1922245 | 30 | 2.58368e+08 | 1.11379e+06 | 0.15416 | 1(Win) | true |
| Glaze | 673.236 | 0.143968 | 8082.57ms | 1833577 | 40 | 5.59312e+08 | 2.59736e+06 | 0.0129023 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1367.28 | 0.213234 | 7742.64ms | 7351818 | 40 | 4.78239e+09 | 5.12786e+06 | 0.136808 | 1(Win) | true |
| Jsonifier (two-stage) | 1113.08 | 0.103629 | 9392.45ms | 7351818 | 80 | 3.40874e+09 | 6.29897e+06 | 0.786151 | 2(Loss) | true |
| Glaze | 787.739 | 0.37071 | 6262.33ms | 7351818 | 30 | 3.266e+10 | 8.90046e+06 | 0.0486345 | 3(Loss) | true |
| simdjson (ondemand) | 675.417 | 0.19808 | 7271.85ms | 7351818 | 40 | 1.69117e+10 | 1.03806e+07 | 1.49277 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1665.46 | 0.196274 | 8037.91ms | 7351818 | 40 | 2.7309e+09 | 4.20978e+06 | 0.0329036 | 1(Win) | true |
| Jsonifier (two-stage) | 1301.84 | 0.203018 | 9878.88ms | 7351818 | 40 | 4.78189e+09 | 5.38562e+06 | 0.186489 | 2(Loss) | true |
| Glaze | 882.301 | 0.399307 | 6328.01ms | 7351818 | 40 | 4.02745e+10 | 7.94654e+06 | 0.0259347 | 3(Loss) | true |
| simdjson (ondemand) | 800.554 | 0.167115 | 6905.69ms | 7351818 | 40 | 8.56838e+09 | 8.75799e+06 | 0.141126 | 4(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1914.48 | 0.710594 | 7423.97ms | 10018896 | 40 | 5.03085e+10 | 4.99079e+06 | 0.516717 | 1(Win) | true |
| Glaze | 685.661 | 0.492634 | 9589.21ms | 9930228 | 30 | 1.38889e+11 | 1.38118e+07 | 0.858484 | 2(Loss) | true |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5322.71 | 0.257635 | 5545.7ms | 10018896 | 160 | 3.42218e+09 | 1.79509e+06 | 0.854123 | 1(Win) | true |
| Glaze | 2414.43 | 0.118898 | 5894.97ms | 9930228 | 80 | 1.73991e+09 | 3.92233e+06 | 0.491235 | 2(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9713.98 | 0.116294 | 9196.29ms | 1834197 | 320 | 1.40333e+07 | 180073 | 0.00601455 | 1(Win) | true |
| Jsonifier (two-stage) | 2552.29 | 0.0667166 | 8702.98ms | 1834197 | 640 | 1.33807e+08 | 685356 | 0.0270973 | 2(Loss) | true |
| simdjson (ondemand) | 2035.63 | 0.197846 | 5385.46ms | 1834197 | 80 | 2.31226e+08 | 859303 | 0.0295326 | 3(Loss) | true |
| Jsonifier | 1766.6 | 0.235101 | 6236.86ms | 1834197 | 320 | 1.7341e+09 | 990167 | 0.551796 | 4(Loss) | true |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 9727.14 | 0.0424046 | 9186.75ms | 1834197 | 2560 | 1.48863e+07 | 179829 | 0.00460679 | 1(Win) | true |
| Jsonifier (two-stage) | 2555.96 | 0.117936 | 8705.83ms | 1834197 | 160 | 1.04231e+08 | 684372 | 0.0668971 | 2(Loss) | true |
| simdjson (ondemand) | 2044.74 | 0.0839792 | 5399.57ms | 1834197 | 320 | 1.65162e+08 | 855476 | 0.0440299 | 3(Loss) | true |
| Jsonifier | 1762.82 | 0.266366 | 6243.15ms | 1834197 | 320 | 2.23556e+09 | 992291 | 0.244533 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8782.19 | 0.496564 | 5034.93ms | 7351818 | 80 | 1.25726e+09 | 798348 | 0.0270814 | 1(Win) | true |
| Jsonifier (two-stage) | 5408.58 | 0.292933 | 8128.21ms | 7351818 | 320 | 4.61434e+09 | 1.29632e+06 | 0.581321 | 2(Loss) | true |
| simdjson (ondemand) | 4488.57 | 0.564691 | 9843.08ms | 7351818 | 80 | 6.22423e+09 | 1.56202e+06 | 0.526066 | 3(Loss) | true |
| Jsonifier | 1716.02 | 0.557975 | 6006.14ms | 7351818 | 30 | 1.55918e+10 | 4.08575e+06 | 0.726751 | 4(Loss) | true |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8802.92 | 0.265185 | 5038ms | 7351818 | 320 | 1.42752e+09 | 796467 | 0.177793 | 1(Win) | true |
| Jsonifier (two-stage) | 5424.93 | 0.306669 | 8165.2ms | 7351818 | 320 | 5.02679e+09 | 1.29241e+06 | 0.153949 | 2(Loss) | true |
| simdjson (ondemand) | 4514.83 | 0.329047 | 9759.06ms | 7351818 | 320 | 8.3555e+09 | 1.55294e+06 | 0.238662 | 3(Loss) | true |
| Jsonifier | 1761.22 | 0.480894 | 6029.12ms | 7351818 | 30 | 1.09947e+10 | 3.9809e+06 | 0.731079 | 4(Loss) | true |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 818.967 | 0.161486 | 9670.79ms | 650573 | 320 | 4.7894e+08 | 757582 | 0.238059 | 1(Win) | true |
| Jsonifier (two-stage) | 695.43 | 0.175772 | 5640.31ms | 650573 | 320 | 7.86929e+08 | 892160 | 0.215454 | 2(Loss) | true |
| Glaze | 516.73 | 0.157625 | 7551.5ms | 650573 | 160 | 5.73106e+08 | 1.20069e+06 | 0.0794258 | 3(Loss) | true |
| simdjson (ondemand) | 466.218 | 0.284801 | 8263.78ms | 650573 | 80 | 1.14918e+09 | 1.33078e+06 | 0.358585 | 4(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1254.52 | 0.0370897 | 7616.72ms | 650573 | 640 | 2.15339e+07 | 494558 | 0.0358073 | 1(Win) | true |
| Jsonifier (two-stage) | 1016.11 | 0.0467178 | 9114.12ms | 650573 | 640 | 5.20784e+07 | 610599 | 0.027521 | 2(Loss) | true |
| Glaze | 733.003 | 0.0476925 | 6014.22ms | 650573 | 320 | 5.21472e+07 | 846429 | 0.0356252 | 3(Loss) | true |
| simdjson (ondemand) | 663.752 | 0.0553735 | 6559.59ms | 650573 | 320 | 8.57304e+07 | 934739 | 0.0468043 | 4(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 821.216 | 0.179336 | 9730.22ms | 657773 | 320 | 6.00511e+08 | 763868 | 0.126468 | 1(Win) | true |
| Glaze | 613.375 | 0.176672 | 6305.25ms | 642692 | 320 | 9.97327e+08 | 999256 | 0.40037 | 2(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 977.401 | 0.057976 | 7960.45ms | 642692 | 320 | 4.22967e+07 | 627090 | 0.0323453 | 1(Win) | true |
| Jsonifier | 970.842 | 0.038743 | 8203.48ms | 657773 | 640 | 4.0107e+07 | 646141 | 0.0665908 | 2(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1184.16 | 0.186788 | 5415.09ms | 1066167 | 320 | 8.23151e+08 | 858647 | 0.105998 | 1(Win) | true |
| Jsonifier (two-stage) | 1116.52 | 0.139989 | 5745.02ms | 1066167 | 320 | 5.20059e+08 | 910664 | 0.181415 | 2(Loss) | true |
| Glaze | 836.114 | 0.146427 | 7659.41ms | 1066167 | 160 | 5.07318e+08 | 1.21607e+06 | 0.148512 | 3(Loss) | true |
| simdjson (ondemand) | 748.365 | 0.219509 | 8536.9ms | 1066167 | 160 | 1.42315e+09 | 1.35866e+06 | 0.0312282 | 4(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1694.47 | 0.0442534 | 8967.69ms | 1066167 | 640 | 4.51291e+07 | 600055 | 0.0232548 | 1(Win) | true |
| Jsonifier (two-stage) | 1584.38 | 0.0509394 | 9492.9ms | 1066167 | 640 | 6.83943e+07 | 641750 | 0.0401298 | 2(Loss) | true |
| Glaze | 1183.36 | 0.0578947 | 6092.63ms | 1066167 | 320 | 7.9185e+07 | 859226 | 0.0598709 | 3(Loss) | true |
| simdjson (ondemand) | 1052.05 | 0.0602768 | 6750.71ms | 1066167 | 320 | 1.08601e+08 | 966476 | 0.21499 | 4(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1395.78 | 0.14563 | 5384.02ms | 1241040 | 320 | 4.87969e+08 | 847947 | 0.879594 | 1(Win) | true |
| Glaze | 875.207 | 0.174672 | 8452.18ms | 1225970 | 320 | 1.74235e+09 | 1.33589e+06 | 0.415952 | 2(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2085.13 | 0.100618 | 7199.86ms | 1241040 | 160 | 5.21889e+07 | 567612 | 0.147908 | 1(Win) | true |
| Glaze | 1396.77 | 0.0945864 | 5272.16ms | 1225970 | 30 | 1.88056e+07 | 837056 | 0.0218774 | 2(Loss) | true |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1424.84 | 0.179033 | 5555.08ms | 650573 | 640 | 3.8896e+08 | 435441 | 0.277991 | 1(Win) | true |
| Jsonifier | 1273.72 | 0.11712 | 6212.76ms | 650573 | 640 | 2.083e+08 | 487105 | 0.399302 | 2(Loss) | true |
| Glaze | 1190.37 | 0.0648529 | 6664.11ms | 650573 | 640 | 7.31255e+07 | 521213 | 0.205697 | 3(Loss) | true |
| simdjson (ondemand) | 942.949 | 0.145673 | 8377.14ms | 650573 | 640 | 5.87967e+08 | 657973 | 0.0499346 | 4(Loss) | true |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1860.87 | 0.0545795 | 8490.96ms | 650573 | 1280 | 4.23869e+07 | 333412 | 0.136007 | 1(Win) | true |
| Glaze | 1750.27 | 0.0375563 | 9033.73ms | 650573 | 1280 | 2.2686e+07 | 354480 | 0.0104383 | 2(Loss) | true |
| Jsonifier | 1578.83 | 0.0549619 | 10004.8ms | 650573 | 640 | 2.98556e+07 | 392972 | 0.0271332 | 3(Loss) | true |
| simdjson (ondemand) | 1390.74 | 0.0479361 | 5665.75ms | 650573 | 640 | 2.9269e+07 | 446119 | 0.046618 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2201.85 | 0.33764 | 5938.85ms | 1066167 | 160 | 3.88957e+08 | 461782 | 1.16578 | 1(Win) | true |
| Glaze | 2024.67 | 0.081411 | 6426.97ms | 1066167 | 640 | 1.06977e+08 | 502194 | 0.243428 | 2(Loss) | true |
| simdjson (ondemand) | 1504.32 | 0.11973 | 8758.28ms | 1066167 | 320 | 2.09569e+08 | 675903 | 0.646363 | 3(Loss) | true |
| Jsonifier | 1492.96 | 0.34396 | 8596.43ms | 1066167 | 80 | 4.38997e+08 | 681049 | 0.098499 | 4(Loss) | true |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3052.79 | 0.0539149 | 8486.28ms | 1066167 | 640 | 2.06374e+07 | 333065 | 0.134798 | 1(Win) | true |
| Jsonifier (two-stage) | 2822.68 | 0.0648167 | 9184.96ms | 1066167 | 640 | 3.48884e+07 | 360217 | 0.0842047 | 2(Loss) | true |
| simdjson (ondemand) | 2155.1 | 0.0427345 | 5996.91ms | 1066167 | 640 | 2.60169e+07 | 471801 | 0.142963 | 3(Loss) | true |
| Jsonifier | 1753.01 | 0.093709 | 7347.35ms | 1066167 | 320 | 9.45355e+07 | 580017 | 0.049432 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 381.013 | 0.372621 | 6465.45ms | 8588350 | 30 | 1.92484e+11 | 2.14966e+07 | 0.259532 | 1(Win) | true |
| Jsonifier | 375.978 | 0.292238 | 6544.57ms | 8588350 | 30 | 1.21587e+11 | 2.17845e+07 | 0.42847 | 2(Loss) | true |
| Jsonifier (two-stage) | 352.408 | 0.357849 | 6952.06ms | 8588350 | 30 | 2.07515e+11 | 2.32415e+07 | 0.610229 | 3(Loss) | true |
| simdjson (ondemand) | 331.215 | 0.308575 | 7403.44ms | 8588350 | 30 | 1.7468e+11 | 2.47286e+07 | 0.52571 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 614.911 | 0.490121 | 5743.46ms | 8588350 | 30 | 1.27857e+11 | 1.33198e+07 | 1.23959 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 609.859 | 0.404251 | 5633.5ms | 8588350 | 30 | 8.8427e+10 | 1.34301e+07 | 1.07015 | 1(Tie) | true |
| Jsonifier (two-stage) | 563.399 | 0.433995 | 6112.91ms | 8588350 | 30 | 1.1942e+11 | 1.45376e+07 | 0.382639 | 3(Loss) | true |
| simdjson (ondemand) | 505.151 | 0.44917 | 6432.6ms | 8588350 | 30 | 1.59118e+11 | 1.62139e+07 | 0.889337 | 4(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1637.58 | 0.361456 | 7506.48ms | 8588566 | 80 | 2.6148e+10 | 5.00171e+06 | 0.124274 | 1(Win) | true |
| Glaze | 731.75 | 0.326373 | 7852.86ms | 8588562 | 40 | 5.3383e+10 | 1.11933e+07 | 1.05041 | 2(Loss) | true |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4445.26 | 0.23038 | 5771.7ms | 8588566 | 160 | 2.88308e+09 | 1.84257e+06 | 0.706481 | 1(Win) | true |
| Glaze | 2981.83 | 0.126668 | 8531.45ms | 8588562 | 160 | 1.93699e+09 | 2.74686e+06 | 0.15138 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 437.972 | 0.233523 | 6782.41ms | 10377903 | 30 | 8.35425e+10 | 2.25977e+07 | 0.381548 | 1(Win) | true |
| Glaze | 429.453 | 0.243489 | 6911.85ms | 10377903 | 30 | 9.44646e+10 | 2.30459e+07 | 0.283795 | 2(Loss) | true |
| Jsonifier (two-stage) | 411.968 | 0.247682 | 7213.87ms | 10377903 | 30 | 1.06219e+11 | 2.4024e+07 | 0.196969 | 3(Loss) | true |
| simdjson (ondemand) | 398.336 | 0.234651 | 7481.7ms | 10377903 | 30 | 1.01973e+11 | 2.48462e+07 | 0.0387958 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 716.601 | 0.442305 | 5905.85ms | 10377903 | 30 | 1.11951e+11 | 1.38112e+07 | 0.397932 | 1(Win) | true |
| Glaze | 670.187 | 0.452309 | 6085.39ms | 10377903 | 30 | 1.3385e+11 | 1.47677e+07 | 0.742557 | 2(Loss) | true |
| Jsonifier (two-stage) | 638.393 | 0.459449 | 6408.76ms | 10377903 | 30 | 1.52209e+11 | 1.55032e+07 | 0.38409 | 3(Loss) | true |
| simdjson (ondemand) | 591.218 | 0.450543 | 6610.83ms | 10377903 | 30 | 1.70655e+11 | 1.67403e+07 | 0.151604 | 4(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1105.12 | 0.409065 | 6684.92ms | 11078530 | 30 | 4.58834e+10 | 9.56036e+06 | 0.0722202 | 1(Win) | true |
| Glaze | 762.119 | 0.470764 | 9671.7ms | 11078526 | 30 | 1.27775e+11 | 1.38631e+07 | 0.255997 | 2(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3381.85 | 0.235929 | 9807.47ms | 11078530 | 80 | 4.3462e+09 | 3.12412e+06 | 0.499939 | 1(Win) | true |
| Glaze | 2684.94 | 0.122691 | 5910.09ms | 11078526 | 80 | 1.86469e+09 | 3.93502e+06 | 0.128193 | 2(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2587.79 | 0.170378 | 9822.44ms | 8588350 | 160 | 4.65275e+09 | 3.16505e+06 | 0.0367444 | 1(Win) | true |
| Jsonifier | 2396.76 | 0.221209 | 5140.22ms | 8588350 | 80 | 4.57158e+09 | 3.41731e+06 | 0.121323 | 2(Loss) | true |
| simdjson (ondemand) | 2022.74 | 0.19999 | 6059.99ms | 8588350 | 80 | 5.24622e+09 | 4.0492e+06 | 0.621559 | 3(Loss) | true |
| Glaze | 2007.32 | 0.193039 | 6112.53ms | 8588350 | 30 | 1.86122e+09 | 4.0803e+06 | 0.0304523 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3464.58 | 0.112204 | 8325.89ms | 8588350 | 160 | 1.12578e+09 | 2.36406e+06 | 0.210396 | 1(Win) | true |
| Jsonifier | 2890.26 | 0.216654 | 9714.37ms | 8588350 | 40 | 1.50778e+09 | 2.83382e+06 | 0.0981086 | 2(Loss) | true |
| simdjson (ondemand) | 2554.35 | 0.130426 | 5304.35ms | 8588350 | 80 | 1.3992e+09 | 3.20649e+06 | 0.0893305 | 3(Loss) | true |
| Glaze | 2400.45 | 0.227072 | 5614.74ms | 8588350 | 40 | 2.40117e+09 | 3.41207e+06 | 0.51297 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2700.6 | 0.256679 | 5542.99ms | 10377903 | 40 | 3.53949e+09 | 3.66479e+06 | 0.359374 | 1(Win) | true |
| Jsonifier | 2425.46 | 0.190071 | 6130.71ms | 10377903 | 80 | 4.81232e+09 | 4.08052e+06 | 0.0919812 | 2(Loss) | true |
| simdjson (ondemand) | 2248.34 | 0.224093 | 6657.57ms | 10377903 | 80 | 7.7847e+09 | 4.40197e+06 | 0.323715 | 3(Loss) | true |
| Glaze | 2224.46 | 0.0993707 | 6678.8ms | 10377903 | 40 | 7.81889e+08 | 4.44923e+06 | 0.144724 | 4(Loss) | true |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3478.46 | 0.190028 | 9877.54ms | 10377903 | 160 | 4.67736e+09 | 2.84526e+06 | 0.121 | 1(Win) | true |
| Jsonifier | 2796.68 | 0.0992243 | 5777.16ms | 10377903 | 80 | 9.86417e+08 | 3.53889e+06 | 0.000569744 | 2(Loss) | true |
| simdjson (ondemand) | 2713.05 | 0.373002 | 5991.72ms | 10377903 | 30 | 5.55453e+09 | 3.64798e+06 | 0.413965 | 3(Loss) | true |
| Glaze | 2632.8 | 0.184368 | 6120.45ms | 10377903 | 40 | 1.92138e+09 | 3.75917e+06 | 0.137863 | 4(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 972.354 | 0.213899 | 5791.05ms | 466906 | 320 | 3.07027e+08 | 457936 | 0.409008 | 1(Win) | true |
| Glaze | 942.904 | 0.0920955 | 6069.48ms | 466906 | 320 | 6.05273e+07 | 472239 | 0.225363 | 2(Loss) | true |
| Jsonifier (two-stage) | 898.775 | 0.164406 | 6292.1ms | 466906 | 640 | 4.24591e+08 | 495426 | 0.0887548 | 3(Loss) | true |
| simdjson (ondemand) | 833.194 | 0.229695 | 6728.89ms | 466906 | 320 | 4.8219e+08 | 534421 | 0.211431 | 4(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1907.85 | 0.0427933 | 7657.43ms | 466906 | 1280 | 1.27683e+07 | 233392 | 0.0127916 | 1(Win) | true |
| Jsonifier (two-stage) | 1688.37 | 0.0413422 | 8464.45ms | 466906 | 1280 | 1.52167e+07 | 263731 | 0.0431588 | 2(Loss) | true |
| Glaze | 1576.58 | 0.0286905 | 8905.02ms | 466906 | 1280 | 8.40456e+06 | 282432 | 0.0486904 | 3(Loss) | true |
| simdjson (ondemand) | 1422.67 | 0.057336 | 9639.21ms | 466906 | 640 | 2.06104e+07 | 312987 | 0.0517266 | 4(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3381.64 | 0.153998 | 7106.19ms | 475954 | 1280 | 5.46907e+07 | 134226 | 0.261148 | 1(Win) | true |
| Glaze | 1560.27 | 0.237306 | 7340.09ms | 475954 | 640 | 3.05018e+08 | 290914 | 0.0950689 | 2(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11758.6 | 0.206038 | 3843.49ms | 475954 | 640 | 4.04852e+06 | 38602 | 0.0243451 | 1(Win) | true |
| Glaze | 4519.19 | 0.0538879 | 5132.7ms | 475954 | 2560 | 7.49947e+06 | 100439 | 0.0389822 | 2(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1245.23 | 0.169619 | 6151.81ms | 631514 | 640 | 4.3072e+08 | 483652 | 0.215054 | 1(Win) | true |
| Glaze | 1151.22 | 0.0627583 | 6755.18ms | 631514 | 640 | 6.89873e+07 | 523147 | 0.0827223 | 2(Loss) | true |
| Jsonifier (two-stage) | 1135.52 | 0.167152 | 6680.24ms | 631514 | 640 | 5.03011e+08 | 530380 | 0.268632 | 3(Loss) | true |
| simdjson (ondemand) | 1114.6 | 0.195234 | 6814.1ms | 631514 | 320 | 3.56111e+08 | 540334 | 0.1546 | 4(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2309.68 | 0.119121 | 8368.53ms | 631514 | 160 | 1.54367e+07 | 260754 | 0.0329154 | 1(Win) | true |
| Jsonifier (two-stage) | 2056.37 | 0.0626897 | 9205.53ms | 631514 | 640 | 2.15742e+07 | 292874 | 0.00346364 | 2(Loss) | true |
| simdjson (ondemand) | 1833.44 | 0.0844243 | 5019.86ms | 631514 | 320 | 2.46104e+07 | 328486 | 0.062978 | 3(Loss) | true |
| Glaze | 1816.3 | 0.044454 | 5075.67ms | 631514 | 640 | 1.39057e+07 | 331586 | 0.0774011 | 4(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2683.27 | 0.149866 | 6496.36ms | 716365 | 1280 | 1.86363e+08 | 254607 | 0.193792 | 1(Win) | true |
| Glaze | 1133.34 | 0.252162 | 7602.21ms | 716365 | 320 | 7.39363e+08 | 602802 | 0.00403412 | 2(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7859.04 | 0.058036 | 8701.89ms | 716365 | 2560 | 6.51576e+06 | 86929 | 0.0439803 | 1(Win) | true |
| Glaze | 4022.34 | 0.041027 | 8684.47ms | 716365 | 2560 | 1.24305e+07 | 169846 | 0.0889724 | 2(Loss) | true |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4813.17 | 0.0455995 | 9248.41ms | 466906 | 4890 | 8.70211e+06 | 92512 | 0.10072 | 1(Win) | true |
| simdjson (ondemand) | 3435.03 | 0.0499651 | 6615.77ms | 466906 | 2560 | 1.07392e+07 | 129628 | 0.076293 | 2(Loss) | true |
| Jsonifier | 2674.77 | 0.0449288 | 8494.26ms | 466906 | 2560 | 1.43211e+07 | 166473 | 0.0122903 | 3(Loss) | true |
| Glaze | 2127.44 | 0.0818622 | 5325.54ms | 466906 | 640 | 1.87884e+07 | 209301 | 0.0353705 | 4(Loss) | true |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5021.87 | 0.0221051 | 9192.73ms | 466906 | 4890 | 1.87856e+06 | 88667.5 | 0.0264382 | 1(Win) | true |
| simdjson (ondemand) | 3565.76 | 0.0347498 | 6573.16ms | 466906 | 1280 | 2.41028e+06 | 124875 | 0.041631 | 2(Loss) | true |
| Jsonifier | 2739.83 | 0.0241074 | 8492.4ms | 466906 | 2560 | 3.92961e+06 | 162519 | 0.0621011 | 3(Loss) | true |
| Glaze | 2175.05 | 0.048777 | 5313.06ms | 466906 | 320 | 3.19081e+06 | 204720 | 0.0357521 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5510.04 | 0.045183 | 5580.64ms | 631514 | 2560 | 6.24377e+06 | 109302 | 0.10058 | 1(Win) | true |
| simdjson (ondemand) | 4188.15 | 0.0400104 | 7342.62ms | 631514 | 2560 | 8.47434e+06 | 143801 | 0.078567 | 2(Loss) | true |
| Jsonifier | 2604.74 | 0.0660522 | 5883.04ms | 631514 | 640 | 1.49277e+07 | 231217 | 0.0466515 | 3(Loss) | true |
| Glaze | 2581.61 | 0.0466499 | 5941.53ms | 631514 | 1280 | 1.51599e+07 | 233288 | 0.0316993 | 4(Loss) | true |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5690.61 | 0.0402314 | 5560.93ms | 631514 | 640 | 1.16027e+06 | 105834 | 0.0249407 | 1(Win) | true |
| simdjson (ondemand) | 4316.55 | 0.0303347 | 7282.99ms | 631514 | 2560 | 4.58578e+06 | 139523 | 0.0377107 | 2(Loss) | true |
| Jsonifier | 2667.71 | 0.0276655 | 5837.41ms | 631514 | 1280 | 4.99318e+06 | 225759 | 0.00848075 | 3(Loss) | true |
| Glaze | 2633.61 | 0.02646 | 5910.94ms | 631514 | 1280 | 4.68655e+06 | 228682 | 0.0160265 | 4(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 752.222 | 0.0751293 | 8584.79ms | 532959 | 320 | 8.24642e+07 | 675691 | 0.0519442 | 1(Win) | true |
| Jsonifier (two-stage) | 673.565 | 0.120562 | 9603.13ms | 532959 | 640 | 5.29701e+08 | 754596 | 0.193678 | 2(Loss) | true |
| Glaze | 658.625 | 0.086917 | 9810.83ms | 532959 | 160 | 7.19847e+07 | 771712 | 0.0340118 | 3(Loss) | true |
| simdjson (ondemand) | 639.368 | 0.148744 | 5000.21ms | 532959 | 320 | 4.47419e+08 | 794956 | 0.116811 | 4(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1109.25 | 0.0819959 | 8524ms | 532959 | 320 | 4.51711e+07 | 458209 | 0.0845813 | 1(Win) | true |
| Jsonifier (two-stage) | 994.952 | 0.186489 | 9321.03ms | 532959 | 30 | 2.72279e+07 | 510848 | 0.0536532 | 2(Loss) | true |
| simdjson (ondemand) | 930.163 | 0.0646166 | 9875.6ms | 532959 | 640 | 7.97882e+07 | 546430 | 0.0209251 | 3(Loss) | true |
| Glaze | 928.007 | 0.0790297 | 9676.66ms | 532959 | 320 | 5.99537e+07 | 547700 | 0.0919223 | 4(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2317.8 | 0.60095 | 5953.21ms | 565748 | 640 | 1.25242e+09 | 232781 | 0.267485 | 1(Win) | true |
| Glaze | 937.128 | 0.276154 | 7371.96ms | 565748 | 320 | 8.08911e+08 | 575737 | 0.271756 | 2(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9306.61 | 0.0564042 | 5793.33ms | 565748 | 4890 | 5.22871e+06 | 57973.7 | 0.112741 | 1(Win) | true |
| Glaze | 3233.61 | 0.0557263 | 8544.05ms | 565748 | 2560 | 2.21325e+07 | 166853 | 0.0409469 | 2(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 913.568 | 0.0782175 | 9378.21ms | 704785 | 160 | 5.29857e+07 | 735725 | 0.0048339 | 1(Win) | true |
| simdjson (ondemand) | 822.485 | 0.0937818 | 5162.39ms | 704785 | 160 | 9.39756e+07 | 817201 | 0.00408958 | 2(Loss) | true |
| Jsonifier (two-stage) | 818.87 | 0.124591 | 5178.45ms | 704785 | 320 | 3.34661e+08 | 820809 | 0.122094 | 3(Loss) | true |
| Glaze | 808.76 | 0.0869867 | 5245.86ms | 704785 | 160 | 8.36179e+07 | 831069 | 0.0183705 | 4(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1326.28 | 0.0675344 | 9193.07ms | 704785 | 640 | 7.4967e+07 | 506781 | 0.111534 | 1(Win) | true |
| simdjson (ondemand) | 1194.24 | 0.230946 | 5018.59ms | 704785 | 40 | 6.75785e+07 | 562813 | 0.0196152 | 2(Loss) | true |
| Jsonifier (two-stage) | 1181.57 | 0.0918686 | 5017.28ms | 704785 | 320 | 8.73932e+07 | 568849 | 0.0640656 | 3(Loss) | true |
| Glaze | 1104.12 | 0.070067 | 5200.78ms | 704785 | 320 | 5.82179e+07 | 608751 | 0.0256046 | 4(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1912.75 | 0.200562 | 5077.89ms | 824646 | 320 | 2.17603e+08 | 411158 | 0.164499 | 1(Win) | true |
| Glaze | 1044.71 | 0.250284 | 9531.1ms | 824646 | 80 | 2.83986e+08 | 752784 | 0.326859 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4519.68 | 0.119342 | 8859.51ms | 824646 | 640 | 2.75985e+07 | 174004 | 0.0357662 | 1(Win) | true |
| Glaze | 3114.94 | 0.0589674 | 6439.05ms | 824646 | 1280 | 2.83707e+07 | 252475 | 0.0243532 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2754.14 | 0.0396015 | 9436.19ms | 532959 | 2560 | 1.36734e+07 | 184547 | 0.0303901 | 1(Win) | true |
| simdjson (ondemand) | 2465.27 | 0.0501324 | 5255.79ms | 532959 | 1280 | 1.36744e+07 | 206172 | 0.0509077 | 2(Loss) | true |
| Jsonifier | 1851 | 0.113431 | 6992.16ms | 532959 | 160 | 1.55224e+07 | 274592 | 0.0115932 | 3(Loss) | true |
| Glaze | 1800.4 | 0.0584732 | 7198.05ms | 532959 | 640 | 1.74399e+07 | 282310 | 0.00962171 | 4(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3311.97 | 0.037201 | 9050.13ms | 532959 | 1280 | 4.17188e+06 | 153464 | 0.0356465 | 1(Win) | true |
| simdjson (ondemand) | 2873.42 | 0.0634445 | 5110.35ms | 532959 | 640 | 8.06043e+06 | 176887 | 0.0264027 | 2(Loss) | true |
| Jsonifier | 2098.74 | 0.0373649 | 6782.53ms | 532959 | 640 | 5.24057e+06 | 242178 | 0.00733329 | 3(Loss) | true |
| Glaze | 2023.79 | 0.094165 | 7003.81ms | 532959 | 160 | 8.94861e+06 | 251147 | 0.000403152 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3186.33 | 0.0669401 | 5377.09ms | 704785 | 640 | 1.2761e+07 | 210943 | 0.0491811 | 1(Win) | true |
| simdjson (ondemand) | 3031.98 | 0.0846097 | 5649.9ms | 704785 | 1280 | 4.50311e+07 | 221682 | 0.0122239 | 2(Loss) | true |
| Glaze | 2118.09 | 0.0480722 | 8093.42ms | 704785 | 640 | 1.48934e+07 | 317330 | 0.0293796 | 3(Loss) | true |
| Jsonifier | 2003.18 | 0.0391506 | 8553.5ms | 704785 | 1280 | 2.20881e+07 | 335534 | 0.0283836 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3748.43 | 0.0384552 | 5166.86ms | 704785 | 1280 | 6.08602e+06 | 179311 | 0.0261106 | 1(Win) | true |
| simdjson (ondemand) | 3498.48 | 0.0880012 | 5498.69ms | 704785 | 320 | 9.14704e+06 | 192122 | 0.0337952 | 2(Loss) | true |
| Glaze | 2348.1 | 0.0261551 | 7911.63ms | 704785 | 1280 | 7.17466e+06 | 286246 | 0.00493487 | 3(Loss) | true |
| Jsonifier | 2209.52 | 0.0517326 | 8350.69ms | 704785 | 320 | 7.92494e+06 | 304200 | 0.0108236 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 882.528 | 0.1907 | 282.476ms | 2632 | 4890 | 143855 | 2844.18 | 0.0358487 | 1(Win) | true |
| Jsonifier | 872.37 | 0.326212 | 275.936ms | 2632 | 2560 | 225534 | 2877.3 | 0.0715897 | 2(Loss) | true |
| Glaze | 811.349 | 0.370563 | 345.087ms | 2632 | 30 | 3942.77 | 3093.7 | 0.0334124 | 3(Loss) | true |
| simdjson (ondemand) | 783.198 | 0.488331 | 343.153ms | 2632 | 30 | 7348.16 | 3204.9 | 0.326606 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1458.74 | 0.103136 | 250.005ms | 2632 | 4890 | 15400.9 | 1720.71 | 0.0280276 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1300.01 | 0.055935 | 271.431ms | 2632 | 160 | 186.623 | 1930.81 | 0.0391829 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1298.61 | 0.0876262 | 270.61ms | 2632 | 320 | 917.975 | 1932.89 | 0.0802553 | 2(Tie) | true |
| simdjson (ondemand) | 1201.22 | 0.0310027 | 289.325ms | 2632 | 640 | 268.601 | 2089.61 | 0.0544064 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6397.41 | 0.245129 | 43.0615ms | 2632 | 4890 | 4523.37 | 392.357 | 0.598581 | 1(Win) | true |
| Glaze | 1872.84 | 0.38399 | 125.884ms | 2632 | 4890 | 129515 | 1340.25 | 1.53613 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8960.39 | 0.137439 | 33.1615ms | 2632 | 1280 | 189.735 | 280.13 | 0.0368269 | 1(Win) | true |
| Glaze | 2814.75 | 0.488627 | 98.3368ms | 2632 | 160 | 3037.86 | 891.756 | 1.08609 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1032.1 | 0.0799859 | 333.988ms | 3370 | 80 | 496.283 | 3113.91 | 0.124194 | 1(Win) | true |
| Jsonifier | 1016.68 | 0.36869 | 311.625ms | 3370 | 2560 | 347742 | 3161.17 | 1.27677 | 2(Loss) | true |
| simdjson (ondemand) | 899.685 | 0.665419 | 349.934ms | 3370 | 640 | 361618 | 3572.23 | 0.244259 | 3(Loss) | true |
| Glaze | 810.16 | 0.240602 | 370.985ms | 3370 | 4890 | 445476 | 3966.97 | 0.433917 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1506.8 | 0.0223712 | 288.669ms | 3370 | 1280 | 291.433 | 2132.92 | 0.074227 | 1(Win) | true |
| simdjson (ondemand) | 1495.14 | 0.082262 | 294.762ms | 3370 | 2560 | 8004.54 | 2149.56 | 0.026125 | 2(Loss) | true |
| Glaze | 1475.02 | 0.0711856 | 296.501ms | 3370 | 4890 | 11764 | 2178.87 | 0.0045478 | 3(Loss) | true |
| Jsonifier (two-stage) | 1457.04 | 0.100453 | 311.11ms | 3370 | 30 | 147.289 | 2205.77 | 0.0377655 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6941.62 | 0.951533 | 57.0928ms | 3643 | 160 | 3628.82 | 500.494 | 1.3854 | 1(Win) | true |
| Glaze | 2274.07 | 0.552138 | 168.644ms | 3682 | 160 | 11629.9 | 1544.12 | 0.820656 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9845.51 | 0.581318 | 41.1653ms | 3643 | 40 | 168.317 | 352.875 | 0.364706 | 1(Win) | true |
| Glaze | 2490.12 | 0.320816 | 138.105ms | 3682 | 4890 | 100080 | 1410.14 | 0.183074 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2252.71 | 0.126746 | 122.718ms | 2632 | 160 | 319.116 | 1114.24 | 0.0611028 | 1(Win) | true |
| Jsonifier | 1988.5 | 0.443784 | 132.067ms | 2632 | 1280 | 40167.5 | 1262.29 | 1.33488 | 2(Loss) | true |
| simdjson (ondemand) | 1624.04 | 0.196546 | 168.306ms | 2632 | 40 | 369.122 | 1545.58 | 0.0253347 | 3(Loss) | true |
| Glaze | 1328.17 | 0.267409 | 186.33ms | 2632 | 4890 | 124889 | 1889.87 | 0.163947 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2553.38 | 0.105305 | 123.328ms | 2632 | 160 | 171.458 | 983.038 | 0.160475 | 1(Win) | true |
| Jsonifier | 2339.99 | 0.0397904 | 131.222ms | 2632 | 1280 | 233.19 | 1072.68 | 0.0265176 | 2(Loss) | true |
| simdjson (ondemand) | 2252.25 | 0.0473721 | 137.584ms | 2632 | 640 | 178.387 | 1114.47 | 0.196036 | 3(Loss) | true |
| Glaze | 1967 | 0.256238 | 153.075ms | 2632 | 2560 | 27370.8 | 1276.09 | 0.00440781 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2463.37 | 0.17472 | 142.292ms | 3370 | 30 | 155.885 | 1304.67 | 0.0639141 | 1(Win) | true |
| Jsonifier | 2196.38 | 0.216875 | 160.479ms | 3370 | 80 | 805.664 | 1463.26 | 0.144161 | 2(Loss) | true |
| simdjson (ondemand) | 2010.78 | 0.311456 | 172.748ms | 3370 | 40 | 991.251 | 1598.33 | 0.739541 | 3(Loss) | true |
| Glaze | 1609.62 | 0.212479 | 215.734ms | 3370 | 80 | 1439.92 | 1996.67 | 0.486915 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2769.25 | 0.0667885 | 141.768ms | 3370 | 320 | 192.26 | 1160.56 | 0.0390589 | 1(Win) | true |
| Jsonifier (two-stage) | 2710.13 | 0.0843787 | 142.989ms | 3370 | 4890 | 4896.15 | 1185.88 | 0.0673686 | 2(Loss) | true |
| Jsonifier | 2418.09 | 0.0668884 | 159.38ms | 3370 | 160 | 126.455 | 1329.1 | 0.0263405 | 3(Loss) | true |
| Glaze | 2096.81 | 0.0480747 | 180.551ms | 3370 | 1280 | 695.001 | 1532.75 | 0.238025 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 443.844 | 0.132425 | 1182.77ms | 4953 | 30 | 5958.52 | 10642.4 | 1.1603 | 1(Win) | true |
| Jsonifier (two-stage) | 378.108 | 0.272005 | 1200.09ms | 4953 | 4890 | 5.64635e+06 | 12492.6 | 0.147134 | 2(Loss) | true |
| Glaze | 244.629 | 0.228284 | 1846.2ms | 4953 | 4890 | 9.50124e+06 | 19309.1 | 0.461743 | 3(Loss) | true |
| simdjson (ondemand) | 241.114 | 0.298596 | 1901.86ms | 4953 | 2560 | 8.75987e+06 | 19590.5 | 0.113791 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 698.123 | 0.0110875 | 1134.42ms | 4953 | 640 | 360.181 | 6766.07 | 0.0150821 | 1(Win) | true |
| Jsonifier (two-stage) | 618.425 | 0.045331 | 1222.02ms | 4953 | 4890 | 58622.3 | 7638.03 | 0.00930649 | 2(Loss) | true |
| Glaze | 349.186 | 0.051042 | 1862.9ms | 4953 | 4890 | 233124 | 13527.3 | 0.0531855 | 3(Loss) | true |
| simdjson (ondemand) | 340.213 | 0.0310132 | 1890.85ms | 4953 | 40 | 741.631 | 13884.1 | 0.0599847 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1131.49 | 0.118475 | 459.089ms | 4630 | 40 | 855.015 | 3902.4 | 0.913238 | 1(Win) | true |
| Jsonifier | 1022.68 | 0.193772 | 403.607ms | 4630 | 4890 | 342277 | 4317.61 | 0.162403 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1283.3 | 0.0562419 | 369.217ms | 4630 | 80 | 299.582 | 3440.75 | 0.0196217 | 1(Win) | true |
| Jsonifier | 1240.32 | 0.0719948 | 382.775ms | 4630 | 30 | 197.068 | 3559.97 | 0.0954154 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 979.029 | 0.0508345 | 1242.75ms | 11902 | 30 | 1042.05 | 11593.8 | 0.18682 | 1(Win) | true |
| Jsonifier | 870.198 | 0.291998 | 1239.26ms | 11902 | 4890 | 7.09369e+06 | 13043.7 | 1.04011 | 2(Loss) | true |
| simdjson (ondemand) | 559.852 | 0.427389 | 1952.55ms | 11902 | 1280 | 9.61059e+06 | 20274.4 | 0.515868 | 3(Loss) | true |
| Glaze | 539.261 | 0.212015 | 2037.7ms | 11902 | 4890 | 9.73828e+06 | 21048.5 | 0.649085 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1494.91 | 0.0484179 | 1157.76ms | 11902 | 30 | 405.454 | 7592.83 | 0.0676534 | 1(Win) | true |
| Jsonifier (two-stage) | 1364.42 | 0.0443033 | 1274.61ms | 11902 | 4890 | 66423.7 | 8318.99 | 0.0142145 | 2(Loss) | true |
| simdjson (ondemand) | 779.111 | 0.037157 | 1958.07ms | 11902 | 30 | 879.114 | 14568.7 | 0.007551 | 3(Loss) | true |
| Glaze | 740.619 | 0.0204813 | 2058.12ms | 11902 | 160 | 1576.46 | 15325.9 | 0.0387567 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3422.65 | 0.0608667 | 487.075ms | 14795 | 40 | 251.84 | 4122.43 | 0.230923 | 1(Win) | true |
| Glaze | 2277.81 | 0.0895219 | 677.969ms | 14795 | 30 | 922.516 | 6194.37 | 0.295629 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3566.02 | 0.103844 | 415.335ms | 14795 | 80 | 1350.57 | 3956.69 | 0.0754481 | 1(Win) | true |
| Glaze | 2547.7 | 0.217569 | 603.955ms | 14795 | 30 | 4355.59 | 5538.17 | 0.0950073 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7151.75 | 0.543404 | 78.1478ms | 4953 | 160 | 2061.01 | 660.475 | 0.248544 | 1(Win) | true |
| Jsonifier (two-stage) | 4859.62 | 0.102694 | 107.275ms | 4953 | 160 | 159.421 | 972 | 0.136131 | 2(Loss) | true |
| simdjson (ondemand) | 3773.92 | 0.0809807 | 136.484ms | 4953 | 320 | 328.748 | 1251.63 | 0.13025 | 3(Loss) | true |
| Jsonifier | 1386.03 | 0.101691 | 349.23ms | 4953 | 30 | 360.309 | 3407.97 | 0 | 4(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7694.02 | 0.368652 | 69.3303ms | 4953 | 40 | 204.892 | 613.925 | 0.172686 | 1(Win) | true |
| Jsonifier (two-stage) | 5050.07 | 0.138936 | 102.027ms | 4953 | 1280 | 2161.63 | 935.344 | 0.393443 | 2(Loss) | true |
| simdjson (ondemand) | 3914.48 | 0.103227 | 130.959ms | 4953 | 640 | 993.023 | 1206.69 | 0.747721 | 3(Loss) | true |
| Jsonifier | 1405.81 | 0.0137168 | 343.809ms | 4953 | 160 | 33.9868 | 3360.03 | 0 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7807.56 | 0.405296 | 150.165ms | 11902 | 1280 | 44439 | 1453.8 | 1.43469 | 1(Win) | true |
| Jsonifier (two-stage) | 6764.84 | 0.472112 | 166.416ms | 11902 | 1280 | 80320.3 | 1677.89 | 0.414119 | 2(Loss) | true |
| simdjson (ondemand) | 5431.35 | 0.226476 | 208.597ms | 11902 | 4890 | 109541 | 2089.84 | 1.39856 | 3(Loss) | true |
| Jsonifier | 1751.75 | 0.163514 | 645.218ms | 11902 | 2560 | 287372 | 6479.59 | 0.1063 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8678.02 | 0.152035 | 142.022ms | 11902 | 40 | 158.179 | 1307.97 | 0.317653 | 1(Win) | true |
| Jsonifier (two-stage) | 7562.11 | 0.0935568 | 162.21ms | 11902 | 80 | 157.759 | 1500.99 | 0.109214 | 2(Loss) | true |
| simdjson (ondemand) | 5995.47 | 0.238778 | 203.375ms | 11902 | 30 | 613.062 | 1893.2 | 0.0916396 | 3(Loss) | true |
| Jsonifier | 1817.19 | 0.121579 | 635.225ms | 11902 | 320 | 18454.7 | 6246.26 | 0.028509 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 580.249 | 0.338153 | 543.697ms | 3223 | 1280 | 410702 | 5297.19 | 0.174258 | 1(Win) | true |
| Jsonifier | 534.961 | 0.538361 | 511.831ms | 3223 | 1280 | 1.22471e+06 | 5745.64 | 0.507243 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 373.226 | 0.174971 | 787.011ms | 3223 | 4890 | 1.01535e+06 | 8235.46 | 0.53385 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 371.345 | 0.214594 | 766.914ms | 3223 | 4890 | 1.54281e+06 | 8277.19 | 0.242688 | 3(Tie) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1104.83 | 0.0662713 | 437.788ms | 3223 | 160 | 543.873 | 2782.04 | 0.00808694 | 1(Win) | true |
| Jsonifier (two-stage) | 917.705 | 0.0546772 | 524.612ms | 3223 | 80 | 268.298 | 3349.32 | 0.0291019 | 2(Loss) | true |
| Glaze | 625.76 | 0.0510081 | 693.296ms | 3223 | 4890 | 30696.8 | 4911.94 | 0.0227305 | 3(Loss) | true |
| simdjson (ondemand) | 597.214 | 0.0273473 | 702.623ms | 3223 | 320 | 633.928 | 5146.72 | 0.0554051 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6168.76 | 0.280848 | 57.8717ms | 3223 | 1280 | 2506.55 | 498.267 | 0.48433 | 1(Win) | true |
| Glaze | 1927.44 | 0.381876 | 179.193ms | 3223 | 30 | 1112.56 | 1594.7 | 0.497857 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7653.02 | 0.158633 | 45.3378ms | 3223 | 1280 | 519.581 | 401.631 | 0.54449 | 1(Win) | true |
| Glaze | 2299.66 | 0.10832 | 146.231ms | 3223 | 80 | 167.688 | 1336.59 | 0.0999682 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1108.39 | 0.303308 | 580.642ms | 5839 | 40 | 9287.89 | 5023.95 | 0.265683 | 1(Win) | true |
| Jsonifier (two-stage) | 1052.68 | 0.214534 | 593.01ms | 5839 | 30 | 3863.66 | 5289.83 | 0.0479136 | 2(Loss) | true |
| simdjson (ondemand) | 762.221 | 0.103627 | 792.391ms | 5839 | 30 | 1719.41 | 7305.63 | 0.084024 | 3(Loss) | true |
| Glaze | 619.611 | 0.309722 | 834.76ms | 5839 | 4890 | 3.78872e+06 | 8987.1 | 0.0917612 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1724.49 | 0.0122297 | 520.736ms | 5839 | 2560 | 399.232 | 3229.07 | 0.0220966 | 1(Win) | true |
| Jsonifier (two-stage) | 1511.7 | 0.0874871 | 535.641ms | 5839 | 40 | 415.426 | 3683.6 | 0.0578808 | 2(Loss) | true |
| simdjson (ondemand) | 1041.58 | 0.0530404 | 727.812ms | 5839 | 4890 | 39320 | 5346.2 | 0.046713 | 3(Loss) | true |
| Glaze | 1001.42 | 0.0283459 | 753.223ms | 5839 | 320 | 795.023 | 5560.63 | 0.0101147 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8838.51 | 0.475421 | 82.2031ms | 6938 | 320 | 4053.37 | 748.609 | 0.124659 | 1(Win) | true |
| Glaze | 2498.68 | 0.0896756 | 274.492ms | 6960 | 160 | 907.958 | 2656.43 | 0.042097 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10730.6 | 0.130602 | 67.7544ms | 6938 | 640 | 415.055 | 616.612 | 0.198777 | 1(Win) | true |
| Glaze | 2981.87 | 0.33002 | 236.454ms | 6960 | 40 | 2158.64 | 2225.97 | 0.3671 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3151.86 | 0.317659 | 107.698ms | 3223 | 40 | 383.856 | 975.2 | 0.401524 | 1(Win) | true |
| Glaze | 2227.44 | 0.337673 | 134.884ms | 3223 | 4890 | 106172 | 1379.92 | 1.28332 | 2(Loss) | true |
| simdjson (ondemand) | 2184.04 | 0.3055 | 138.84ms | 3223 | 4890 | 90391.8 | 1407.34 | 0.20826 | 3(Loss) | true |
| Jsonifier | 1740.9 | 0.388139 | 173.337ms | 3223 | 2560 | 120223 | 1765.57 | 0.220892 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2946.15 | 0.389252 | 101.901ms | 3223 | 4890 | 80645.5 | 1043.29 | 0.314044 | 1(Win) | true |
| Glaze | 2586.31 | 0.563937 | 120.309ms | 3223 | 2560 | 114990 | 1188.45 | 0.497931 | 2(Loss) | true |
| simdjson (ondemand) | 2334 | 0.359492 | 126.322ms | 3223 | 4890 | 109598 | 1316.92 | 1.69684 | 3(Loss) | true |
| Jsonifier | 1960.68 | 0.146912 | 163.724ms | 3223 | 30 | 159.126 | 1567.67 | 0.0573772 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4759 | 0.102387 | 127.652ms | 5839 | 30 | 43.0586 | 1170.1 | 0.0712697 | 1(Win) | true |
| simdjson (ondemand) | 3830.41 | 0.0893045 | 158.243ms | 5839 | 80 | 134.842 | 1453.76 | 0.178304 | 2(Loss) | true |
| Glaze | 3595.83 | 0.399597 | 166.87ms | 5839 | 30 | 1148.8 | 1548.6 | 0.0580833 | 3(Loss) | true |
| Jsonifier | 1958.15 | 0.0549712 | 298.55ms | 5839 | 160 | 391 | 2843.76 | 0.125872 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4930.84 | 0.260658 | 122.032ms | 5839 | 320 | 2772.86 | 1129.32 | 0.54392 | 1(Win) | true |
| simdjson (ondemand) | 4186.57 | 0.159427 | 143.724ms | 5839 | 80 | 359.726 | 1330.09 | 0.0554782 | 2(Loss) | true |
| Glaze | 3525.97 | 0.623101 | 153.751ms | 5839 | 1280 | 123951 | 1579.29 | 1.2901 | 3(Loss) | true |
| Jsonifier | 2012 | 0.0677144 | 285.138ms | 5839 | 40 | 140.49 | 2767.65 | 0.0547698 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1475.17 | 0.472344 | 334.698ms | 4857 | 320 | 70391.7 | 3139.98 | 0.04039 | 1(Win) | true |
| Jsonifier (two-stage) | 1295.47 | 0.0910073 | 382.906ms | 4857 | 40 | 423.538 | 3575.53 | 0.168688 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 941.252 | 0.144717 | 556.08ms | 4857 | 30 | 1521.54 | 4921.1 | 0.243929 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 924.784 | 2.83314 | 510.967ms | 4857 | 30 | 604107 | 5008.73 | 1.366 | 3(Tie) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1944.12 | 0.035267 | 287.58ms | 4857 | 320 | 225.933 | 2382.57 | 0.105039 | 1(Win) | true |
| Jsonifier (two-stage) | 1590.52 | 0.0601446 | 350.318ms | 4857 | 2560 | 7854.03 | 2912.26 | 0.0458268 | 2(Loss) | true |
| Glaze | 1505.08 | 0.0956495 | 367.892ms | 4857 | 2560 | 22183.1 | 3077.57 | 0.11347 | 3(Loss) | true |
| simdjson (ondemand) | 1222.97 | 0.135563 | 482.236ms | 4857 | 2560 | 67488 | 3787.51 | 0.00453774 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7517.03 | 0.237315 | 67.6168ms | 4857 | 80 | 171.073 | 616.2 | 0.0527704 | 1(Win) | true |
| Glaze | 1919.35 | 0.308538 | 227.091ms | 4857 | 4890 | 271117 | 2413.32 | 1.14775 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9426.6 | 0.107764 | 55.0367ms | 4857 | 320 | 89.7273 | 491.375 | 0.0318086 | 1(Win) | true |
| Glaze | 2777.02 | 0.273979 | 181.095ms | 4857 | 40 | 835.358 | 1667.97 | 0.130568 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1605.76 | 0.0772452 | 433.381ms | 6701 | 40 | 378.025 | 3979.78 | 0.00565327 | 1(Win) | true |
| Jsonifier | 1571.26 | 0.707616 | 383.062ms | 6701 | 640 | 530100 | 4067.16 | 0.117649 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1262.01 | 0.137811 | 563.501ms | 6701 | 40 | 1947.96 | 5063.8 | 0.233571 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1255.45 | 0.312861 | 574.459ms | 6701 | 30 | 7608.62 | 5090.27 | 0.169893 | 3(Tie) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2209.84 | 0.0517135 | 345.495ms | 6701 | 4890 | 10936.4 | 2891.87 | 0.0120162 | 1(Win) | true |
| Jsonifier (two-stage) | 1907.38 | 0.0403075 | 397.914ms | 6701 | 160 | 291.809 | 3350.45 | 0.0070891 | 2(Loss) | true |
| Glaze | 1718.09 | 0.0540639 | 467.018ms | 6701 | 4890 | 19774.7 | 3719.57 | 0.0158387 | 3(Loss) | true |
| simdjson (ondemand) | 1637.23 | 0.0790639 | 424.331ms | 6701 | 2560 | 24381.4 | 3903.29 | 0.000490374 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8388.52 | 0.320146 | 92.1282ms | 7376 | 80 | 576.578 | 838.562 | 0.800878 | 1(Win) | true |
| Glaze | 1878.98 | 0.259087 | 356.846ms | 7376 | 4890 | 460043 | 3743.68 | 0.28186 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10018.4 | 0.190756 | 76.3634ms | 7376 | 80 | 143.512 | 702.138 | 0.140444 | 1(Win) | true |
| Glaze | 2601.95 | 0.223167 | 283.893ms | 7376 | 80 | 2912.02 | 2703.47 | 0.325639 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2807.58 | 0.266599 | 171.006ms | 4857 | 2560 | 49525.6 | 1649.82 | 0.194005 | 1(Win) | true |
| simdjson (ondemand) | 2267.2 | 0.10133 | 218.409ms | 4857 | 40 | 171.433 | 2043.05 | 0.277314 | 2(Loss) | true |
| Jsonifier | 1854.08 | 0.0989624 | 266.567ms | 4857 | 30 | 183.375 | 2498.27 | 0.242247 | 3(Loss) | true |
| Glaze | 1658.21 | 0.117729 | 296.892ms | 4857 | 30 | 324.447 | 2793.37 | 0.557724 | 4(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3124.63 | 0.0925313 | 160.14ms | 4857 | 80 | 150.524 | 1482.41 | 0.261556 | 1(Win) | true |
| simdjson (ondemand) | 2822.19 | 0.0891934 | 177.344ms | 4857 | 80 | 171.442 | 1641.28 | 0.0807951 | 2(Loss) | true |
| Jsonifier | 1885.51 | 0.224281 | 257.564ms | 4857 | 640 | 19428.6 | 2456.62 | 0.593489 | 3(Loss) | true |
| Glaze | 1766.54 | 0.203287 | 256.668ms | 4857 | 4890 | 138937 | 2622.08 | 0.428239 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3451.44 | 0.10331 | 198.621ms | 6701 | 30 | 109.771 | 1851.57 | 0.142424 | 1(Win) | true |
| simdjson (ondemand) | 2931.53 | 0.0647895 | 231.805ms | 6701 | 320 | 638.339 | 2179.95 | 0.934021 | 2(Loss) | true |
| Jsonifier | 2020.86 | 0.0855154 | 339.718ms | 6701 | 30 | 219.39 | 3162.3 | 0.0833421 | 3(Loss) | true |
| Glaze | 1921.88 | 0.0661627 | 359.142ms | 6701 | 80 | 387.209 | 3325.18 | 0.167188 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3628.69 | 0.114546 | 188.878ms | 6701 | 40 | 162.779 | 1761.12 | 0.0628937 | 1(Win) | true |
| simdjson (ondemand) | 3594.2 | 0.282172 | 187.654ms | 6701 | 40 | 1006.85 | 1778.03 | 0.0633125 | 2(Loss) | true |
| Glaze | 2170.69 | 0.12269 | 310.659ms | 6701 | 40 | 521.871 | 2944.03 | 0.249881 | 3(Loss) | true |
| Jsonifier | 1873.49 | 0.230344 | 330.202ms | 6701 | 4890 | 301882 | 3411.05 | 0.874087 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 983.121 | 0.351427 | 180.942ms | 1691 | 80 | 2658.48 | 1640.35 | 0.574303 | 1(Win) | true |
| simdjson (ondemand) | 909.016 | 0.258689 | 190.55ms | 1691 | 40 | 842.481 | 1774.08 | 0.0361822 | 2(Loss) | true |
| Jsonifier (two-stage) | 852.18 | 0.449316 | 183.031ms | 1691 | 2560 | 185084 | 1892.4 | 0.187883 | 3(Loss) | true |
| Glaze | 799.53 | 0.31853 | 193.356ms | 1691 | 4890 | 201850 | 2017.02 | 0.372127 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1487.62 | 0.038031 | 162.672ms | 1691 | 1280 | 217.566 | 1084.06 | 0.00648646 | 1(Win) | true |
| Jsonifier (two-stage) | 1394.86 | 0.0809679 | 171.38ms | 1691 | 4890 | 4285.07 | 1156.14 | 0.0403766 | 2(Loss) | true |
| Glaze | 1331.76 | 0.206249 | 176.839ms | 1691 | 80 | 499.007 | 1210.92 | 0.0041289 | 3(Loss) | true |
| simdjson (ondemand) | 1272.12 | 0.0528795 | 175.408ms | 1691 | 640 | 287.596 | 1267.69 | 0.100184 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6670.22 | 0.74285 | 35.2802ms | 1996 | 320 | 1438.12 | 285.378 | 1.16775 | 1(Win) | true |
| Glaze | 2652.25 | 0.493104 | 84.0821ms | 1996 | 320 | 4007.93 | 717.706 | 0.975303 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10456.5 | 0.215013 | 23.3245ms | 1996 | 320 | 49.0263 | 182.044 | 0.0480423 | 1(Win) | true |
| Glaze | 3380.3 | 0.355285 | 63.4996ms | 1996 | 40 | 160.112 | 563.125 | 0.265594 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 1129.79 | 0.43267 | 194.239ms | 2158 | 160 | 9939.01 | 1821.61 | 0.00308803 | 1(Win) | true |
| Glaze | 1106.64 | 0.313434 | 205.442ms | 2158 | 80 | 2718.16 | 1859.71 | 0.262151 | 2(Loss) | true |
| Jsonifier | 1041.64 | 0.371173 | 192.267ms | 2158 | 2560 | 137676 | 1975.75 | 2.13861 | 3(Loss) | true |
| Jsonifier (two-stage) | 1023.52 | 0.502551 | 197.082ms | 2158 | 1280 | 130701 | 2010.73 | 1.08582 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1706.34 | 0.10719 | 175.454ms | 2158 | 4890 | 8173.16 | 1206.11 | 0.288712 | 1(Win) | true |
| Jsonifier (two-stage) | 1593.84 | 0.0570282 | 184.268ms | 2158 | 320 | 173.517 | 1291.24 | 0.0454783 | 2(Loss) | true |
| simdjson (ondemand) | 1582.46 | 0.0719526 | 179.027ms | 2158 | 320 | 280.206 | 1300.52 | 0.0444336 | 3(Loss) | true |
| Glaze | 1548.5 | 0.0502529 | 187.739ms | 2158 | 1280 | 570.972 | 1329.05 | 0.0838711 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7532.19 | 0.489211 | 43.248ms | 2866 | 640 | 2016.9 | 362.873 | 0.243877 | 1(Win) | true |
| Glaze | 2093.24 | 0.484623 | 127.752ms | 2866 | 2560 | 102510 | 1305.74 | 0.437008 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10390.2 | 0.164673 | 30.6518ms | 2866 | 4890 | 917.612 | 263.058 | 0.189386 | 1(Win) | true |
| Glaze | 3027.38 | 0.28549 | 98.8343ms | 2866 | 320 | 2125.94 | 902.837 | 0.364066 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3160.01 | 0.744567 | 54.2102ms | 1691 | 1280 | 18481.1 | 510.334 | 0.942003 | 1(Win) | true |
| simdjson (ondemand) | 2624.07 | 0.386137 | 70.2757ms | 1691 | 30 | 168.944 | 614.567 | 0.281248 | 2(Loss) | true |
| Glaze | 2262.63 | 0.786037 | 82.0242ms | 1691 | 320 | 10043.7 | 712.737 | 0.25495 | 3(Loss) | true |
| Jsonifier | 1856.09 | 0.787004 | 79.3117ms | 1691 | 2560 | 119696 | 868.848 | 0.260531 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3804.85 | 0.236321 | 48.9856ms | 1691 | 160 | 160.523 | 423.844 | 0.312112 | 1(Win) | true |
| simdjson (ondemand) | 3163.56 | 0.283596 | 58.1605ms | 1691 | 80 | 167.196 | 509.762 | 0.130132 | 2(Loss) | true |
| Glaze | 2818.42 | 0.169221 | 65.0645ms | 1691 | 320 | 300.009 | 572.188 | 0.0120138 | 3(Loss) | true |
| Jsonifier | 2671.33 | 0.24455 | 67.8575ms | 1691 | 160 | 348.73 | 603.694 | 0.3522 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3723.42 | 0.22867 | 62.6877ms | 2158 | 160 | 255.597 | 552.725 | 0.294865 | 1(Win) | true |
| simdjson (ondemand) | 3107.94 | 0.251174 | 74.9248ms | 2158 | 320 | 885.229 | 662.184 | 0.0836002 | 2(Loss) | true |
| Glaze | 2616.9 | 0.766543 | 90.0625ms | 2158 | 80 | 2907.31 | 786.438 | 0.902533 | 3(Loss) | true |
| Jsonifier | 2456.18 | 0.685521 | 98.3579ms | 2158 | 40 | 1319.73 | 837.9 | 0.285612 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4152.04 | 0.307467 | 56.9942ms | 2158 | 30 | 69.6782 | 495.667 | 1.04479 | 1(Win) | true |
| simdjson (ondemand) | 3659.21 | 0.400364 | 62.8149ms | 2158 | 40 | 202.815 | 562.425 | 0.289765 | 2(Loss) | true |
| Glaze | 3161.85 | 0.337229 | 73.6901ms | 2158 | 160 | 770.888 | 650.894 | 0.814301 | 3(Loss) | true |
| Jsonifier | 2410.32 | 0.48789 | 87.2064ms | 2158 | 2560 | 44426.1 | 853.841 | 0.300926 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1484.43 | 0.534281 | 307.374ms | 4390 | 30 | 6811.96 | 2820.37 | 0.527523 | 1(Win) | true |
| Jsonifier (two-stage) | 1080.08 | 0.354637 | 388.131ms | 4390 | 1280 | 241876 | 3876.21 | 0.576835 | 2(Loss) | true |
| Glaze | 839.736 | 0.422698 | 561.786ms | 4390 | 40 | 17765 | 4985.65 | 0.783998 | 3(Loss) | true |
| simdjson (ondemand) | 644.393 | 0.304542 | 610.188ms | 4390 | 2560 | 1.00222e+06 | 6497.02 | 0.0187381 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1669.55 | 0.0465365 | 292.905ms | 4390 | 160 | 217.891 | 2507.64 | 0.0719779 | 1(Win) | true |
| Jsonifier (two-stage) | 1252.52 | 0.0726187 | 388.796ms | 4390 | 4890 | 28811.4 | 3342.56 | 0.00190282 | 2(Loss) | true |
| Glaze | 1010.78 | 0.149721 | 506.214ms | 4390 | 80 | 3076.61 | 4141.98 | 0.0156905 | 3(Loss) | true |
| simdjson (ondemand) | 870.649 | 0.0608954 | 568.426ms | 4390 | 4890 | 41929.7 | 4808.63 | 0.0225626 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5340.82 | 0.700408 | 74.9825ms | 4390 | 2560 | 77171.1 | 783.892 | 0.161015 | 1(Win) | true |
| Glaze | 1484.1 | 0.485291 | 276.043ms | 4390 | 1280 | 239892 | 2820.98 | 0.689293 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7823.1 | 0.272583 | 60.6019ms | 4390 | 80 | 170.239 | 535.163 | 0.00700771 | 1(Win) | true |
| Glaze | 1719.93 | 1.1563 | 250.589ms | 4390 | 320 | 253510 | 2434.18 | 0.275768 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2022.96 | 0.0726334 | 501.935ms | 9378 | 30 | 309.344 | 4421.03 | 0.040731 | 1(Win) | true |
| Jsonifier | 1847.86 | 0.83777 | 444.337ms | 9378 | 640 | 1.05224e+06 | 4839.97 | 0.740287 | 2(Loss) | true |
| simdjson (ondemand) | 1486.4 | 0.318589 | 636.185ms | 9378 | 320 | 117588 | 6016.94 | 2.47675 | 3(Loss) | true |
| Glaze | 1342.7 | 0.567309 | 685.122ms | 9378 | 320 | 456933 | 6660.88 | 1.90365 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2538.59 | 0.0704405 | 422.998ms | 9378 | 160 | 985.37 | 3523.04 | 0.0631159 | 1(Win) | true |
| Jsonifier (two-stage) | 2163.39 | 0.0627977 | 502.39ms | 9378 | 40 | 269.587 | 4134.05 | 0.0149145 | 2(Loss) | true |
| simdjson (ondemand) | 1733.46 | 0.0638281 | 591.787ms | 9378 | 4890 | 53030.7 | 5159.38 | 0.280502 | 3(Loss) | true |
| Glaze | 1602.21 | 0.0890369 | 653.787ms | 9378 | 80 | 1976.11 | 5582.01 | 0.0472277 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9161.04 | 0.408434 | 114.068ms | 11521 | 4890 | 117339 | 1199.35 | 1.869 | 1(Win) | true |
| Glaze | 2479.35 | 0.416372 | 480.239ms | 11521 | 640 | 217895 | 4431.51 | 0.0264864 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12518.9 | 0.196797 | 96.5268ms | 11521 | 640 | 1909.25 | 877.653 | 0.998662 | 1(Win) | true |
| Glaze | 3101.69 | 0.57213 | 377.09ms | 11521 | 80 | 32859.6 | 3542.35 | 0.512554 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1788.46 | 0.239291 | 247.652ms | 4390 | 320 | 10040.9 | 2340.91 | 0.472598 | 1(Win) | true |
| Jsonifier | 1494.12 | 0.103349 | 300.598ms | 4390 | 40 | 335.456 | 2802.07 | 0.309228 | 2(Loss) | true |
| Glaze | 1079.7 | 0.152107 | 443.694ms | 4390 | 40 | 1391.48 | 3877.57 | 0.335635 | 3(Loss) | true |
| simdjson (ondemand) | 1009.5 | 0.251868 | 406.76ms | 4390 | 2560 | 279318 | 4147.22 | 0.987726 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1948.51 | 0.0248929 | 254.367ms | 4390 | 640 | 183.086 | 2148.64 | 0.0109796 | 1(Win) | true |
| Jsonifier | 1612.68 | 0.0456916 | 301.544ms | 4390 | 160 | 225.126 | 2596.07 | 0.0539567 | 2(Loss) | true |
| simdjson (ondemand) | 1207.92 | 0.0690049 | 404.176ms | 4390 | 4890 | 27971.7 | 3465.97 | 0.0407369 | 3(Loss) | true |
| Glaze | 1200.09 | 0.0585231 | 409.376ms | 4390 | 80 | 333.461 | 3488.59 | 0.0103899 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3140.86 | 0.0526292 | 300.002ms | 9378 | 160 | 359.333 | 2847.49 | 0.380463 | 1(Win) | true |
| simdjson (ondemand) | 2159.5 | 0.111235 | 465.385ms | 9378 | 30 | 636.672 | 4141.5 | 0.125716 | 2(Loss) | true |
| Jsonifier | 1821.1 | 0.544419 | 493.558ms | 9378 | 1280 | 915020 | 4911.08 | 1.45919 | 3(Loss) | true |
| Glaze | 1556.41 | 1.13083 | 573.025ms | 9378 | 160 | 675601 | 5746.29 | 0.0430898 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3373.22 | 0.0527666 | 309.561ms | 9378 | 80 | 156.581 | 2651.34 | 0.0155558 | 1(Win) | true |
| simdjson (ondemand) | 2388.23 | 0.0597875 | 462.429ms | 9378 | 4890 | 24513.1 | 3744.85 | 0.0566618 | 2(Loss) | true |
| Jsonifier | 2211.85 | 0.0684442 | 500.17ms | 9378 | 30 | 229.775 | 4043.47 | 0.10811 | 3(Loss) | true |
| Glaze | 1923 | 0.0875215 | 552.954ms | 9378 | 2560 | 42416.3 | 4650.84 | 0.04619 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1629.58 | 0.242223 | 260.793ms | 4669 | 4890 | 214208 | 2732.43 | 0.410585 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.08 | 0.0911694 | 332.101ms | 4669 | 80 | 639.258 | 3100.59 | 0.0932143 | 2(Loss) | true |
| Glaze | 1162.38 | 0.36801 | 434.367ms | 4669 | 30 | 5961.95 | 3830.67 | 0.0938902 | 3(Loss) | true |
| simdjson (ondemand) | 753.157 | 0.32968 | 565.878ms | 4669 | 2560 | 972530 | 5912.06 | 1.24907 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2259.44 | 0.0768242 | 246.121ms | 4669 | 80 | 183.372 | 1970.71 | 0.000634292 | 1(Win) | true |
| Jsonifier (two-stage) | 1641.09 | 0.0480352 | 333.23ms | 4669 | 4890 | 8306.35 | 2713.26 | 0.0255718 | 2(Loss) | true |
| Glaze | 1487.76 | 0.0347103 | 362.44ms | 4669 | 640 | 690.68 | 2992.88 | 0.00673427 | 3(Loss) | true |
| simdjson (ondemand) | 1066.83 | 0.0532323 | 494.427ms | 4669 | 80 | 394.911 | 4173.77 | 0.12503 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8070.15 | 0.305588 | 62.1679ms | 4669 | 80 | 227.43 | 551.75 | 0.295387 | 1(Win) | true |
| Glaze | 2036.33 | 0.341002 | 238.867ms | 4669 | 30 | 1667.96 | 2186.63 | 0.639747 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9878.16 | 0.337001 | 51.1537ms | 4669 | 320 | 738.426 | 450.762 | 0.123554 | 1(Win) | true |
| Glaze | 2553.3 | 0.114268 | 190.515ms | 4669 | 30 | 119.128 | 1743.9 | 0.304895 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2554.07 | 0.437745 | 307.829ms | 7932 | 320 | 53789.1 | 2961.77 | 0.0387077 | 1(Win) | true |
| Jsonifier (two-stage) | 2229.39 | 0.0580375 | 362.856ms | 7932 | 160 | 620.485 | 3393.11 | 0.196887 | 2(Loss) | true |
| Glaze | 1529.03 | 0.669812 | 555.632ms | 7932 | 40 | 43923.6 | 4947.27 | 0.118275 | 3(Loss) | true |
| simdjson (ondemand) | 1432.16 | 0.116994 | 585.642ms | 7932 | 40 | 1527.46 | 5281.93 | 0.0610946 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3127.86 | 0.0478268 | 291.998ms | 7932 | 160 | 214.06 | 2418.44 | 0.0483032 | 1(Win) | true |
| Jsonifier (two-stage) | 2520.42 | 0.0681812 | 363.213ms | 7932 | 40 | 167.497 | 3001.3 | 0.0166567 | 2(Loss) | true |
| Glaze | 1854.58 | 0.0308844 | 510.366ms | 7932 | 320 | 507.812 | 4078.84 | 0.0409291 | 3(Loss) | true |
| simdjson (ondemand) | 1704.16 | 0.0602035 | 539.455ms | 7932 | 4890 | 34921.8 | 4438.87 | 0.121347 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11405.4 | 0.366594 | 90.3482ms | 9249 | 30 | 241.137 | 773.367 | 0.232208 | 1(Win) | true |
| Glaze | 2470.97 | 0.684408 | 384.586ms | 9249 | 80 | 47750.1 | 3569.66 | 0.605593 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12928 | 1.12325 | 72.3924ms | 9249 | 320 | 18794.3 | 682.281 | 0.431479 | 1(Win) | true |
| Glaze | 2699.46 | 0.191777 | 322.084ms | 9249 | 4890 | 192016 | 3267.51 | 0.0889371 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2987.39 | 0.162273 | 160.836ms | 4669 | 30 | 175.5 | 1490.5 | 0.0514104 | 1(Win) | true |
| simdjson (ondemand) | 2238.61 | 0.364937 | 206.818ms | 4669 | 640 | 33721.6 | 1989.05 | 0.0519518 | 2(Loss) | true |
| Glaze | 1877.5 | 0.301667 | 219.549ms | 4669 | 4890 | 250295 | 2371.61 | 1.034 | 3(Loss) | true |
| Jsonifier | 1657.28 | 0.249644 | 254.238ms | 4669 | 4890 | 219992 | 2686.75 | 0.188522 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2898.91 | 0.285961 | 151.708ms | 4669 | 4890 | 94340.6 | 1535.99 | 0.104324 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 2378.53 | 0.28314 | 179.93ms | 4669 | 4890 | 137386 | 1872.04 | 0.810971 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 2361.39 | 0.438079 | 186.649ms | 4669 | 1280 | 87342.8 | 1885.63 | 0.950571 | 2(Tie) | true |
| Jsonifier | 1987.04 | 0.0833823 | 238.842ms | 4669 | 40 | 139.651 | 2240.88 | 0.174716 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3941.83 | 0.339911 | 189.082ms | 7932 | 2560 | 108928 | 1919.04 | 0.226127 | 1(Win) | true |
| simdjson (ondemand) | 3522 | 0.174274 | 229.751ms | 7932 | 40 | 560.421 | 2147.8 | 0.229166 | 2(Loss) | true |
| Glaze | 2651.91 | 0.243723 | 268.93ms | 7932 | 4890 | 236346 | 2852.49 | 0.287886 | 3(Loss) | true |
| Jsonifier | 1766.31 | 0.19387 | 402.888ms | 7932 | 4890 | 337104 | 4282.69 | 0.252846 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4545.8 | 0.0816434 | 179.132ms | 7932 | 80 | 147.665 | 1664.08 | 0.0796873 | 1(Win) | true |
| simdjson (ondemand) | 3971.83 | 0.143665 | 203.527ms | 7932 | 320 | 2395.72 | 1904.55 | 0.0986791 | 2(Loss) | true |
| Glaze | 3398.92 | 0.0928119 | 237.165ms | 7932 | 80 | 341.336 | 2225.57 | 0.798975 | 3(Loss) | true |
| Jsonifier | 2135.33 | 0.13435 | 378.26ms | 7932 | 30 | 679.564 | 3542.57 | 0.222555 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 381.001 | 0.260305 | 1100.33ms | 4604 | 4890 | 4.40041e+06 | 11524.2 | 0.0212997 | 1(Win) | true |
| Jsonifier (two-stage) | 378.268 | 0.0695857 | 1231.55ms | 4604 | 40 | 2609.58 | 11607.4 | 0.0689456 | 2(Loss) | true |
| Glaze | 187.783 | 0.190952 | 2279.7ms | 4604 | 4890 | 9.74802e+06 | 23381.8 | 0.398867 | 3(Loss) | true |
| simdjson (ondemand) | 184.713 | 0.262799 | 2326.3ms | 4604 | 2560 | 9.98996e+06 | 23770.5 | 0.120299 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 673.899 | 0.0651312 | 1061.08ms | 4604 | 4890 | 88057.9 | 6515.4 | 0.0191066 | 1(Win) | true |
| Jsonifier (two-stage) | 563.174 | 0.0527999 | 1163.55ms | 4604 | 4890 | 82863.2 | 7796.38 | 0.013281 | 2(Loss) | true |
| Glaze | 249.623 | 0.0499314 | 2210ms | 4604 | 30 | 2314.03 | 17589.4 | 0.0149689 | 3(Loss) | true |
| simdjson (ondemand) | 238.148 | 0.0377727 | 2314.05ms | 4604 | 4890 | 237160 | 18436.9 | 0.0481214 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2019.24 | 0.261947 | 229.546ms | 4918 | 4890 | 181023 | 2322.74 | 0.486686 | 1(Win) | true |
| Glaze | 796.054 | 0.0847631 | 562.067ms | 4604 | 40 | 874.297 | 5515.6 | 0.0489281 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2284.45 | 0.168722 | 209.477ms | 4918 | 4890 | 58677 | 2053.08 | 1.25043 | 1(Win) | true |
| Glaze | 873.282 | 0.0609502 | 561.835ms | 4604 | 30 | 281.73 | 5027.83 | 0.069661 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1345.17 | 0.762084 | 1309.9ms | 18245 | 320 | 3.10949e+06 | 12935 | 0.533513 | 1(Win) | true |
| Jsonifier (two-stage) | 1273.18 | 0.270412 | 1334.03ms | 18245 | 4890 | 6.67833e+06 | 13666.4 | 0.0539052 | 2(Loss) | true |
| simdjson (ondemand) | 742.748 | 0.0455069 | 2429.44ms | 18245 | 30 | 3409.43 | 23426.2 | 0.0146581 | 3(Loss) | true |
| Glaze | 685.73 | 0.250482 | 2496.45ms | 18245 | 2560 | 1.03413e+07 | 25374.1 | 0.137241 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2087.44 | 0.0135846 | 1221.73ms | 18245 | 640 | 820.61 | 8335.49 | 0.0530207 | 1(Win) | true |
| Jsonifier (two-stage) | 1944.21 | 0.0188204 | 1316.86ms | 18245 | 320 | 907.841 | 8949.55 | 0.0342428 | 2(Loss) | true |
| simdjson (ondemand) | 895.409 | 0.0395727 | 2370.64ms | 18245 | 40 | 2365.36 | 19432.2 | 0.000385955 | 3(Loss) | true |
| Glaze | 864.104 | 0.0682675 | 2432.68ms | 18245 | 640 | 120939 | 20136.2 | 0.0254995 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6392.55 | 0.0703777 | 383.027ms | 24893 | 160 | 1092.94 | 3713.67 | 0.16013 | 1(Win) | true |
| Glaze | 2342.81 | 0.53599 | 1027.21ms | 24579 | 30 | 86275.8 | 10005.2 | 0.330583 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7214.9 | 0.116139 | 340.4ms | 24893 | 80 | 1168.27 | 3290.39 | 0.157408 | 1(Win) | true |
| Glaze | 2801.02 | 0.173095 | 891.279ms | 24579 | 40 | 8393.18 | 8368.5 | 0.244367 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4060.2 | 0.22886 | 116.343ms | 4604 | 1280 | 7840.18 | 1081.4 | 0.596371 | 1(Win) | true |
| Jsonifier (two-stage) | 2307.29 | 0.173837 | 204.391ms | 4604 | 80 | 875.468 | 1902.97 | 0.204523 | 2(Loss) | true |
| simdjson (ondemand) | 1921.39 | 0.0894749 | 244.121ms | 4604 | 40 | 167.225 | 2285.18 | 0.360086 | 3(Loss) | true |
| Jsonifier | 1563.48 | 0.242688 | 281.382ms | 4604 | 2560 | 118910 | 2808.29 | 1.37029 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 4469.68 | 0.140436 | 108.237ms | 4604 | 320 | 609.013 | 982.334 | 0.421001 | 1(Win) | true |
| Jsonifier (two-stage) | 2217 | 0.503299 | 194.54ms | 4604 | 1280 | 127175 | 1980.48 | 0.895238 | 2(Loss) | true |
| simdjson (ondemand) | 2006.42 | 0.107879 | 234.508ms | 4604 | 30 | 167.195 | 2188.33 | 0.0441541 | 3(Loss) | true |
| Jsonifier | 1708.27 | 0.103706 | 264.999ms | 4604 | 40 | 284.204 | 2570.28 | 0.268198 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7262.72 | 0.128717 | 255.443ms | 18245 | 30 | 285.289 | 2395.77 | 0.0736868 | 1(Win) | true |
| Jsonifier (two-stage) | 5746.34 | 0.170508 | 300.766ms | 18245 | 4890 | 130348 | 3027.98 | 0.460036 | 2(Loss) | true |
| simdjson (ondemand) | 4730.58 | 0.245693 | 355.427ms | 18245 | 4890 | 399350 | 3678.15 | 0.596559 | 3(Loss) | true |
| Jsonifier | 1760.87 | 0.224311 | 941.157ms | 18245 | 4890 | 2.40239e+06 | 9881.35 | 0.45142 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 7443.02 | 0.222981 | 247.562ms | 18245 | 320 | 8695.07 | 2337.73 | 0.166018 | 1(Win) | true |
| Jsonifier (two-stage) | 6314.48 | 0.122507 | 291.756ms | 18245 | 80 | 911.644 | 2755.54 | 0.0122496 | 2(Loss) | true |
| simdjson (ondemand) | 5367.49 | 0.0727275 | 346.13ms | 18245 | 160 | 889.331 | 3241.7 | 0.185899 | 3(Loss) | true |
| Jsonifier | 2055.14 | 0.016324 | 856.774ms | 18245 | 80 | 152.81 | 8466.49 | 0.172001 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 463.801 | 0.181116 | 267.429ms | 1219 | 40 | 824.358 | 2506.53 | 0.191534 | 1(Win) | true |
| Jsonifier | 447.21 | 0.263789 | 247.768ms | 1219 | 4890 | 229937 | 2599.52 | 0.684062 | 2(Loss) | true |
| Glaze | 235.389 | 0.590303 | 484.747ms | 1219 | 1280 | 1.08791e+06 | 4938.75 | 0.715168 | 3(Loss) | true |
| simdjson (ondemand) | 220.783 | 0.401808 | 498.666ms | 1219 | 2560 | 1.14592e+06 | 5265.48 | 0.3453 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 864.011 | 0.120837 | 201.294ms | 1219 | 4890 | 12926.4 | 1345.5 | 0.000109122 | 1(Win) | true |
| Jsonifier (two-stage) | 737.258 | 0.0382595 | 226.96ms | 1219 | 640 | 232.931 | 1576.83 | 0.0875201 | 2(Loss) | true |
| Glaze | 504.914 | 0.0505646 | 307.212ms | 1219 | 160 | 216.863 | 2302.43 | 0.0453531 | 3(Loss) | true |
| simdjson (ondemand) | 442.342 | 0.0456736 | 348.897ms | 1219 | 160 | 230.538 | 2628.12 | 0.017595 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 961.553 | 0.518922 | 138.712ms | 1251 | 160 | 6632.74 | 1240.75 | 0.736802 | 1(Win) | true |
| Glaze | 840.849 | 0.670188 | 150.253ms | 1181 | 30 | 2417.57 | 1339.47 | 1.64962 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1000.55 | 0.86415 | 124.086ms | 1251 | 320 | 33975.3 | 1192.39 | 0.577267 | 1(Win) | true |
| Glaze | 864.898 | 1.58467 | 132.026ms | 1181 | 320 | 136270 | 1302.22 | 0.00167979 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 820.838 | 0.460766 | 269.052ms | 2157 | 30 | 4000.06 | 2506.07 | 0.599459 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 816.883 | 0.112132 | 268.607ms | 2157 | 40 | 318.933 | 2518.2 | 0.172377 | 1(Tie) | true |
| simdjson (ondemand) | 364.563 | 0.526417 | 514.177ms | 2157 | 1280 | 1.12934e+06 | 5642.59 | 2.43992 | 3(Loss) | true |
| Glaze | 347.275 | 0.372906 | 513.882ms | 2157 | 2560 | 1.24909e+06 | 5923.47 | 0.14654 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1271.36 | 0.0380556 | 230.715ms | 2157 | 640 | 242.648 | 1618.01 | 0.0924057 | 1(Win) | true |
| Jsonifier (two-stage) | 1236.22 | 0.0249038 | 235.481ms | 2157 | 1280 | 219.813 | 1664.01 | 0.00267621 | 2(Loss) | true |
| Glaze | 823.093 | 0.0611593 | 339.048ms | 2157 | 4890 | 11424.5 | 2499.2 | 0.0123663 | 3(Loss) | true |
| simdjson (ondemand) | 771.021 | 0.0647191 | 355.662ms | 2157 | 80 | 238.519 | 2667.99 | 0.00234253 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1818.34 | 1.12372 | 132.84ms | 2566 | 640 | 146371 | 1345.8 | 0.860456 | 1(Win) | true |
| Glaze | 1113.27 | 0.406114 | 233.271ms | 2507 | 30 | 2282.04 | 2147.6 | 1.10635 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2280.07 | 0.084183 | 117.117ms | 2566 | 160 | 130.613 | 1073.27 | 0.0938436 | 1(Win) | true |
| Glaze | 1321.96 | 0.13545 | 193.518ms | 2507 | 40 | 240.046 | 1808.58 | 0.0225827 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1738.69 | 0.31545 | 74.3554ms | 1219 | 160 | 711.783 | 668.625 | 0.865504 | 1(Win) | true |
| Jsonifier | 1256.24 | 0.783563 | 105.357ms | 1219 | 30 | 1577.35 | 925.4 | 0.19489 | 2(Loss) | true |
| simdjson (ondemand) | 1040.51 | 0.203827 | 123.266ms | 1219 | 30 | 155.582 | 1117.27 | 0.540059 | 3(Loss) | true |
| Glaze | 1027.08 | 0.446243 | 105.498ms | 1219 | 4890 | 124754 | 1131.88 | 0.127206 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2247.52 | 0.14449 | 58.6621ms | 1219 | 160 | 89.3711 | 517.25 | 0.4379 | 1(Win) | true |
| Jsonifier (two-stage) | 2041.55 | 0.366119 | 64.1833ms | 1219 | 30 | 130.392 | 569.433 | 0.605109 | 2(Loss) | true |
| simdjson (ondemand) | 1556.97 | 1.16998 | 79.4182ms | 1219 | 320 | 24420.4 | 746.663 | 0.827953 | 3(Loss) | true |
| Jsonifier | 1279.45 | 0.52613 | 91.2005ms | 1219 | 2560 | 58504.5 | 908.619 | 0.833916 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2615.55 | 0.423591 | 79.4858ms | 2157 | 4890 | 54272.1 | 786.479 | 0.657687 | 1(Win) | true |
| Glaze | 2032.28 | 0.268809 | 114.563ms | 2157 | 30 | 222.097 | 1012.2 | 1.09761 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1547.8 | 0.360748 | 127.267ms | 2157 | 4890 | 112405 | 1329.03 | 3.34632 | -(Loss) | false |
| Jsonifier | 1516.25 | 0.190108 | 150.219ms | 2157 | 320 | 2128.67 | 1356.69 | 0.102376 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 3465.5 | 0.140652 | 67.2558ms | 2157 | 160 | 111.527 | 593.587 | 0.0820603 | 1(Win) | true |
| Jsonifier (two-stage) | 3289.78 | 0.291585 | 70.317ms | 2157 | 640 | 2127.54 | 625.292 | 0.766961 | 2(Loss) | true |
| simdjson (ondemand) | 2675.26 | 0.467736 | 85.1327ms | 2157 | 40 | 517.404 | 768.925 | 0.772138 | 3(Loss) | true |
| Jsonifier | 1638.84 | 0.364855 | 135.508ms | 2157 | 40 | 838.933 | 1255.2 | 0.346426 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 982.128 | 0.291092 | 337.173ms | 3450 | 2560 | 243446 | 3350.05 | 0.546833 | 1(Win) | true |
| Jsonifier (two-stage) | 958.383 | 0.228496 | 333.898ms | 3450 | 4890 | 300903 | 3433.05 | 0.548849 | 2(Loss) | true |
| Glaze | 840.607 | 0.312644 | 464.745ms | 3450 | 40 | 5989.79 | 3914.05 | 0.132254 | 3(Loss) | true |
| simdjson (ondemand) | 760.127 | 0.432768 | 424.231ms | 3450 | 1280 | 449145 | 4328.46 | 0.014983 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1483.48 | 0.0281376 | 333.607ms | 3450 | 640 | 249.245 | 2217.87 | 0.0133838 | 1(Win) | true |
| Jsonifier (two-stage) | 1422.44 | 0.0137394 | 342.428ms | 3450 | 2560 | 258.553 | 2313.05 | 0.0598653 | 2(Loss) | true |
| Glaze | 1124.96 | 0.0600146 | 415.45ms | 3450 | 4890 | 15065.6 | 2924.71 | 0.0154189 | 3(Loss) | true |
| simdjson (ondemand) | 1117.85 | 0.0720343 | 419.783ms | 3450 | 4890 | 21981.8 | 2943.32 | 0.123968 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7458.81 | 0.424882 | 50.4391ms | 3450 | 80 | 281.013 | 441.113 | 0.0707935 | 1(Win) | true |
| Glaze | 3003.22 | 0.15926 | 119.811ms | 3450 | 160 | 487.079 | 1095.55 | 0.192454 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10636.7 | 0.262057 | 36.0699ms | 3450 | 320 | 210.263 | 309.322 | 0.0252632 | 1(Win) | true |
| Glaze | 3831.47 | 0.204184 | 93.7643ms | 3450 | 40 | 122.974 | 858.725 | 0.119506 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1123.22 | 0.250218 | 353.282ms | 4321 | 4890 | 412086 | 3668.77 | 0.58198 | 1(Win) | true |
| Jsonifier (two-stage) | 1114.32 | 0.223477 | 361.301ms | 4321 | 4890 | 333984 | 3698.07 | 0.455493 | 2(Loss) | true |
| simdjson (ondemand) | 1023.87 | 0.395309 | 437.644ms | 4321 | 40 | 10125.4 | 4024.75 | 0.696198 | 3(Loss) | true |
| Glaze | 1001.04 | 0.402196 | 488.775ms | 4321 | 80 | 21929.5 | 4116.54 | 1.02242 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1722.33 | 0.0596225 | 332.376ms | 4321 | 4890 | 9950.97 | 2392.59 | 0.0552211 | 1(Win) | true |
| Jsonifier (two-stage) | 1604.79 | 0.0222485 | 370.334ms | 4321 | 640 | 208.889 | 2567.84 | 0.0527282 | 2(Loss) | true |
| simdjson (ondemand) | 1366.14 | 0.0869574 | 436.225ms | 4321 | 2560 | 17612.9 | 3016.4 | 0.0675795 | 3(Loss) | true |
| Glaze | 1329.57 | 0.0413247 | 455.793ms | 4321 | 320 | 524.95 | 3099.38 | 0.0642861 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7637.56 | 1.64546 | 62.1086ms | 4654 | 320 | 29259.5 | 581.128 | 0.210702 | 1(Win) | true |
| Glaze | 2505.91 | 0.292027 | 172.078ms | 4654 | 4890 | 130821 | 1771.17 | 1.06609 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11047 | 0.208481 | 45.5742ms | 4654 | 640 | 449.03 | 401.773 | 0.303874 | 1(Win) | true |
| Glaze | 2878.88 | 0.287585 | 151.355ms | 4654 | 4890 | 96127.1 | 1541.71 | 0.0494292 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3199.51 | 0.371767 | 112.825ms | 3450 | 80 | 1169.24 | 1028.34 | 0.480006 | 1(Win) | true |
| simdjson (ondemand) | 2439.06 | 0.140979 | 145.057ms | 3450 | 40 | 144.664 | 1348.95 | 0.0630517 | 2(Loss) | true |
| Jsonifier | 2270.69 | 0.346643 | 157.467ms | 3450 | 320 | 8073.06 | 1448.98 | 0.207259 | 3(Loss) | true |
| Glaze | 1679.67 | 0.313313 | 214.739ms | 3450 | 160 | 6026.51 | 1958.82 | 0.223528 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3961.14 | 0.0252797 | 116.062ms | 3450 | 2560 | 112.871 | 830.613 | 0.0255901 | 1(Win) | true |
| simdjson (ondemand) | 3039.97 | 0.0676526 | 142.999ms | 3450 | 320 | 171.561 | 1082.31 | 0.0705011 | 2(Loss) | true |
| Jsonifier | 2782.1 | 0.122595 | 153.401ms | 3450 | 80 | 168.161 | 1182.62 | 0.0253737 | 3(Loss) | true |
| Glaze | 1980.85 | 0.0283411 | 202.692ms | 3450 | 640 | 141.823 | 1660.99 | 0.0596991 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3511.27 | 0.181127 | 128.025ms | 4321 | 30 | 135.559 | 1173.6 | 0.150761 | 1(Win) | true |
| simdjson (ondemand) | 2901.58 | 0.172025 | 153.515ms | 4321 | 30 | 179.062 | 1420.2 | 0.119558 | 2(Loss) | true |
| Jsonifier | 2371.15 | 0.770254 | 190.256ms | 4321 | 30 | 5375.75 | 1737.9 | 0.203725 | 3(Loss) | true |
| Glaze | 1937.63 | 0.436195 | 234.317ms | 4321 | 30 | 2581.72 | 2126.73 | 0.650888 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4249.98 | 0.0486634 | 131.104ms | 4321 | 640 | 142.488 | 969.611 | 0.0716591 | 1(Win) | true |
| simdjson (ondemand) | 3579.42 | 0.0402031 | 151.008ms | 4321 | 640 | 137.102 | 1151.26 | 0.0466663 | 2(Loss) | true |
| Jsonifier | 2723.92 | 0.0567458 | 188.864ms | 4321 | 160 | 117.915 | 1512.83 | 0.055804 | 3(Loss) | true |
| Glaze | 2230.34 | 0.0826192 | 223.129ms | 4321 | 80 | 186.415 | 1847.62 | 0.0677002 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1283.97 | 0.454423 | 229.368ms | 2889 | 80 | 7606.75 | 2145.82 | 1.23126 | 1(Win) | true |
| Glaze | 1258.64 | 0.270722 | 236.953ms | 2889 | 160 | 5619.04 | 2189.01 | 0.00942297 | 2(Loss) | true |
| Jsonifier | 1222.68 | 0.290459 | 212.276ms | 2889 | 4890 | 209482 | 2253.37 | 0.33482 | 3(Loss) | true |
| simdjson (ondemand) | 1198.46 | 0.202208 | 245.255ms | 2889 | 40 | 864.379 | 2298.93 | 0.176943 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1876.69 | 0.0194636 | 199.54ms | 2889 | 2560 | 209.025 | 1468.1 | 0.0717887 | 1(Win) | true |
| Glaze | 1622.54 | 0.0815764 | 225.601ms | 2889 | 320 | 614.019 | 1698.05 | 0.0204236 | 2(Loss) | true |
| Jsonifier (two-stage) | 1602.57 | 0.060165 | 225.453ms | 2889 | 1280 | 1369.5 | 1719.22 | 0.0460995 | 3(Loss) | true |
| simdjson (ondemand) | 1420.17 | 0.0569303 | 248.105ms | 2889 | 320 | 390.344 | 1940.02 | 0.030274 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6969.22 | 0.521467 | 45.1142ms | 2963 | 1280 | 5722.14 | 405.459 | 0.398033 | 1(Win) | true |
| Glaze | 2908.15 | 0.976795 | 108.515ms | 2963 | 80 | 7206.56 | 971.663 | 0.372962 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10613.2 | 0.183004 | 31.9205ms | 2963 | 640 | 151.939 | 266.247 | 0.448013 | 1(Win) | true |
| Glaze | 3931.46 | 0.332128 | 82.4643ms | 2963 | 80 | 455.886 | 718.75 | 0.181197 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1567.87 | 0.144158 | 246.645ms | 3808 | 320 | 3567.82 | 2316.26 | 0.0998023 | 1(Win) | true |
| simdjson (ondemand) | 1527.22 | 0.118176 | 253.557ms | 3808 | 160 | 1263.48 | 2377.91 | 0.0123548 | 2(Loss) | true |
| Jsonifier | 1463.11 | 0.280331 | 233.376ms | 3808 | 4890 | 236750 | 2482.1 | 0.20878 | 3(Loss) | true |
| Glaze | 1288.23 | 0.237028 | 267.263ms | 3808 | 4890 | 218330 | 2819.05 | 0.552884 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2179.17 | 0.0579493 | 221.236ms | 3808 | 160 | 149.22 | 1666.5 | 0.00900171 | 1(Win) | true |
| Jsonifier (two-stage) | 1924.46 | 0.0575141 | 243.076ms | 3808 | 4890 | 5760.14 | 1887.07 | 0.0550291 | 2(Loss) | true |
| Glaze | 1846.15 | 0.0888429 | 251.386ms | 3808 | 4890 | 14935.3 | 1967.11 | 0.000432564 | 3(Loss) | true |
| simdjson (ondemand) | 1796.67 | 0.0958635 | 254.42ms | 3808 | 4890 | 18360 | 2021.29 | 0.0415188 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8168.72 | 0.341894 | 55.4926ms | 4300 | 2560 | 7541.41 | 502.012 | 2.43882 | 1(Win) | true |
| Glaze | 2404.14 | 0.574581 | 187.357ms | 4300 | 40 | 3842.2 | 1705.72 | 0.356442 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11113.4 | 0.147573 | 42.359ms | 4300 | 320 | 94.8871 | 368.997 | 0.0890027 | 1(Win) | true |
| Glaze | 3152.49 | 0.496411 | 128.914ms | 4300 | 2560 | 106746 | 1300.81 | 0.058043 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3413.2 | 0.747887 | 86.869ms | 2889 | 640 | 23325.1 | 807.208 | 1.39016 | 1(Win) | true |
| simdjson (ondemand) | 2988.65 | 0.163993 | 101.779ms | 2889 | 80 | 182.845 | 921.875 | 0.351304 | 2(Loss) | true |
| Glaze | 1998.09 | 0.367114 | 153.816ms | 2889 | 80 | 2050.02 | 1378.9 | 0.659198 | 3(Loss) | true |
| Jsonifier | 1855.92 | 0.335061 | 142.912ms | 2889 | 4890 | 120986 | 1484.53 | 0.41269 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3922.48 | 0.02226 | 89.4589ms | 2889 | 4890 | 119.546 | 702.404 | 0.0150173 | 1(Win) | true |
| simdjson (ondemand) | 3224.84 | 0.0953788 | 105.448ms | 2889 | 160 | 106.243 | 854.356 | 0.141388 | 2(Loss) | true |
| Jsonifier | 2341.6 | 0.0339204 | 128.453ms | 2889 | 1280 | 203.893 | 1176.62 | 0.0118203 | 3(Loss) | true |
| Glaze | 2123.13 | 0.0708626 | 153.793ms | 2889 | 320 | 270.598 | 1297.69 | 0.0240755 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4037.75 | 0.613964 | 96.358ms | 3808 | 640 | 19515.6 | 899.409 | 0.985974 | 1(Win) | true |
| simdjson (ondemand) | 3699.19 | 0.194777 | 108.144ms | 3808 | 40 | 146.256 | 981.725 | 0.0841064 | 2(Loss) | true |
| Glaze | 2302.61 | 0.54005 | 173.442ms | 3808 | 160 | 11607.5 | 1577.16 | 0.411227 | 3(Loss) | true |
| Jsonifier | 2140.28 | 1.85329 | 169.429ms | 3808 | 160 | 158220 | 1696.78 | 0.445545 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4561.44 | 0.064386 | 99.8053ms | 3808 | 640 | 168.172 | 796.15 | 0.124664 | 1(Win) | true |
| simdjson (ondemand) | 3936.04 | 0.0551867 | 112.53ms | 3808 | 640 | 165.93 | 922.652 | 0.0231954 | 2(Loss) | true |
| Jsonifier | 2525.59 | 0.0454744 | 168.352ms | 3808 | 320 | 136.821 | 1437.92 | 0.013038 | 3(Loss) | true |
| Glaze | 2472.69 | 0.0545826 | 172.297ms | 3808 | 320 | 205.642 | 1468.68 | 0.0487021 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1332.91 | 0.21762 | 358.248ms | 4557 | 40 | 2013.79 | 3260.45 | 0.1312 | 1(Win) | true |
| Jsonifier (two-stage) | 1213.08 | 0.0754557 | 387.173ms | 4557 | 30 | 219.223 | 3582.53 | 0.0697344 | 2(Loss) | true |
| simdjson (ondemand) | 1156.19 | 0.0888134 | 401.797ms | 4557 | 160 | 1783.11 | 3758.81 | 0.13053 | 3(Loss) | true |
| Glaze | 1150.06 | 0.127566 | 418.52ms | 4557 | 160 | 3717.99 | 3778.84 | 0.178282 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2004.95 | 0.0220124 | 314.296ms | 4557 | 1280 | 291.405 | 2167.59 | 0.0314191 | 1(Win) | true |
| Jsonifier (two-stage) | 1800.55 | 0.0346254 | 348.856ms | 4557 | 320 | 223.506 | 2413.65 | 0.00168316 | 2(Loss) | true |
| Glaze | 1630.7 | 0.0687599 | 374.982ms | 4557 | 160 | 537.281 | 2665.05 | 0.00093806 | 3(Loss) | true |
| simdjson (ondemand) | 1530.74 | 0.0666602 | 389.825ms | 4557 | 4890 | 17514.6 | 2839.09 | 0.0601939 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8728.83 | 0.847367 | 57.796ms | 4743 | 30 | 578.441 | 518.2 | 0.167526 | 1(Win) | true |
| Glaze | 3586.11 | 0.30826 | 134.702ms | 4743 | 30 | 453.54 | 1261.33 | 0.071404 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12839.1 | 0.199047 | 39.6739ms | 4743 | 4890 | 2404.68 | 352.305 | 0.223461 | 1(Win) | true |
| Glaze | 5139.37 | 0.371888 | 93.9036ms | 4743 | 2560 | 27425.3 | 880.123 | 0.153418 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1441.5 | 0.161481 | 384.46ms | 5312 | 40 | 1288.23 | 3514.35 | 0.134978 | 1(Win) | true |
| simdjson (ondemand) | 1326.35 | 0.249613 | 409.708ms | 5312 | 30 | 2726.81 | 3819.43 | 0.68628 | 2(Loss) | true |
| Glaze | 1266.49 | 0.252199 | 473.707ms | 5312 | 40 | 4070.64 | 3999.97 | 0.195591 | 3(Loss) | true |
| Jsonifier (two-stage) | 1205.08 | 0.238286 | 417.825ms | 5312 | 2560 | 256873 | 4203.79 | 1.26357 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2109.66 | 0.0275395 | 342.516ms | 5312 | 640 | 279.887 | 2401.29 | 0.00988954 | 1(Win) | true |
| Jsonifier (two-stage) | 1870.56 | 0.0201679 | 380.401ms | 5312 | 640 | 190.931 | 2708.24 | 0.054031 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1749.84 | 0.0283761 | 405.132ms | 5312 | 1280 | 863.84 | 2895.07 | 0.0135486 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1749.58 | 0.132844 | 398.692ms | 5312 | 80 | 1183.65 | 2895.51 | 0.00906657 | 3(Tie) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8672.23 | 0.461172 | 72.831ms | 5865 | 30 | 265.413 | 644.967 | 0.676414 | 1(Win) | true |
| Glaze | 2725.34 | 0.608619 | 196.846ms | 5865 | 1280 | 199708 | 2052.33 | 0.220815 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13070.5 | 0.566218 | 49.385ms | 5865 | 30 | 176.133 | 427.933 | 1.40542 | 1(Win) | true |
| Glaze | 3966.71 | 0.456126 | 138.704ms | 5865 | 2560 | 105897 | 1410.06 | 0.264177 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4217.68 | 0.262672 | 113.861ms | 4557 | 30 | 219.766 | 1030.4 | 0.332097 | 1(Win) | true |
| simdjson (ondemand) | 3614.01 | 0.132324 | 131.378ms | 4557 | 80 | 202.557 | 1202.51 | 0.00311837 | 2(Loss) | true |
| Jsonifier | 3247.57 | 0.507837 | 147.647ms | 4557 | 80 | 3694.72 | 1338.2 | 0.072806 | 3(Loss) | true |
| Glaze | 2556.74 | 0.296846 | 168.36ms | 4557 | 4890 | 124496 | 1699.78 | 0.652881 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5030.52 | 0.0541267 | 112.531ms | 4557 | 640 | 139.938 | 863.906 | 0.0148287 | 1(Win) | true |
| simdjson (ondemand) | 4182.77 | 0.122774 | 131.699ms | 4557 | 80 | 130.177 | 1039 | 0.0120294 | 2(Loss) | true |
| Jsonifier | 3693.76 | 0.093953 | 144.584ms | 4557 | 160 | 195.507 | 1176.55 | 0.0637864 | 3(Loss) | true |
| Glaze | 3138.42 | 0.0306877 | 167.905ms | 4557 | 1280 | 231.14 | 1384.74 | 0.00631849 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4341.97 | 0.166366 | 127.297ms | 5312 | 30 | 113.03 | 1166.73 | 0.364361 | 1(Win) | true |
| simdjson (ondemand) | 3986.3 | 0.301498 | 136.596ms | 5312 | 30 | 440.42 | 1270.83 | 0.0655308 | 2(Loss) | true |
| Jsonifier | 3168.44 | 0.483752 | 173.084ms | 5312 | 320 | 19143.5 | 1598.87 | 0.0144613 | 3(Loss) | true |
| Glaze | 2759.2 | 0.358146 | 189.03ms | 5312 | 2560 | 110691 | 1836.01 | 0.147445 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5078.23 | 0.0515961 | 126.435ms | 5312 | 640 | 169.553 | 997.575 | 0.0547904 | 1(Win) | true |
| simdjson (ondemand) | 4578.62 | 0.0374383 | 138.316ms | 5312 | 1280 | 219.629 | 1106.43 | 0.0521536 | 2(Loss) | true |
| Jsonifier | 3545.65 | 0.0239325 | 171.55ms | 5312 | 1280 | 149.661 | 1428.77 | 0.0172271 | 3(Loss) | true |
| Glaze | 3235.91 | 0.0829483 | 187.476ms | 5312 | 160 | 269.81 | 1565.53 | 0.0147692 | 4(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 2682.44 | 0.123749 | 8461.52ms | 466906 | 2560 | 1.08024e+08 | 165997 | 0.196581 | 1(Win) | true |
| Jsonifier | 2514.61 | 0.177605 | 9055.22ms | 466906 | 1280 | 1.26602e+08 | 177076 | 0.215311 | 2(Loss) | true |
| Glaze | 1206.66 | 0.0916198 | 9405.59ms | 466906 | 1280 | 1.46312e+08 | 369016 | 0.0524392 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 6690.1 | 0.0940029 | 6651.38ms | 466906 | 2560 | 1.00211e+07 | 66557.5 | 0.080947 | 1(Win) | true |
| Jsonifier | 5925.44 | 0.0895228 | 7425.81ms | 466906 | 1280 | 5.79288e+06 | 75146.5 | 0.171987 | 2(Loss) | true |
| Glaze | 1911.77 | 0.0446376 | 5933.98ms | 466906 | 1280 | 1.38357e+07 | 232913 | 0.0466901 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Android-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1585.21 | 0.175653 | 5353.3ms | 699405 | 640 | 3.49602e+08 | 420767 | 0.276008 | 1(Win) | true |
| Glaze | 1445.35 | 0.129636 | 5834.47ms | 699405 | 640 | 2.29053e+08 | 461482 | 0.148114 | 2(Loss) | true |
| simdjson (ondemand) | 676.522 | 0.258653 | 6797.44ms | 767297 | 80 | 6.26164e+08 | 1.08164e+06 | 0.255847 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Android-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2455.53 | 0.211527 | 6848.84ms | 699405 | 30 | 9.90422e+06 | 271634 | 0.0293937 | 1(Win) | true |
| Glaze | 2381.09 | 0.0727244 | 7132.39ms | 699405 | 640 | 2.6561e+07 | 280125 | 0.224881 | 2(Loss) | true |
| simdjson (ondemand) | 671.589 | 0.329505 | 6884.27ms | 767297 | 40 | 5.1559e+08 | 1.08958e+06 | 0.169533 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Android-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Android-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MiB/s) | RSE (%) | Total Run Time | File Size (Bytes) | Window Samples | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2379.53 | 0.0663511 | 6426.14ms | 631514 | 640 | 1.80494e+07 | 253100 | 0.0460635 | 1(Win) | true |
| Glaze | 1821.29 | 0.0277781 | 8429.18ms | 631514 | 1280 | 1.08e+07 | 330677 | 0.0155932 | 2(Loss) | true |
