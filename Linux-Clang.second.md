# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1021-aws using the Clang 24.0.0 compiler).  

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

> **How the sampling/convergence works (Intel(R) Xeon(R) 6975P-C-AVX512):**  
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
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3027.18 | 0.334801 | 5503.79ms | 824646 | 80 | 6.05232e+07 | 259794 | 0.279042 | 1.20982 | 3.31966 | 0.451635 | 0.0176587 | 0 | 0 | 1(Win) | true |
| Glaze | 982.997 | 0.210039 | 6181.69ms | 824646 | 80 | 2.25902e+08 | 800047 | 0.185158 | 2.22039 | 3.91253 | 0.643179 | 0.0137021 | 0 | 0 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3059.5 | 0.120736 | 5507.7ms | 824646 | 640 | 6.16438e+07 | 257050 | 0.0765273 | 1.19475 | 3.31925 | 0.451548 | 0.0171947 | 0 | 0 | 1(Win) | true |
| Glaze | 2877.47 | 0.252738 | 5674.7ms | 824646 | 160 | 7.6344e+07 | 273311 | 0.348938 | 1.27259 | 3.90324 | 0.640704 | 0.0130296 | 0 | 0 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3532.14 | 0.102338 | 7757.27ms | 532959 | 640 | 1.38793e+07 | 143899 | 0.133299 | 1.04273 | 3.47751 | 0.624255 | 0.00706778 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2994.37 | 0.062127 | 8375.35ms | 532959 | 1280 | 1.42347e+07 | 169742 | 0.0286353 | 1.23094 | 3.65067 | 0.653313 | 0.0102614 | 0 | 0 | 2(Loss) | true |
| Glaze | 2135.44 | 0.13646 | 5046.89ms | 532959 | 640 | 6.75156e+07 | 238016 | 0.0364574 | 1.72728 | 6.163 | 1.11328 | 0.0113815 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2000.11 | 0.237796 | 5214.47ms | 532959 | 40 | 1.46066e+07 | 254121 | 0.0365183 | 1.84094 | 4.16068 | 0.814299 | 0.0113236 | 0 | 0 | 4(Loss) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4352.19 | 0.129312 | 7492.35ms | 532959 | 1280 | 2.91917e+07 | 116785 | 0.246244 | 0.845156 | 3.02771 | 0.519771 | 0.00545265 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3765.97 | 0.0735387 | 7964.56ms | 532959 | 1280 | 1.26089e+07 | 134964 | 0.103401 | 0.979164 | 3.18067 | 0.544142 | 0.00713289 | 0 | 0 | 2(Loss) | true |
| Glaze | 2379.31 | 0.170479 | 5006.92ms | 532959 | 640 | 8.48804e+07 | 213621 | 0.0314222 | 1.54684 | 5.71411 | 1.00904 | 0.00922154 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2272.46 | 0.0957145 | 5106.55ms | 532959 | 320 | 1.46657e+07 | 223665 | 0.268618 | 1.62361 | 3.71028 | 0.70963 | 0.00858593 | 0 | 0 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 3815.73 | 0.109496 | 8527.28ms | 704785 | 640 | 2.38084e+07 | 176148 | 0.24581 | 0.957218 | 2.92878 | 0.497568 | 0.00629023 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 3801.78 | 0.170434 | 8603.42ms | 704785 | 160 | 1.45269e+07 | 176795 | 0.252613 | 0.969612 | 2.96304 | 0.511007 | 0.00708485 | 0 | 0 | 1(Tie) | true |
| Glaze | 2532.15 | 0.154589 | 5384.25ms | 704785 | 640 | 1.07764e+08 | 265440 | 0.305092 | 1.45379 | 5.83034 | 1.07956 | 0.00965135 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2405.15 | 0.0974279 | 5592.79ms | 704785 | 640 | 4.74435e+07 | 279457 | 0.173553 | 1.52494 | 3.74396 | 0.732276 | 0.00922168 | 0 | 0 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 4674.5 | 0.124421 | 8200.03ms | 704785 | 640 | 2.04838e+07 | 143788 | 0.221448 | 0.7853 | 2.60793 | 0.428464 | 0.00489445 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 4652.89 | 0.0752378 | 8221.81ms | 704785 | 1280 | 1.512e+07 | 144456 | 0.156459 | 0.791105 | 2.58867 | 0.418597 | 0.00447646 | 0 | 0 | 2(Loss) | true |
| Glaze | 2853.19 | 0.174653 | 5257.21ms | 704785 | 160 | 2.70845e+07 | 235573 | 0.139421 | 1.29238 | 5.49078 | 1.00071 | 0.0079884 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2714.1 | 0.0970633 | 5415.9ms | 704785 | 320 | 1.84893e+07 | 247645 | 0.00742548 | 1.35525 | 3.40384 | 0.653304 | 0.00726479 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1774.11 | 0.416774 | 8102.05ms | 2632 | 2560 | 89012.7 | 1414.83 | 0.754268 | 2.27743 | 6.29978 | 1.24202 | 0.00516376 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1475.23 | 0.42032 | 8163.56ms | 2632 | 2560 | 130934 | 1701.47 | 0.0252602 | 2.69165 | 8.03458 | 1.52888 | 0.00466375 | 0 | 0 | 2(Loss) | true |
| Glaze | 1282.99 | 0.15452 | 8160.22ms | 2632 | 320 | 2924.43 | 1956.42 | 0.354738 | 3.09094 | 11.3617 | 2.14742 | 0.00509831 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1166.22 | 0.28053 | 8132.04ms | 2632 | 1280 | 46663.8 | 2152.32 | 0.324357 | 3.3765 | 9.23368 | 1.80889 | 0.0087205 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2167.54 | 0.403293 | 8134.31ms | 2632 | 640 | 13959.2 | 1158.03 | 0.0552158 | 1.9094 | 5.35828 | 0.995821 | 0.00445538 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1760.26 | 0.494713 | 8123.37ms | 2632 | 2560 | 127399 | 1425.97 | 0.0139414 | 2.29371 | 7.09005 | 1.28268 | 0.00362174 | 0 | 0 | 2(Loss) | true |
| Glaze | 1691.45 | 0.234684 | 8126.19ms | 2632 | 40 | 485.153 | 1483.97 | 0.103996 | 2.38998 | 9.48784 | 1.70137 | 0.00405585 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1400.3 | 0.157609 | 8128.98ms | 2632 | 640 | 5108.24 | 1792.52 | 0.0652461 | 2.84536 | 7.49734 | 1.39552 | 0.00865905 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5182.65 | 0.223391 | 8023.92ms | 2632 | 320 | 374.583 | 484.322 | 0.00451642 | 0.910967 | 1.75114 | 0.285334 | 0.00379939 | 0 | 0 | 1(Win) | true |
| Glaze | 2060.29 | 0.695494 | 8080.49ms | 2632 | 1280 | 91899.7 | 1218.31 | 0.109343 | 1.98423 | 4.60754 | 0.726068 | 0.00458688 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7346.37 | 0.133531 | 8050.65ms | 2632 | 80 | 16.6525 | 341.675 | 0.117208 | 0.697127 | 1.62462 | 0.255319 | 0.0018997 | 0 | 0 | 1(Win) | true |
| Glaze | 2468.28 | 0.502716 | 8072.2ms | 2632 | 320 | 8363.31 | 1016.93 | 0.0515993 | 1.70033 | 4.25152 | 0.647416 | 0.0022927 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1897.59 | 0.435512 | 8149.35ms | 3370 | 2560 | 139282 | 1693.67 | 1.33188 | 2.09542 | 6.34956 | 1.21632 | 0.00461366 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1688.97 | 0.478832 | 8136.25ms | 3370 | 2560 | 212531 | 1902.86 | 0.624021 | 2.32339 | 6.97507 | 1.2911 | 0.00357961 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1459.26 | 0.487929 | 8146.04ms | 3370 | 160 | 18476.9 | 2202.41 | 0.450308 | 2.69905 | 7.39525 | 1.42789 | 0.00677671 | 0 | 0 | 3(Loss) | true |
| Glaze | 1395.6 | 0.273561 | 8167.7ms | 3370 | 30 | 1190.6 | 2302.87 | 0.238264 | 2.81286 | 10.735 | 2.07122 | 0.00405539 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2270.88 | 0.975129 | 8134.73ms | 3370 | 160 | 30472.9 | 1415.26 | 2.02703 | 1.79019 | 5.61128 | 1.02404 | 0.00364058 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1971.03 | 0.557777 | 8132.42ms | 3370 | 2560 | 211755 | 1630.56 | 0.22428 | 2.01603 | 6.23739 | 1.09881 | 0.0026916 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1719.6 | 0.608354 | 8119.04ms | 3370 | 160 | 20684.2 | 1868.97 | 0.159592 | 2.3126 | 6.03917 | 1.10504 | 0.00696958 | 0 | 0 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1710.1 | 0.140299 | 8128.93ms | 3370 | 80 | 556.18 | 1879.35 | 0.0172962 | 2.32546 | 9.26855 | 1.72285 | 0.00410237 | 0 | 0 | 3(Tie) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5626.52 | 0.366285 | 8070.19ms | 3643 | 40 | 204.615 | 617.475 | 0.160343 | 0.799039 | 1.79605 | 0.307164 | 0.00274499 | 0 | 0 | 1(Win) | true |
| Glaze | 2236.87 | 0.495964 | 8151.55ms | 3682 | 320 | 19397 | 1569.79 | 0.0888644 | 1.80093 | 4.51059 | 0.746334 | 0.00347807 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8041.28 | 0.0933564 | 8074.43ms | 3643 | 320 | 52.0602 | 432.05 | 0.289922 | 0.60168 | 1.63272 | 0.266264 | 0.0013725 | 0 | 0 | 1(Win) | true |
| Glaze | 2555.2 | 0.87 | 8117.82ms | 3682 | 640 | 91482.6 | 1374.23 | 0.400659 | 1.58678 | 4.14585 | 0.665943 | 0.0016444 | 0 | 0 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2341.93 | 0.705059 | 8064.64ms | 2632 | 1280 | 73094.9 | 1071.8 | 0.323736 | 1.77236 | 4.8674 | 0.94073 | 0.00382759 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2243.71 | 0.945405 | 8069.33ms | 2632 | 80 | 8948.76 | 1118.71 | 0.372918 | 1.85237 | 4.99316 | 0.93731 | 0.00492496 | 0 | 0 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1737.27 | 0.160468 | 8136.74ms | 2632 | 80 | 430.037 | 1444.84 | 0.0978575 | 2.32879 | 7.9886 | 1.50836 | 0.00659195 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1737.14 | 0.381328 | 8118.35ms | 2632 | 320 | 9715.1 | 1444.94 | 0.230861 | 2.33259 | 6.11626 | 1.18579 | 0.0078683 | 0 | 0 | 3(Tie) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 2649.83 | 0.851157 | 8052.79ms | 2632 | 160 | 10401 | 947.256 | 0.0507788 | 1.59624 | 4.57447 | 0.865502 | 0.00265957 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2627.42 | 0.895187 | 8047.6ms | 2632 | 80 | 5851.01 | 955.337 | 0.191971 | 1.60596 | 4.69947 | 0.862082 | 0.0034432 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 2268.53 | 0.410704 | 8071.85ms | 2632 | 2560 | 52866.5 | 1106.47 | 0.166637 | 1.82561 | 4.92819 | 0.894377 | 0.00511968 | 0 | 0 | 3(Loss) | true |
| Glaze | 2210.6 | 0.276738 | 8103.4ms | 2632 | 2560 | 25277.3 | 1135.47 | 0.0869957 | 1.87057 | 6.92059 | 1.2462 | 0.00371702 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2613.07 | 0.913613 | 8101.46ms | 3370 | 40 | 5050.58 | 1229.92 | 0.149514 | 1.58555 | 4.41721 | 0.802374 | 0.00357567 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2274.53 | 0.238361 | 8113.36ms | 3370 | 80 | 907.481 | 1412.99 | 0.210103 | 1.78521 | 4.86914 | 0.920772 | 0.00613872 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2251.51 | 0.413441 | 8102.57ms | 3370 | 2560 | 89161.6 | 1427.43 | 0.0612269 | 1.79332 | 5.21187 | 0.98457 | 0.00404534 | 0 | 0 | 3(Loss) | true |
| Glaze | 1873.45 | 0.244562 | 8089.85ms | 3370 | 80 | 1408.13 | 1715.49 | 0.258005 | 2.13296 | 8.06973 | 1.55668 | 0.00433234 | 0 | 0 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2895.57 | 0.555942 | 8065.5ms | 3370 | 2560 | 97474.5 | 1109.93 | 0.218636 | 1.42726 | 4.18784 | 0.743622 | 0.00274515 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2809.09 | 0.392732 | 8062.16ms | 3370 | 30 | 605.679 | 1144.1 | 0.292201 | 1.47402 | 4.03264 | 0.71365 | 0.00411474 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2545.08 | 0.367785 | 8109.31ms | 3370 | 320 | 6902.35 | 1262.78 | 0.246119 | 1.61123 | 4.97893 | 0.925816 | 0.00311665 | 0 | 0 | 3(Loss) | true |
| Glaze | 2264.66 | 0.118173 | 8130.41ms | 3370 | 160 | 449.998 | 1419.14 | 0.0127734 | 1.79345 | 7.23323 | 1.35193 | 0.00331788 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 737.15 | 0.196976 | 8351.58ms | 4953 | 2560 | 407843 | 6407.86 | 0.0260856 | 5.11237 | 24.9671 | 4.55886 | 0.00654188 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 699.605 | 0.256846 | 8359.89ms | 4953 | 1280 | 384935 | 6751.74 | 0.0225701 | 5.38573 | 25.8328 | 5.01817 | 0.00780319 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 563.612 | 0.171739 | 8418.24ms | 4953 | 2560 | 530339 | 8380.86 | 0.0458099 | 6.66599 | 29.5367 | 5.33031 | 0.00972659 | 0 | 0 | 3(Loss) | true |
| Glaze | 544.704 | 0.184097 | 8489.76ms | 4953 | 2560 | 652451 | 8671.76 | 0.016557 | 6.86866 | 31.1264 | 5.80295 | 0.0140931 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 929.827 | 0.0900629 | 8358.17ms | 4953 | 320 | 6698.44 | 5080.03 | 0.170047 | 4.10856 | 20.7834 | 3.58046 | 0.00511559 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 863.478 | 0.216375 | 8367.39ms | 4953 | 40 | 5604.14 | 5470.38 | 0.212655 | 4.41443 | 21.6927 | 4.05068 | 0.00581466 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 651.922 | 0.405278 | 8524.54ms | 4953 | 320 | 275931 | 7245.57 | 0.296922 | 5.78517 | 25.8466 | 4.48314 | 0.00931948 | 0 | 0 | 3(Loss) | true |
| Glaze | 633.089 | 0.206144 | 8475.7ms | 4953 | 2560 | 605601 | 7461.11 | 0.168956 | 5.91961 | 26.9728 | 4.82738 | 0.0122083 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1290.87 | 0.179609 | 8216.93ms | 4630 | 40 | 1509.79 | 3420.57 | 0.160317 | 2.98961 | 9.373 | 0.775594 | 0.00215983 | 0 | 0 | 1(Win) | true |
| Glaze | 677.6 | 0.160951 | 8370.15ms | 4630 | 2560 | 281605 | 6516.4 | 0.186082 | 5.56851 | 9.8257 | 0.694817 | 0.00238307 | 0 | 0 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1355.91 | 0.269873 | 8213.64ms | 4630 | 30 | 2317.09 | 3256.5 | 0.0480858 | 2.86469 | 9.26199 | 0.749892 | 0.00107991 | 0 | 0 | 1(Win) | true |
| Glaze | 703.313 | 0.205187 | 8368.94ms | 4630 | 2560 | 424821 | 6278.16 | 0.266193 | 5.35017 | 9.22614 | 0.568037 | 0.00120545 | 0 | 0 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1561.76 | 0.136141 | 8359.15ms | 11902 | 40 | 3916.05 | 7267.82 | 0.199793 | 2.42968 | 11.9293 | 2.14031 | 0.00369686 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1544.46 | 0.183361 | 8461.07ms | 11902 | 2560 | 464876 | 7349.24 | 0.443737 | 2.43529 | 11.3302 | 2.06192 | 0.00314653 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1293.17 | 0.159469 | 8512.75ms | 11902 | 2560 | 501562 | 8777.38 | 0.324138 | 2.90135 | 12.6805 | 2.23778 | 0.00425208 | 0 | 0 | 3(Loss) | true |
| Glaze | 1048.94 | 0.150465 | 8589.6ms | 11902 | 2560 | 678651 | 10821 | 0.17457 | 3.56343 | 15.7726 | 2.94026 | 0.00638765 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1902.95 | 0.195086 | 8384.59ms | 11902 | 2560 | 346639 | 5964.76 | 0.104496 | 1.98647 | 10.2112 | 1.73887 | 0.0024087 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1853.65 | 0.230135 | 8409.19ms | 11902 | 2560 | 508382 | 6123.38 | 0.281582 | 2.03028 | 9.61015 | 1.65989 | 0.00232015 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1474.36 | 0.453369 | 8513.38ms | 11902 | 1280 | 1.55935e+06 | 7698.66 | 0.117335 | 2.5298 | 11.1953 | 1.89741 | 0.00414886 | 0 | 0 | 3(Loss) | true |
| Glaze | 1160.13 | 0.119685 | 8572.19ms | 11902 | 2560 | 351027 | 9783.9 | 0.117354 | 3.23397 | 14.2541 | 2.57755 | 0.00608741 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3540.56 | 0.413623 | 8251.36ms | 14795 | 1280 | 347781 | 3985.14 | 0.0398121 | 1.07627 | 3.39872 | 0.378169 | 0.00101592 | 0 | 0 | 1(Win) | true |
| Glaze | 2233.56 | 0.28257 | 8397.17ms | 14795 | 2560 | 815691 | 6317.09 | 0.497814 | 1.67978 | 4.51889 | 0.537412 | 0.00178858 | 0 | 0 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3693.6 | 0.311087 | 8219.11ms | 14795 | 2560 | 361521 | 3820.02 | 0.0156123 | 1.02942 | 3.37661 | 0.372829 | 0.00063564 | 0 | 0 | 1(Win) | true |
| Glaze | 2371.82 | 0.460403 | 8371.69ms | 14795 | 2560 | 1.92036e+06 | 5948.86 | 0.120744 | 1.58501 | 4.26807 | 0.486652 | 0.0014364 | 0 | 0 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9537.89 | 1.00538 | 8007.59ms | 4953 | 320 | 7933.16 | 495.241 | 0.315867 | 0.493536 | 0.892388 | 0.136079 | 0.00201898 | 0 | 0 | 1(Win) | true |
| Glaze | 7891.57 | 0.197088 | 8028.2ms | 4953 | 160 | 222.663 | 598.556 | 0.392112 | 0.573646 | 1.38139 | 0.175853 | 0.00222088 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 5697.2 | 0.359772 | 8054.3ms | 4953 | 2560 | 22777.7 | 829.1 | 0.189428 | 0.755727 | 1.78519 | 0.166971 | 0.00242593 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 4797.28 | 0.683865 | 8053.37ms | 4953 | 640 | 29018 | 984.631 | 0.193339 | 0.874741 | 2.47648 | 0.424591 | 0.00293004 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11692.7 | 1.1129 | 8019.12ms | 4953 | 2560 | 51744.4 | 403.976 | 1.29214 | 0.418548 | 0.858672 | 0.128407 | 0.00101217 | 0 | 0 | 1(Win) | true |
| Glaze | 9567.89 | 0.191879 | 8016.87ms | 4953 | 80 | 71.7872 | 493.688 | 0.0531996 | 0.493141 | 1.34747 | 0.168585 | 0.00121896 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 6240.83 | 0.953162 | 8062.41ms | 4953 | 1280 | 66618.6 | 756.878 | 0.242949 | 0.691929 | 1.75126 | 0.159298 | 0.00132511 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 5468.49 | 0.503022 | 8103.33ms | 4953 | 1280 | 24165 | 863.776 | 0.602784 | 0.782229 | 2.44236 | 0.417121 | 0.00189752 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13438 | 0.67675 | 8052.73ms | 11902 | 2560 | 83649.8 | 844.664 | 0.0707142 | 0.316783 | 0.718199 | 0.0841036 | 0.00109314 | 0 | 0 | 1(Win) | true |
| Glaze | 10612.5 | 0.347422 | 8122.98ms | 11902 | 80 | 1104.61 | 1069.55 | 0.177961 | 0.390565 | 1.1672 | 0.115947 | 0.00100823 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9311.49 | 0.750026 | 8153.26ms | 11902 | 1280 | 106995 | 1218.99 | 0.374852 | 0.439033 | 1.14981 | 0.0894808 | 0.000925265 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 7906.09 | 0.583822 | 8142ms | 11902 | 2560 | 179853 | 1435.68 | 0.127444 | 0.506575 | 1.51605 | 0.217527 | 0.00134576 | 0 | 0 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15433.5 | 0.947995 | 8073.61ms | 11902 | 160 | 7777.6 | 735.456 | 0.466064 | 0.283888 | 0.703579 | 0.0809108 | 0.000673206 | 0 | 0 | 1(Win) | true |
| Glaze | 11801.8 | 0.300782 | 8100.72ms | 11902 | 40 | 334.743 | 961.775 | 0.0598211 | 0.35816 | 1.153 | 0.112922 | 0.000588136 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9449.95 | 0.770372 | 8165.98ms | 11902 | 2560 | 219191 | 1201.13 | 0.360002 | 0.429321 | 1.13569 | 0.0862887 | 0.000590992 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 8688.75 | 0.914788 | 8132.76ms | 11902 | 1280 | 182800 | 1306.36 | 0.113199 | 0.467349 | 1.50185 | 0.214419 | 0.00092579 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1093.24 | 0.564429 | 8172.33ms | 3223 | 40 | 10073.3 | 2811.55 | 0.46906 | 3.56981 | 11.0028 | 2.13124 | 0.00637605 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 945.364 | 0.42113 | 8197.57ms | 3223 | 1280 | 239974 | 3251.33 | 0.48726 | 4.04975 | 12.4741 | 2.43438 | 0.00571163 | 0 | 0 | 2(Loss) | true |
| Glaze | 832.362 | 0.845156 | 8252.52ms | 3223 | 30 | 29220.7 | 3692.73 | 0.0279907 | 4.57981 | 15.22 | 2.9153 | 0.00639156 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 782.045 | 0.345636 | 8316.55ms | 3223 | 160 | 29526.7 | 3930.32 | 0.000318039 | 4.92198 | 14.8281 | 2.7189 | 0.010365 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1305.87 | 0.450345 | 8179.42ms | 3223 | 160 | 17977.5 | 2353.74 | 0.547439 | 3.00722 | 9.65033 | 1.76451 | 0.00458812 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1148.52 | 0.372399 | 8168.85ms | 3223 | 2560 | 254273 | 2676.22 | 0.125641 | 3.37596 | 11.1213 | 2.06764 | 0.00445431 | 0 | 0 | 2(Loss) | true |
| Glaze | 1026.3 | 0.404414 | 8197.77ms | 3223 | 30 | 4400.96 | 2994.93 | 0.105622 | 3.78895 | 13.4406 | 2.46261 | 0.0055952 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 902.196 | 0.354995 | 8258.94ms | 3223 | 2560 | 374459 | 3406.9 | 0.874864 | 4.23101 | 13.2851 | 2.31182 | 0.00894268 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4080.42 | 0.125699 | 8047.97ms | 3223 | 320 | 286.897 | 753.278 | 0.102364 | 1.07468 | 2.48185 | 0.328886 | 0.00279243 | 0 | 0 | 1(Win) | true |
| Glaze | 1776.31 | 0.464622 | 8122.76ms | 3223 | 2560 | 165471 | 1730.38 | 0.231518 | 2.23759 | 5.2656 | 0.793983 | 0.0034783 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4971.74 | 0.359073 | 8070.72ms | 3223 | 30 | 147.84 | 618.233 | 0.0592736 | 0.916279 | 2.31679 | 0.290413 | 0.00155135 | 0 | 0 | 1(Win) | true |
| Glaze | 2122.15 | 0.389545 | 8090.7ms | 3223 | 2560 | 81493.8 | 1448.39 | 0.224288 | 1.90762 | 4.63978 | 0.652498 | 0.00158383 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1629.4 | 0.362208 | 8232.95ms | 5839 | 160 | 24516.6 | 3417.53 | 0.108383 | 2.3733 | 7.83679 | 1.48587 | 0.00352586 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1598.16 | 0.322023 | 8234.24ms | 5839 | 2560 | 322294 | 3484.33 | 0.337891 | 2.39452 | 7.52372 | 1.41531 | 0.00378831 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1364.29 | 0.259363 | 8301.52ms | 5839 | 2560 | 286891 | 4081.6 | 0.0471598 | 2.79463 | 8.53519 | 1.52852 | 0.00591771 | 0 | 0 | 3(Loss) | true |
| Glaze | 1207.56 | 0.205981 | 8246.36ms | 5839 | 80 | 7217.75 | 4611.35 | 0.0698873 | 3.16932 | 11.1596 | 2.17674 | 0.00461552 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1915.58 | 0.25463 | 8232.74ms | 5839 | 2560 | 140260 | 2906.96 | 0.134422 | 2.02268 | 7.09009 | 1.28344 | 0.00257924 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1847.23 | 0.532358 | 8218.73ms | 5839 | 1280 | 329652 | 3014.52 | 0.0954367 | 2.08585 | 6.77703 | 1.21288 | 0.00301863 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1575.06 | 0.301534 | 8252.57ms | 5839 | 2560 | 290936 | 3535.43 | 0.277757 | 2.43298 | 7.68351 | 1.30382 | 0.0051659 | 0 | 0 | 3(Loss) | true |
| Glaze | 1326.95 | 0.267124 | 8286.81ms | 5839 | 1280 | 160843 | 4196.46 | 0.165398 | 2.88488 | 10.3074 | 1.95256 | 0.00375813 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5735.14 | 0.136339 | 8123.23ms | 6938 | 320 | 791.718 | 1153.69 | 0.156264 | 0.721993 | 1.855 | 0.283223 | 0.00144089 | 0 | 0 | 1(Win) | true |
| Glaze | 1827.72 | 0.439685 | 8208.21ms | 6960 | 1280 | 326357 | 3631.62 | 0.0894977 | 2.0984 | 4.25848 | 0.712788 | 0.00208962 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6615.02 | 0.241947 | 8084.5ms | 6938 | 1280 | 7496.47 | 1000.24 | 0.112678 | 0.638556 | 1.78784 | 0.267368 | 0.00072416 | 0 | 0 | 1(Win) | true |
| Glaze | 2214.19 | 0.456749 | 8189.13ms | 6960 | 1280 | 239969 | 2997.75 | 0.917896 | 1.75267 | 3.8602 | 0.62773 | 0.00127773 | 0 | 0 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 3611.66 | 0.656845 | 8088.94ms | 3223 | 2560 | 79996.9 | 851.047 | 0.477177 | 1.17633 | 2.92274 | 0.368911 | 0.00429712 | 0 | 0 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 3603.05 | 0.438317 | 8077.45ms | 3223 | 320 | 4474.13 | 853.081 | 0.313317 | 1.19011 | 2.8942 | 0.546075 | 0.003412 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 2998 | 0.486312 | 8072.14ms | 3223 | 2560 | 63639.5 | 1025.25 | 0.520662 | 1.39091 | 3.55229 | 0.611234 | 0.00560195 | 0 | 0 | 3(Loss) | true |
| Glaze | 2613.45 | 0.159147 | 8097.95ms | 3223 | 640 | 2242.16 | 1176.1 | 0.152349 | 1.58153 | 4.51226 | 0.791189 | 0.00479222 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4191.73 | 0.49287 | 8092.41ms | 3223 | 640 | 8359.47 | 733.275 | 0.104728 | 1.0437 | 2.86534 | 0.35619 | 0.00271292 | 0 | 0 | 1(Win) | true |
| Jsonifier | 4038.47 | 0.595167 | 8076.9ms | 3223 | 320 | 6566.22 | 761.103 | 0.112216 | 1.08776 | 2.83773 | 0.533355 | 0.00186356 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 3472.39 | 1.30748 | 8094.67ms | 3223 | 640 | 85726 | 885.181 | 1.18884 | 1.21948 | 3.36179 | 0.569658 | 0.00392976 | 0 | 0 | 3(Loss) | true |
| Glaze | 3024.52 | 0.233619 | 8085.65ms | 3223 | 2560 | 14429.9 | 1016.26 | 0.411809 | 1.38326 | 4.32269 | 0.750544 | 0.00268662 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5779.34 | 0.115167 | 8034.55ms | 5839 | 320 | 394.025 | 963.519 | 0.257533 | 0.730131 | 1.90837 | 0.341497 | 0.00219804 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 5615.14 | 0.0660352 | 8042.64ms | 5839 | 640 | 274.466 | 991.695 | 0.435321 | 0.750771 | 1.95222 | 0.218702 | 0.00233773 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 4570.95 | 0.429798 | 8052.31ms | 5839 | 2560 | 70183.3 | 1218.24 | 1.39297 | 0.897225 | 2.35469 | 0.373695 | 0.00319886 | 0 | 0 | 3(Loss) | true |
| Glaze | 3975.94 | 0.120893 | 8091.26ms | 5839 | 160 | 458.689 | 1400.55 | 0.208411 | 1.02283 | 3.30553 | 0.558829 | 0.00239767 | 0 | 0 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6443.72 | 0.254568 | 8038.56ms | 5839 | 40 | 193.584 | 864.175 | 0.337331 | 0.665435 | 1.87549 | 0.334475 | 0.00128875 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 6293.78 | 0.173872 | 8034.8ms | 5839 | 80 | 189.323 | 884.763 | 0.091917 | 0.679847 | 1.92053 | 0.21168 | 0.00146857 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 5569.8 | 0.844838 | 8058.26ms | 5839 | 30 | 2140.25 | 999.767 | 0.0767434 | 0.755877 | 2.20603 | 0.342182 | 0.00231775 | 0 | 0 | 3(Loss) | true |
| Glaze | 4456.18 | 0.0859222 | 8079.03ms | 5839 | 320 | 368.903 | 1249.61 | 0.0300003 | 0.922568 | 3.20038 | 0.536393 | 0.0013717 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1189.65 | 0.453963 | 8277.84ms | 4857 | 30 | 9372.53 | 3893.57 | 0.268683 | 3.22983 | 9.10724 | 1.82009 | 0.00472857 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1119.56 | 0.453957 | 8268.67ms | 4857 | 40 | 14110.1 | 4137.32 | 0.22185 | 3.42919 | 10.35 | 2.03291 | 0.00427218 | 0 | 0 | 2(Loss) | true |
| Glaze | 1032.17 | 0.298164 | 8274.71ms | 4857 | 2560 | 458341 | 4487.65 | 0.188999 | 3.67009 | 12.2582 | 2.3497 | 0.00421476 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 922.977 | 0.261637 | 8283.05ms | 4857 | 2560 | 441361 | 5018.54 | 0.0378662 | 4.09949 | 12.5368 | 2.23245 | 0.00829023 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1564.79 | 0.361515 | 8234.01ms | 4857 | 2560 | 293168 | 2960.14 | 0.378847 | 2.45131 | 6.87709 | 1.3078 | 0.00270647 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1493.35 | 0.273956 | 8228.82ms | 4857 | 80 | 5776.52 | 3101.75 | 0.0660481 | 2.60109 | 8.14536 | 1.52872 | 0.00210778 | 0 | 0 | 2(Loss) | true |
| Glaze | 1457.2 | 0.209617 | 8211.61ms | 4857 | 2560 | 113655 | 3178.7 | 0.489332 | 2.64999 | 9.22874 | 1.66276 | 0.0029175 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1168.72 | 0.192153 | 8219.94ms | 4857 | 2560 | 148474 | 3963.31 | 0.133263 | 3.27401 | 10.0595 | 1.67346 | 0.00859134 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5866.91 | 0.267798 | 8048.17ms | 4857 | 80 | 357.62 | 789.513 | 0.16281 | 0.743427 | 1.66749 | 0.261272 | 0.0022519 | 0 | 0 | 1(Win) | true |
| Glaze | 1786.09 | 0.540042 | 8134.77ms | 4857 | 1280 | 251070 | 2593.37 | 0.317163 | 2.17099 | 4.22216 | 0.647521 | 0.0022667 | 0 | 0 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7164.64 | 0.0997018 | 8043.64ms | 4857 | 640 | 265.909 | 646.508 | 0.559223 | 0.629813 | 1.59893 | 0.245007 | 0.00102944 | 0 | 0 | 1(Win) | true |
| Glaze | 2099.31 | 0.685979 | 8116.79ms | 4857 | 640 | 146618 | 2206.44 | 0.073135 | 1.8682 | 3.65328 | 0.525428 | 0.00105711 | 0 | 0 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1545.2 | 0.428934 | 8242.34ms | 6701 | 1280 | 402813 | 4135.76 | 0.0206322 | 2.45832 | 7.63871 | 1.49702 | 0.00335608 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1449.6 | 0.280998 | 8265.94ms | 6701 | 2560 | 392850 | 4408.5 | 0.314291 | 2.62413 | 7.83694 | 1.49705 | 0.00303814 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1245.46 | 0.204766 | 8288.95ms | 6701 | 40 | 4415.61 | 5131.07 | 0.0742761 | 3.06851 | 9.29757 | 1.63289 | 0.0066408 | 0 | 0 | 3(Loss) | true |
| Glaze | 1217.23 | 0.253793 | 8316.61ms | 6701 | 2560 | 454496 | 5250.09 | 0.0724471 | 3.104 | 11.0863 | 2.18408 | 0.00362061 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2022.25 | 0.316836 | 8224.89ms | 6701 | 2560 | 256637 | 3160.13 | 0.0394656 | 1.90429 | 6.1061 | 1.14684 | 0.00228464 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1868.03 | 0.548254 | 8263.16ms | 6701 | 640 | 225142 | 3421.03 | 0.290277 | 2.06173 | 6.33383 | 1.15356 | 0.00191389 | 0 | 0 | 2(Loss) | true |
| Glaze | 1669.16 | 0.0809946 | 8258.87ms | 6701 | 640 | 6154.29 | 3828.63 | 0.195876 | 2.30641 | 8.97359 | 1.70437 | 0.0022942 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1545.92 | 0.116286 | 8253.2ms | 6701 | 160 | 3697.24 | 4133.82 | 0.111003 | 2.48661 | 7.57051 | 1.24235 | 0.00655779 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6573.73 | 0.162481 | 8115.7ms | 7376 | 80 | 241.831 | 1070.06 | 0.122506 | 0.638995 | 1.56752 | 0.270472 | 0.00135575 | 0 | 0 | 1(Win) | true |
| Glaze | 1689.15 | 0.405038 | 8273.83ms | 7376 | 1280 | 364171 | 4164.4 | 0.0858641 | 2.26078 | 4.58812 | 0.725055 | 0.00171661 | 0 | 0 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7862.48 | 0.167881 | 8086.3ms | 7376 | 30 | 67.6782 | 894.667 | 0.253997 | 0.546104 | 1.48685 | 0.251898 | 0.000677874 | 0 | 0 | 1(Win) | true |
| Glaze | 1670.57 | 0.282921 | 8283.89ms | 7376 | 2560 | 363316 | 4210.73 | 0.51817 | 2.285 | 4.21015 | 0.64466 | 0.000807782 | 0 | 0 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3155.14 | 0.0907965 | 8048.87ms | 4857 | 320 | 568.574 | 1468.08 | 0.0512738 | 1.28434 | 3.817 | 0.616026 | 0.00269328 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2894.55 | 0.382698 | 8095.46ms | 4857 | 40 | 1500.19 | 1600.25 | 0.293879 | 1.3899 | 4.13939 | 0.744492 | 0.0036957 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2306.15 | 0.150276 | 8089.55ms | 4857 | 80 | 728.834 | 2008.54 | 0.248933 | 1.71971 | 5.18695 | 1.3008 | 0.0032376 | 0 | 0 | 3(Loss) | true |
| Glaze | 1901.93 | 0.3145 | 8113.8ms | 4857 | 2560 | 150187 | 2435.42 | 0.444454 | 2.0501 | 7.89726 | 1.51328 | 0.00382277 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3477.51 | 0.175536 | 8051.02ms | 4857 | 160 | 874.692 | 1331.99 | 0.0768935 | 1.18136 | 3.59646 | 0.55631 | 0.00208333 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3439.26 | 0.23104 | 8080.62ms | 4857 | 40 | 387.292 | 1346.8 | 0.269049 | 1.18606 | 3.57134 | 0.612106 | 0.00325818 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2440.01 | 0.121645 | 8084.14ms | 4857 | 160 | 853.223 | 1898.35 | 0.307216 | 1.63048 | 4.96726 | 1.2411 | 0.00295707 | 0 | 0 | 3(Loss) | true |
| Glaze | 2199.62 | 0.213968 | 8095.02ms | 4857 | 80 | 1624.15 | 2105.81 | 0.0267046 | 1.79394 | 7.33086 | 1.38254 | 0.0028181 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3827.08 | 0.0557986 | 8101.04ms | 6701 | 640 | 555.61 | 1669.83 | 0.166282 | 1.04799 | 3.10357 | 0.475899 | 0.00216595 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3714.65 | 0.313924 | 8128.04ms | 6701 | 2560 | 74667.7 | 1720.37 | 0.0776234 | 1.07243 | 3.22892 | 0.558425 | 0.00273974 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2665.94 | 0.689243 | 8149.58ms | 6701 | 640 | 174704 | 2397.12 | 0.066507 | 1.46083 | 4.88211 | 1.14864 | 0.00220933 | 0 | 0 | 3(Loss) | true |
| Glaze | 2138.36 | 0.208647 | 8207.57ms | 6701 | 160 | 6221.04 | 2988.54 | 0.0931504 | 1.81481 | 7.59305 | 1.52022 | 0.00373079 | 0 | 0 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 4400.01 | 0.243599 | 8109.7ms | 6701 | 40 | 500.708 | 1452.4 | 0.279215 | 0.919725 | 2.81719 | 0.462468 | 0.00241382 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 4113.69 | 0.490307 | 8129.64ms | 6701 | 640 | 37130.8 | 1553.49 | 0.0265602 | 0.977894 | 2.94374 | 0.432622 | 0.00171849 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2825.34 | 0.386812 | 8135.71ms | 6701 | 2560 | 195965 | 2261.88 | 0.0668276 | 1.37974 | 4.72035 | 1.10536 | 0.00177376 | 0 | 0 | 3(Loss) | true |
| Glaze | 2396.22 | 0.294094 | 8154.24ms | 6701 | 2560 | 157485 | 2666.94 | 0.166872 | 1.61447 | 7.18132 | 1.42546 | 0.00251158 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1093.17 | 0.181548 | 8097.21ms | 1691 | 320 | 2295.33 | 1475.22 | 0.199149 | 3.71961 | 7.43715 | 1.44237 | 0.00939718 | 0 | 0 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1060.36 | 0.14898 | 8135.03ms | 1691 | 320 | 1642.82 | 1520.87 | 0.0337092 | 3.81861 | 10.4347 | 1.98581 | 0.00826988 | 0 | 0 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1059.26 | 0.401823 | 8082.27ms | 1691 | 2560 | 95806.1 | 1522.45 | 0.254942 | 3.78637 | 8.34299 | 1.58427 | 0.00771109 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) | 840.802 | 0.26208 | 8106.3ms | 1691 | 160 | 4042.85 | 1918.01 | 0.00358432 | 4.70607 | 9.15435 | 1.64814 | 0.0183952 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1436.77 | 0.344404 | 8104.27ms | 1691 | 40 | 597.738 | 1122.42 | 0.189681 | 2.90452 | 5.80662 | 1.03607 | 0.00762862 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1363.01 | 0.414772 | 8062.65ms | 1691 | 30 | 722.489 | 1183.17 | 0.286541 | 3.03 | 6.80899 | 1.19752 | 0.00650503 | 0 | 0 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1359.31 | 0.280267 | 8117.39ms | 1691 | 160 | 1768.96 | 1186.39 | 0.055873 | 3.04528 | 8.80189 | 1.58072 | 0.00644589 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) | 986.175 | 0.418431 | 8113.47ms | 1691 | 2560 | 119858 | 1635.27 | 0.0563904 | 4.025 | 7.61799 | 1.26139 | 0.0166331 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4087.41 | 0.16083 | 8015.2ms | 1996 | 320 | 179.518 | 465.706 | 0.00134203 | 1.16305 | 1.5982 | 0.267034 | 0.00450902 | 0 | 0 | 1(Win) | true |
| Glaze | 2178.45 | 1.28828 | 8055.98ms | 1996 | 80 | 10137.6 | 873.8 | 0.0228833 | 1.96378 | 3.83717 | 0.624248 | 0.00551728 | 0 | 0 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5756.13 | 0.131362 | 8038.24ms | 1996 | 320 | 60.3875 | 330.697 | 0.564722 | 0.900276 | 1.37725 | 0.21493 | 0.00250501 | 0 | 0 | 1(Win) | true |
| Glaze | 2786.32 | 0.472771 | 8042.05ms | 1996 | 1280 | 13352.7 | 683.17 | 0.782093 | 1.59671 | 3.20842 | 0.480962 | 0.00251323 | 0 | 0 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1355.23 | 0.311376 | 8137.72ms | 2158 | 2560 | 57237.9 | 1518.58 | 0.101169 | 2.96851 | 6.77387 | 1.29425 | 0.00683666 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1183.43 | 0.298245 | 8173.78ms | 2158 | 2560 | 68865.5 | 1739.03 | 0.30893 | 3.35885 | 7.2456 | 1.34245 | 0.00697858 | 0 | 0 | 2(Loss) | true |
| Glaze | 1167.68 | 0.275046 | 8086.97ms | 2158 | 40 | 940 | 1762.5 | 0.128771 | 3.41861 | 9.74745 | 1.88462 | 0.00713624 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1063.31 | 0.20699 | 8164.04ms | 2158 | 80 | 1284.03 | 1935.5 | 0.138016 | 3.71737 | 7.32437 | 1.30399 | 0.0143883 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1811.53 | 0.288115 | 8118.74ms | 2158 | 80 | 857.108 | 1136.08 | 0.45345 | 2.29161 | 5.51576 | 0.979611 | 0.00462813 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1490.81 | 0.342959 | 8165.86ms | 2158 | 640 | 14345.8 | 1380.48 | 0.777714 | 2.73184 | 5.9861 | 1.0278 | 0.0059821 | 0 | 0 | 2(Loss) | true |
| Glaze | 1445.89 | 0.125715 | 8103.64ms | 2158 | 320 | 1024.6 | 1423.37 | 0.340892 | 2.80767 | 8.60658 | 1.595 | 0.00475266 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1233.73 | 0.203899 | 8137.53ms | 2158 | 160 | 1851.02 | 1668.13 | 0.00487096 | 3.2424 | 6.18258 | 1.01344 | 0.0132414 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4599.17 | 0.338173 | 8010.02ms | 2866 | 80 | 323.119 | 594.288 | 0.044151 | 0.983439 | 1.56385 | 0.269016 | 0.0034194 | 0 | 0 | 1(Win) | true |
| Glaze | 1656.6 | 0.415646 | 8155.16ms | 2866 | 2560 | 120394 | 1649.91 | 0.377027 | 2.40749 | 4.22017 | 0.722261 | 0.00419642 | 0 | 0 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6189.8 | 0.109735 | 8023.71ms | 2866 | 640 | 150.27 | 441.57 | 0.0761358 | 0.780839 | 1.39048 | 0.229247 | 0.00175168 | 0 | 0 | 1(Win) | true |
| Glaze | 1954.45 | 0.89777 | 8088.7ms | 2866 | 640 | 100882 | 1398.47 | 0.601267 | 2.06941 | 3.52652 | 0.568737 | 0.00237701 | 0 | 0 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2591.6 | 0.304492 | 8037.21ms | 1691 | 320 | 1148.82 | 622.266 | 0.022604 | 1.73768 | 3.01242 | 0.48492 | 0.00827912 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2411.83 | 0.149821 | 8071.08ms | 1691 | 1280 | 1284.54 | 668.647 | 0.288961 | 1.83927 | 3.00062 | 0.63336 | 0.00829021 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2134.56 | 0.319947 | 8048.87ms | 1691 | 160 | 934.855 | 755.5 | 0.0876134 | 2.03711 | 3.61502 | 0.629213 | 0.0101752 | 0 | 0 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2127.44 | 0.160739 | 8036.01ms | 1691 | 160 | 237.54 | 758.031 | 0.63819 | 2.04255 | 5.03726 | 0.906564 | 0.00700399 | 0 | 0 | 3(Tie) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2946.39 | 0.142458 | 8066.54ms | 1691 | 2560 | 1556.4 | 547.335 | 0.199575 | 1.55957 | 2.84626 | 0.443527 | 0.00650895 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2740.6 | 0.380238 | 8046.74ms | 1691 | 30 | 150.185 | 588.433 | 0.164009 | 1.65555 | 2.83264 | 0.591957 | 0.00650503 | 0 | 0 | 2(Loss) | true |
| Glaze | 2553.51 | 0.11522 | 8072.59ms | 1691 | 640 | 338.884 | 631.547 | 0.113185 | 1.75247 | 4.6919 | 0.827321 | 0.00478175 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2527.82 | 0.495959 | 8049.6ms | 1691 | 640 | 6407.21 | 637.967 | 0.0149378 | 1.76988 | 3.26973 | 0.549983 | 0.00828836 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2878.19 | 0.886105 | 8086.47ms | 2158 | 160 | 6423.26 | 715.044 | 0.582888 | 1.53588 | 2.64272 | 0.406395 | 0.00651066 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2660.05 | 0.393711 | 8054.72ms | 2158 | 2560 | 23752.9 | 773.68 | 0.159598 | 1.62929 | 3.23588 | 0.638557 | 0.00602971 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 2545.63 | 0.434534 | 8062.56ms | 2158 | 2560 | 31593.6 | 808.454 | 0.536092 | 1.68822 | 2.98378 | 0.505561 | 0.00789178 | 0 | 0 | 3(Loss) | true |
| Glaze | 2438.13 | 0.261001 | 8075.32ms | 2158 | 30 | 145.61 | 844.1 | 0.0118455 | 1.75795 | 4.94115 | 0.918443 | 0.00554526 | 0 | 0 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3277.9 | 0.3945 | 8061.12ms | 2158 | 1280 | 7852.62 | 627.85 | 0.309798 | 1.37108 | 2.51251 | 0.373957 | 0.00509695 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3076.25 | 0.581705 | 8078.43ms | 2158 | 320 | 4846.37 | 669.006 | 0.209704 | 1.44315 | 2.71316 | 0.443466 | 0.00650631 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2945.53 | 0.777614 | 8067.48ms | 2158 | 2560 | 75569.1 | 698.696 | 0.125244 | 1.47908 | 3.10473 | 0.606117 | 0.00464532 | 0 | 0 | 3(Loss) | true |
| Glaze | 2833.17 | 0.0732229 | 8079.86ms | 2158 | 1280 | 362.127 | 726.404 | 0.0967813 | 1.5459 | 4.67053 | 0.856348 | 0.00370822 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1740.77 | 0.194499 | 8142.81ms | 4390 | 160 | 3501.09 | 2405.05 | 0.351662 | 2.25389 | 8.94055 | 1.67358 | 0.00365604 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1302.05 | 0.249268 | 8191.21ms | 4390 | 40 | 2569.64 | 3215.43 | 0.122436 | 2.97212 | 11.8358 | 2.28907 | 0.00507973 | 0 | 0 | 2(Loss) | true |
| Glaze | 1252 | 0.173018 | 8217.69ms | 4390 | 80 | 2677.87 | 3343.95 | 0.0328844 | 3.08834 | 13.5679 | 2.61526 | 0.00344533 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 951.557 | 0.332188 | 8250.49ms | 4390 | 30 | 6408.39 | 4399.77 | 0.256928 | 4.02914 | 15.5308 | 2.88246 | 0.00457099 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2033.25 | 0.582488 | 8157.18ms | 4390 | 1280 | 184132 | 2059.08 | 0.0367899 | 1.94264 | 8.02871 | 1.45217 | 0.0027947 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1455.54 | 0.128433 | 8151.75ms | 4390 | 640 | 8734.04 | 2876.34 | 0.27268 | 2.6766 | 10.8968 | 2.06242 | 0.00437749 | 0 | 0 | 2(Loss) | true |
| Glaze | 1422.23 | 0.173669 | 8218.48ms | 4390 | 80 | 2090.87 | 2943.71 | 0.102232 | 2.73264 | 12.31 | 2.32847 | 0.00379841 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1051.66 | 0.227281 | 8314.13ms | 4390 | 320 | 26197 | 3980.96 | 0.219236 | 3.64881 | 14.1604 | 2.57267 | 0.0055467 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5610.78 | 0.106296 | 8055.01ms | 4390 | 1280 | 805.241 | 746.176 | 0.180935 | 0.780763 | 2.36241 | 0.333485 | 0.00227862 | 0 | 0 | 1(Win) | true |
| Glaze | 2331.85 | 0.431709 | 8166.37ms | 4390 | 640 | 38449.3 | 1795.41 | 0.157879 | 1.71479 | 5.81412 | 0.874032 | 0.0031791 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7270.43 | 0.308099 | 8111.06ms | 4390 | 160 | 503.63 | 575.844 | 0.144145 | 0.629368 | 2.25057 | 0.307745 | 0.00113895 | 0 | 0 | 1(Win) | true |
| Glaze | 2792.42 | 0.505467 | 8103.28ms | 4390 | 2560 | 147026 | 1499.28 | 0.354625 | 1.43621 | 5.36219 | 0.771072 | 0.00165104 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2458.94 | 0.393551 | 8268.24ms | 9378 | 320 | 65565.5 | 3637.16 | 0.128183 | 1.561 | 6.07646 | 1.09661 | 0.0017771 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2173.3 | 0.336639 | 8263.2ms | 9378 | 2560 | 491303 | 4115.19 | 0.527413 | 1.75388 | 6.49894 | 1.20953 | 0.00322547 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1856.31 | 0.310673 | 8332.89ms | 9378 | 2560 | 573544 | 4817.93 | 0.141575 | 2.0192 | 7.67328 | 1.3794 | 0.00230639 | 0 | 0 | 3(Loss) | true |
| Glaze | 1676.46 | 0.532226 | 8342.95ms | 9378 | 640 | 515948 | 5334.79 | 0.0519855 | 2.24291 | 9.71838 | 1.91427 | 0.00382678 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2822.69 | 0.286748 | 8243.2ms | 9378 | 640 | 52829.4 | 3168.45 | 0.153575 | 1.37226 | 5.58403 | 0.9807 | 0.00143621 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2393.14 | 0.788625 | 8275.59ms | 9378 | 640 | 555911 | 3737.17 | 0.599529 | 1.58416 | 6.00778 | 1.09362 | 0.00312917 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1994.48 | 0.326826 | 8347.56ms | 9378 | 2560 | 549841 | 4484.16 | 0.115821 | 1.87873 | 7.17542 | 1.26317 | 0.00295968 | 0 | 0 | 3(Loss) | true |
| Glaze | 1866.8 | 0.254466 | 8287.52ms | 9378 | 40 | 5944.9 | 4790.85 | 0.059453 | 2.04307 | 9.01162 | 1.75752 | 0.00420132 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9768.43 | 0.342674 | 8145.96ms | 11521 | 40 | 594.23 | 1124.78 | 0.00814911 | 0.424614 | 1.60811 | 0.260568 | 0.000770332 | 0 | 0 | 1(Win) | true |
| Glaze | 3119.66 | 0.487482 | 8221.25ms | 11521 | 1280 | 377307 | 3521.95 | 0.462284 | 1.226 | 3.88517 | 0.668953 | 0.00222949 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11479.8 | 0.196396 | 8137.31ms | 11521 | 160 | 565.318 | 957.094 | 0.0254612 | 0.369914 | 1.56271 | 0.249718 | 0.000520788 | 0 | 0 | 1(Win) | true |
| Glaze | 3261.4 | 0.351677 | 8247.39ms | 11521 | 2560 | 359334 | 3368.88 | 0.215886 | 1.1726 | 3.60715 | 0.612534 | 0.00140586 | 0 | 0 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2038.38 | 0.478652 | 8145.57ms | 4390 | 1280 | 123711 | 2053.9 | 0.173332 | 1.92409 | 6.4533 | 1.1656 | 0.00291465 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1944.71 | 0.745786 | 8230.68ms | 4390 | 640 | 164978 | 2152.83 | 1.04342 | 1.99954 | 6.76378 | 1.25877 | 0.00524843 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1734.05 | 0.434025 | 8231.69ms | 4390 | 640 | 70277.3 | 2414.36 | 1.09138 | 2.24743 | 8.08656 | 1.55262 | 0.00440988 | 0 | 0 | 3(Loss) | true |
| Glaze | 1639.73 | 0.281193 | 8224.53ms | 4390 | 1280 | 65978.6 | 2553.24 | 0.330164 | 2.37064 | 9.07997 | 1.65763 | 0.00521782 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 2107.09 | 0.529511 | 8188.6ms | 4390 | 80 | 8855.29 | 1986.92 | 0.223203 | 1.85196 | 6.27426 | 1.11731 | 0.00181663 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2096 | 1.03798 | 8185.48ms | 4390 | 640 | 275109 | 1997.43 | 0.0106398 | 1.85843 | 6.58519 | 1.21048 | 0.00471277 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 1800.87 | 0.502235 | 8192.28ms | 4390 | 1280 | 174498 | 2324.78 | 0.918058 | 2.1531 | 7.80251 | 1.48314 | 0.00411126 | 0 | 0 | 3(Loss) | true |
| Glaze | 1726.27 | 0.195034 | 8201.19ms | 4390 | 160 | 3579.77 | 2425.25 | 0.0495039 | 2.26385 | 8.74214 | 1.57768 | 0.00519789 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3511.71 | 0.607463 | 8182.45ms | 9378 | 1280 | 306360 | 2546.78 | 0.89083 | 1.09737 | 3.72126 | 0.645021 | 0.00295189 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3261.81 | 0.426661 | 8227.08ms | 9378 | 2560 | 350357 | 2741.9 | 0.638485 | 1.17403 | 4.20356 | 0.759757 | 0.0021097 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3080.56 | 0.226337 | 8249.99ms | 9378 | 40 | 1727.15 | 2903.22 | 0.174501 | 1.26221 | 4.68074 | 0.799851 | 0.00175144 | 0 | 0 | 3(Loss) | true |
| Glaze | 2344.96 | 0.300184 | 8295.24ms | 9378 | 2560 | 335556 | 3813.95 | 0.549448 | 1.6096 | 6.6784 | 1.23331 | 0.0039761 | 0 | 0 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3618.61 | 0.416782 | 8229.85ms | 9378 | 2560 | 271641 | 2471.55 | 0.703704 | 1.065 | 3.63767 | 0.622415 | 0.00257822 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3362.97 | 0.890924 | 8254.9ms | 9378 | 160 | 89820.3 | 2659.42 | 1.1249 | 1.14953 | 4.07059 | 0.727234 | 0.00202868 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3154.01 | 0.349154 | 8212.46ms | 9378 | 160 | 15683.6 | 2835.61 | 0.121519 | 1.22835 | 4.59672 | 0.777245 | 0.00128026 | 0 | 0 | 3(Loss) | true |
| Glaze | 2440.17 | 0.253902 | 8292.02ms | 9378 | 2560 | 221693 | 3665.14 | 0.0792612 | 1.55535 | 6.5466 | 1.20122 | 0.00364946 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1474.39 | 0.371052 | 8256.32ms | 4669 | 1280 | 160732 | 3020.04 | 0.0880576 | 2.59418 | 7.86978 | 1.55944 | 0.00350149 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1451.32 | 0.221644 | 8186.45ms | 4669 | 320 | 14797.4 | 3068.04 | 0.0683925 | 2.66729 | 8.58428 | 1.72864 | 0.00370395 | 0 | 0 | 2(Loss) | true |
| Glaze | 1243.61 | 0.467873 | 8258.48ms | 4669 | 640 | 179605 | 3580.48 | 0.112071 | 3.07965 | 10.1924 | 1.81324 | 0.00396799 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1123.85 | 0.39819 | 8217.05ms | 4669 | 320 | 79645.2 | 3962 | 0.333564 | 3.40677 | 12.0859 | 1.86293 | 0.00537187 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1613.55 | 0.283641 | 8178.63ms | 4669 | 2560 | 156841 | 2759.56 | 0.441935 | 2.39474 | 7.5331 | 1.47184 | 0.00291216 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1553.47 | 0.423587 | 8157.34ms | 4669 | 1280 | 188685 | 2866.3 | 0.0184764 | 2.48505 | 8.29258 | 1.65325 | 0.00265498 | 0 | 0 | 2(Loss) | true |
| Glaze | 1405.89 | 0.229615 | 8215.49ms | 4669 | 2560 | 135390 | 3167.18 | 0.61319 | 2.73591 | 9.38317 | 1.62583 | 0.00339431 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1222.96 | 0.448633 | 8236.25ms | 4669 | 1280 | 341520 | 3640.93 | 0.212769 | 3.11358 | 11.2692 | 1.67124 | 0.00509963 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6570.68 | 0.165944 | 8057.8ms | 4669 | 320 | 404.669 | 677.663 | 0.351077 | 0.675926 | 1.52302 | 0.2281 | 0.00214179 | 0 | 0 | 1(Win) | true |
| Glaze | 1445.11 | 0.558084 | 8172.44ms | 4669 | 320 | 94623.3 | 3081.23 | 0.207077 | 2.68275 | 3.78903 | 0.527094 | 0.00234793 | 0 | 0 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8112.98 | 0.217054 | 8093.81ms | 4669 | 80 | 113.53 | 548.837 | 0.0159453 | 0.565416 | 1.45277 | 0.211394 | 0.00107089 | 0 | 0 | 1(Win) | true |
| Glaze | 1542.83 | 0.429858 | 8162.59ms | 4669 | 1280 | 197002 | 2886.06 | 0.0307418 | 2.50209 | 3.19427 | 0.397517 | 0.00108227 | 0 | 0 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2291.34 | 0.239819 | 8198.68ms | 7932 | 2560 | 160471 | 3301.37 | 0.429186 | 1.67524 | 5.7853 | 1.11914 | 0.00203655 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2239.45 | 0.298193 | 8219.66ms | 7932 | 1280 | 129864 | 3377.86 | 0.148358 | 1.71964 | 5.56884 | 1.07564 | 0.00205211 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1826.14 | 0.307741 | 8244.01ms | 7932 | 80 | 13000.5 | 4142.38 | 0.235321 | 2.10061 | 7.4357 | 1.12267 | 0.00316755 | 0 | 0 | 3(Loss) | true |
| Glaze | 1546.86 | 0.197545 | 8321.37ms | 7932 | 2560 | 238910 | 4890.25 | 0.395719 | 2.44528 | 8.95966 | 1.67688 | 0.00331834 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2493.56 | 0.121433 | 8216.89ms | 7932 | 160 | 2171.3 | 3033.63 | 0.155306 | 1.55616 | 5.59203 | 1.0706 | 0.00164839 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2376.9 | 0.319782 | 8172.37ms | 7932 | 2560 | 265151 | 3182.53 | 0.346214 | 1.61372 | 5.37733 | 1.02711 | 0.0016866 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1919.64 | 0.819391 | 8253.93ms | 7932 | 320 | 333624 | 3940.6 | 0.334801 | 1.97347 | 6.9531 | 1.00908 | 0.0030269 | 0 | 0 | 3(Loss) | true |
| Glaze | 1673.48 | 0.230894 | 8285.79ms | 7932 | 2560 | 278860 | 4520.24 | 0.423562 | 2.26433 | 8.47718 | 1.56455 | 0.00308496 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7998.26 | 0.286388 | 8107.99ms | 9249 | 640 | 6383.95 | 1102.81 | 0.285313 | 0.520469 | 1.37734 | 0.241107 | 0.00106616 | 0 | 0 | 1(Win) | true |
| Glaze | 1853.29 | 0.314334 | 8307.26ms | 9249 | 2560 | 572961 | 4759.38 | 0.965536 | 2.03914 | 3.90129 | 0.626339 | 0.00164118 | 0 | 0 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9742.01 | 0.284861 | 8073.3ms | 9249 | 80 | 532.169 | 905.413 | 0.16402 | 0.438204 | 1.31366 | 0.225646 | 0.00054195 | 0 | 0 | 1(Win) | true |
| Glaze | 1958.32 | 0.455237 | 8276.66ms | 9249 | 1280 | 538155 | 4504.14 | 0.247819 | 1.9362 | 3.5979 | 0.560818 | 0.000962435 | 0 | 0 | 2(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3686.54 | 0.223725 | 8106.61ms | 4669 | 1280 | 9346.46 | 1207.83 | 0.517995 | 1.11646 | 3.08568 | 0.428145 | 0.00321803 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3445.77 | 0.369138 | 8091.58ms | 4669 | 320 | 7281.2 | 1292.22 | 0.0186245 | 1.19025 | 3.52195 | 0.612337 | 0.00364171 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3131.44 | 0.399242 | 8097.61ms | 4669 | 2560 | 82503.7 | 1421.94 | 0.0970129 | 1.28755 | 3.52988 | 0.862284 | 0.00240374 | 0 | 0 | 3(Loss) | true |
| Glaze | 2629.25 | 0.222754 | 8133.44ms | 4669 | 80 | 1138.48 | 1693.53 | 0.0531718 | 1.52525 | 5.47698 | 1.05976 | 0.00379096 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4041.24 | 0.374178 | 8101.29ms | 4669 | 320 | 5439.07 | 1101.82 | 0.174733 | 1.03033 | 2.9955 | 0.407154 | 0.00255676 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3983.81 | 0.260516 | 8073.1ms | 4669 | 30 | 254.355 | 1117.7 | 0.47195 | 1.04453 | 3.24973 | 0.549368 | 0.0029985 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3351.05 | 0.336727 | 8117ms | 4669 | 2560 | 51248.6 | 1328.75 | 0.582662 | 1.21235 | 3.44099 | 0.841294 | 0.0017484 | 0 | 0 | 3(Loss) | true |
| Glaze | 2998.1 | 0.296331 | 8125.11ms | 4669 | 40 | 774.763 | 1485.17 | 0.00729485 | 1.35074 | 5.20604 | 0.998072 | 0.00274684 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5214.86 | 0.203247 | 8111.19ms | 7932 | 40 | 347.687 | 1450.58 | 0.00287251 | 0.777137 | 2.12973 | 0.266768 | 0.00222201 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5076.67 | 0.282929 | 8083.92ms | 7932 | 2560 | 45499.2 | 1490.06 | 0.271169 | 0.797041 | 2.39284 | 0.38578 | 0.00227771 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4592.58 | 0.387661 | 8106.79ms | 7932 | 2560 | 104375 | 1647.12 | 0.234789 | 0.866105 | 2.75441 | 0.625946 | 0.00139117 | 0 | 0 | 3(Loss) | true |
| Glaze | 3491.09 | 0.142462 | 8142.08ms | 7932 | 80 | 762.306 | 2166.81 | 0.0939438 | 1.13017 | 4.5112 | 0.896265 | 0.0021054 | 0 | 0 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 5713.83 | 0.175502 | 8103.02ms | 7932 | 30 | 161.955 | 1323.9 | 0.0680272 | 0.713965 | 2.07665 | 0.254413 | 0.0015801 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 5657 | 1.03254 | 8064.25ms | 7932 | 160 | 30502.1 | 1337.2 | 0.0748391 | 0.720684 | 2.2326 | 0.348714 | 0.00189107 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 4850.44 | 0.361577 | 8097.66ms | 7932 | 2560 | 81403.7 | 1559.56 | 0.168458 | 0.826153 | 2.69957 | 0.613591 | 0.00102778 | 0 | 0 | 3(Loss) | true |
| Glaze | 3815.5 | 0.0805978 | 8143.63ms | 7932 | 160 | 408.534 | 1982.58 | 0.168309 | 1.03879 | 4.35086 | 0.859934 | 0.00160505 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 641.82 | 0.293391 | 8376.29ms | 4604 | 1280 | 515641 | 6841.04 | 0.101742 | 5.852 | 22.2036 | 4.86034 | 0.00866773 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 604.865 | 0.156795 | 8430.01ms | 4604 | 30 | 3886.34 | 7259 | 0.0752521 | 6.27086 | 24.7424 | 5.42116 | 0.00752244 | 0 | 0 | 2(Loss) | true |
| Glaze | 448.205 | 0.262381 | 8528.27ms | 4604 | 160 | 105707 | 9796.23 | 0.0483839 | 8.40875 | 33.3635 | 6.87 | 0.0111085 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 414.13 | 0.150409 | 8591.69ms | 4604 | 2560 | 651009 | 10602.3 | 0.0744093 | 9.03289 | 34.263 | 6.58667 | 0.0149103 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 800.448 | 0.114292 | 8400.04ms | 4604 | 80 | 3144.3 | 5485.32 | 0.134269 | 4.76036 | 18.5355 | 4.00736 | 0.00743647 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 718.273 | 0.228008 | 8408.73ms | 4604 | 2560 | 497316 | 6112.88 | 0.153754 | 5.25292 | 21.1062 | 4.57439 | 0.00598885 | 0 | 0 | 2(Loss) | true |
| Glaze | 526.233 | 0.175977 | 8524.89ms | 4604 | 30 | 6467.68 | 8343.67 | 0.0842245 | 7.1912 | 29.1263 | 5.88416 | 0.00921662 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 463.678 | 0.304052 | 8588.3ms | 4604 | 40 | 33158.3 | 9469.33 | 0.00484042 | 8.13551 | 31.2234 | 5.88756 | 0.0167789 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1746.85 | 0.296892 | 8123.78ms | 4918 | 30 | 1906.27 | 2684.93 | 0.0111747 | 2.23392 | 5.00203 | 0.720618 | 0.00269757 | 0 | 0 | 1(Win) | true |
| Glaze | 564.089 | 0.257986 | 8393.07ms | 4604 | 1280 | 516152 | 7783.72 | 0.00279036 | 6.6711 | 13.0204 | 1.11468 | 0.00374301 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1829.81 | 0.315613 | 8153.88ms | 4918 | 30 | 1963.34 | 2563.2 | 0.0637631 | 2.14263 | 4.93432 | 0.704555 | 0.00162668 | 0 | 0 | 1(Win) | true |
| Glaze | 596.766 | 0.413176 | 8370.77ms | 4604 | 640 | 591442 | 7357.52 | 0.0475902 | 6.30082 | 12.3762 | 0.970897 | 0.00175052 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2198.21 | 0.0818948 | 8455.05ms | 18245 | 160 | 6723.3 | 7915.44 | 0.0259844 | 1.72301 | 6.7781 | 1.40197 | 0.00181283 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1775.1 | 0.175589 | 8546.96ms | 18245 | 30 | 8887.02 | 9802.13 | 0.0129207 | 2.12635 | 8.3809 | 1.89488 | 0.00361926 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1531.14 | 0.222781 | 8626.14ms | 18245 | 1280 | 820402 | 11364 | 0.0079054 | 2.43853 | 9.18235 | 1.69616 | 0.00381149 | 0 | 0 | 3(Loss) | true |
| Glaze | 1252.65 | 0.191932 | 8734.03ms | 18245 | 1280 | 909779 | 13890.4 | 0.303329 | 2.97884 | 11.8033 | 2.40033 | 0.00454114 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2585.53 | 0.144576 | 8467.55ms | 18245 | 40 | 3786.53 | 6729.68 | 0.0642263 | 1.46936 | 5.84656 | 1.18578 | 0.00167991 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1984.52 | 0.033802 | 8552.14ms | 18245 | 1280 | 11242.7 | 8767.75 | 0.517783 | 1.9052 | 7.5034 | 1.68986 | 0.00304882 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1662.25 | 0.188574 | 8618.25ms | 18245 | 2560 | 997472 | 10467.6 | 0.106288 | 2.2513 | 8.51561 | 1.54156 | 0.0044561 | 0 | 0 | 3(Loss) | true |
| Glaze | 1392.67 | 0.224896 | 8754.29ms | 18245 | 2560 | 2.02112e+06 | 12493.8 | 0.147995 | 2.67872 | 10.7383 | 2.15243 | 0.00440532 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5694.96 | 0.180965 | 8234.85ms | 24893 | 160 | 9105.04 | 4168.56 | 0.166401 | 0.675647 | 1.89222 | 0.333789 | 0.00048357 | 0 | 0 | 1(Win) | true |
| Glaze | 2290.94 | 0.365502 | 8575.33ms | 24579 | 640 | 895083 | 10231.8 | 0.376315 | 1.63304 | 3.77985 | 0.482689 | 0.00097282 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5893.77 | 0.328311 | 8252.2ms | 24893 | 640 | 111923 | 4027.95 | 0.166265 | 0.651567 | 1.87 | 0.328486 | 0.000286602 | 0 | 0 | 1(Win) | true |
| Glaze | 2454.72 | 0.277106 | 8537.39ms | 24579 | 640 | 448124 | 9549.11 | 0.194424 | 1.53327 | 3.59441 | 0.443835 | 0.000609514 | 0 | 0 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5384.33 | 0.191378 | 8021.66ms | 4604 | 160 | 389.684 | 815.462 | 0.101067 | 0.802218 | 1.69526 | 0.317116 | 0.00224805 | 0 | 0 | 1(Win) | true |
| Glaze | 4575.6 | 0.192062 | 8072.09ms | 4604 | 160 | 543.475 | 959.594 | 0.238297 | 0.923804 | 2.69374 | 0.446568 | 0.00239058 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 3510.98 | 0.0692584 | 8085.99ms | 4604 | 640 | 480.108 | 1250.57 | 0.156807 | 1.17014 | 3.41942 | 0.358818 | 0.00288743 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 3268.6 | 0.337485 | 8049.73ms | 4604 | 30 | 616.562 | 1343.3 | 0.27962 | 1.24781 | 4.48262 | 0.855126 | 0.00380828 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6115.04 | 0.181238 | 8054.87ms | 4604 | 160 | 270.949 | 718.019 | 0.0182761 | 0.718601 | 1.60969 | 0.297133 | 0.00158422 | 0 | 0 | 1(Win) | true |
| Glaze | 4919.86 | 0.707306 | 8067.21ms | 4604 | 2560 | 102005 | 892.448 | 0.0461111 | 0.858863 | 2.60795 | 0.427456 | 0.00174916 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 3819.43 | 0.124622 | 8060.39ms | 4604 | 640 | 1313.54 | 1149.58 | 0.0290953 | 1.08457 | 3.33341 | 0.338836 | 0.0019555 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 3450.3 | 0.124615 | 8046.06ms | 4604 | 320 | 804.724 | 1272.56 | 0.2958 | 1.18749 | 4.39639 | 0.835578 | 0.00310939 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12247.6 | 0.323435 | 8064.79ms | 18245 | 30 | 633.402 | 1420.67 | 0.457773 | 0.332434 | 0.921458 | 0.132036 | 0.000650407 | 0 | 0 | 1(Win) | true |
| Glaze | 9187.93 | 0.0467405 | 8074.03ms | 18245 | 640 | 501.441 | 1893.77 | 0.20421 | 0.432755 | 1.4963 | 0.190628 | 0.000648294 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 9129.91 | 0.101943 | 8104.84ms | 18245 | 40 | 150.985 | 1905.8 | 0.104833 | 0.435888 | 1.34914 | 0.11362 | 0.000679638 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 8217.27 | 0.08413 | 8115.44ms | 18245 | 320 | 1015.51 | 2117.47 | 0.161342 | 0.480397 | 1.7373 | 0.265004 | 0.000986743 | 0 | 0 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13086.4 | 0.202838 | 8067.29ms | 18245 | 80 | 581.886 | 1329.61 | 0.0573804 | 0.312725 | 0.899096 | 0.126994 | 0.000438476 | 0 | 0 | 1(Win) | true |
| Glaze STATISTICAL TIE | 9648.86 | 0.13404 | 8113.18ms | 18245 | 40 | 233.703 | 1803.3 | 0.177138 | 0.413219 | 1.47454 | 0.185804 | 0.000493286 | 0 | 0 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9644.35 | 0.0444513 | 8083.83ms | 18245 | 160 | 102.904 | 1804.14 | 0.0162846 | 0.414363 | 1.32743 | 0.108578 | 0.000493971 | 0 | 0 | 2(Tie) | true |
| simdjson (ondemand) | 8561.68 | 0.152496 | 8147.95ms | 18245 | 80 | 768.385 | 2032.29 | 0.0129148 | 0.462923 | 1.71554 | 0.260071 | 0.000822143 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 669.127 | 0.113004 | 8114.54ms | 1219 | 320 | 1233.47 | 1737.38 | 0.280525 | 5.99211 | 20.6907 | 4.10009 | 0.0141945 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 647.256 | 0.180669 | 8133.26ms | 1219 | 80 | 842.385 | 1796.09 | 0.11609 | 6.17174 | 21.3431 | 4.55281 | 0.0132896 | 0 | 0 | 2(Loss) | true |
| Glaze | 532.245 | 0.382147 | 8150.39ms | 1219 | 30 | 2090.1 | 2184.2 | 0.0381382 | 7.43317 | 26.3667 | 5.28712 | 0.0145201 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 492.268 | 0.388952 | 8140.46ms | 1219 | 2560 | 215991 | 2361.58 | 0.0277798 | 7.91649 | 27.7555 | 5.05907 | 0.0154955 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 801.004 | 1.07529 | 8101.79ms | 1219 | 640 | 155872 | 1451.34 | 0.0388801 | 5.00028 | 17.9967 | 3.45201 | 0.00892381 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 779.735 | 0.0928702 | 8084.66ms | 1219 | 320 | 613.503 | 1490.93 | 0.0215842 | 5.19151 | 18.6399 | 3.90484 | 0.00903661 | 0 | 0 | 2(Loss) | true |
| Glaze | 708.559 | 0.132115 | 8128.53ms | 1219 | 160 | 751.761 | 1640.69 | 0.0415048 | 5.67652 | 20.3503 | 3.90976 | 0.0129871 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 667.845 | 0.236567 | 8094.04ms | 1219 | 320 | 5426.41 | 1740.72 | 0.0425653 | 5.99853 | 21.2551 | 3.55537 | 0.0118745 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1172.49 | 0.0696285 | 8052.95ms | 1251 | 640 | 321.257 | 1017.53 | 0.237656 | 3.58717 | 10.5484 | 1.13989 | 0.0079986 | 0 | 0 | 1(Win) | true |
| Glaze | 531.792 | 0.0817358 | 8090.08ms | 1181 | 320 | 958.939 | 2117.91 | 0.0536797 | 7.43315 | 12.6113 | 1.01185 | 0.00998095 | 0 | 0 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1355.69 | 0.113097 | 8045.36ms | 1251 | 160 | 158.496 | 880.031 | 0.0134957 | 3.15737 | 10.2862 | 1.07754 | 0.0039968 | 0 | 0 | 1(Win) | true |
| Glaze | 574.65 | 0.0590817 | 8083.07ms | 1181 | 160 | 214.545 | 1959.96 | 0.0328343 | 6.91853 | 11.9915 | 0.860288 | 0.00459886 | 0 | 0 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1118.02 | 0.383922 | 8088.21ms | 2157 | 30 | 1496.96 | 1839.93 | 0.097734 | 3.57747 | 12.4443 | 2.59836 | 0.00896307 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1023.42 | 0.328948 | 8086.59ms | 2157 | 2560 | 111915 | 2010 | 0.0928085 | 3.85261 | 14.2411 | 2.76774 | 0.00753252 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 857.933 | 0.432983 | 8206.85ms | 2157 | 1280 | 137958 | 2397.71 | 0.0207512 | 4.54692 | 16.0107 | 2.88456 | 0.00790088 | 0 | 0 | 3(Loss) | true |
| Glaze | 800.668 | 0.268151 | 8135.54ms | 2157 | 30 | 1423.89 | 2569.2 | 0.230172 | 4.89108 | 18.4001 | 3.80436 | 0.00897852 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1369.82 | 0.0916879 | 8116.43ms | 2157 | 320 | 606.663 | 1501.71 | 0.142965 | 2.95688 | 10.9152 | 2.2318 | 0.00472444 | 0 | 0 | 1(Win) | true |
| Jsonifier | 1233.61 | 0.105539 | 8084.43ms | 2157 | 320 | 991.103 | 1667.53 | 0.216356 | 3.25918 | 12.7497 | 2.40983 | 0.00561689 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1156.7 | 0.175611 | 8108.5ms | 2157 | 40 | 390.144 | 1778.4 | 0.129163 | 3.45708 | 12.388 | 2.04497 | 0.00631664 | 0 | 0 | 3(Loss) | true |
| Glaze | 996.754 | 0.250103 | 8099.87ms | 2157 | 40 | 1065.67 | 2063.78 | 0.152803 | 3.97529 | 14.9907 | 3.02596 | 0.00724386 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2053.75 | 0.0772112 | 8072.11ms | 2566 | 320 | 270.851 | 1191.54 | 0.179068 | 2.01356 | 6.02338 | 0.735386 | 0.00428683 | 0 | 0 | 1(Win) | true |
| Glaze | 974.241 | 0.191169 | 8145.31ms | 2507 | 80 | 1760.75 | 2454.07 | 0.0529451 | 4.02719 | 8.06781 | 0.915836 | 0.00547467 | 0 | 0 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2413.25 | 0.132475 | 8041.92ms | 2566 | 80 | 144.366 | 1014.04 | 0.159271 | 1.74066 | 5.83788 | 0.691738 | 0.00248928 | 0 | 0 | 1(Win) | true |
| Glaze | 1073.51 | 0.215529 | 8114.31ms | 2507 | 2560 | 58985.4 | 2227.13 | 0.848588 | 3.66051 | 7.26407 | 0.734346 | 0.00310054 | 0 | 0 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1767.33 | 0.178139 | 8052.91ms | 1219 | 160 | 219.69 | 657.788 | 0.214275 | 2.52942 | 6.0484 | 1.06891 | 0.00901354 | 0 | 0 | 1(Win) | true |
| Glaze | 1645.22 | 0.16183 | 8030.38ms | 1219 | 320 | 418.433 | 706.609 | 0.0181357 | 2.67788 | 6.74651 | 1.27153 | 0.00986464 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) | 1622.95 | 0.195457 | 8079.6ms | 1219 | 320 | 627.26 | 716.306 | 0.18532 | 2.71409 | 6.65299 | 1.16571 | 0.00985952 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1406.59 | 0.166945 | 8054.95ms | 1219 | 80 | 152.304 | 826.487 | 0.21581 | 3.07358 | 8.36095 | 1.43642 | 0.010767 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2256.13 | 0.185764 | 8020.36ms | 1219 | 320 | 293.191 | 515.275 | 0.115097 | 2.07665 | 5.59311 | 1.00246 | 0.00629614 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2183.36 | 0.28363 | 8038.74ms | 1219 | 80 | 182.453 | 532.45 | 0 | 2.12574 | 5.86382 | 1.02297 | 0.00491181 | 0 | 0 | 2(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1936.77 | 0.0940821 | 8049.18ms | 1219 | 2560 | 816.408 | 600.243 | 0.190769 | 2.34916 | 6.46598 | 1.11977 | 0.00594013 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1932.81 | 0.0985852 | 8043.97ms | 1219 | 320 | 112.513 | 601.472 | 0.03999 | 2.35005 | 7.19211 | 1.14687 | 0.00647047 | 0 | 0 | 3(Tie) | true |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2696.82 | 0.0891356 | 8010.61ms | 2157 | 1280 | 591.711 | 762.779 | 0.0993525 | 1.61732 | 4.03848 | 0.657395 | 0.00602834 | 0 | 0 | 1(Win) | true |
| Jsonifier | 2536.08 | 0.116702 | 8037.94ms | 2157 | 160 | 143.368 | 811.125 | 0.385204 | 1.70612 | 4.22299 | 0.743625 | 0.00556328 | 0 | 0 | 2(Loss) | true |
| Glaze | 2401.93 | 0.125178 | 8039.39ms | 2157 | 80 | 91.9437 | 856.425 | 0.250415 | 1.78467 | 5.02874 | 0.961984 | 0.0057777 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2300.1 | 0.104122 | 8032.35ms | 2157 | 320 | 277.485 | 894.341 | 0.140618 | 1.85607 | 5.05007 | 0.837275 | 0.00627753 | 0 | 0 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 3172.05 | 0.230834 | 8059.01ms | 2157 | 160 | 358.541 | 648.5 | 0.246116 | 1.4112 | 3.93278 | 0.631433 | 0.00338433 | 0 | 0 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 3169.85 | 0.359271 | 8036.76ms | 2157 | 40 | 217.433 | 648.95 | 0.44629 | 1.40727 | 4.37923 | 0.809921 | 0.00384794 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 3056.92 | 0.236946 | 8025.2ms | 2157 | 80 | 203.387 | 672.925 | 0.0408497 | 1.46054 | 4.38943 | 0.673621 | 0.00373783 | 0 | 0 | 3(Loss) | true |
| Jsonifier | 2992.65 | 0.135502 | 8010.08ms | 2157 | 80 | 69.4019 | 687.375 | 0.0109099 | 1.48173 | 4.11683 | 0.717663 | 0.00324525 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1704.7 | 0.0506496 | 8130.39ms | 3450 | 1280 | 1223.22 | 1930.06 | 0.209036 | 2.33134 | 6.13507 | 1.17246 | 0.00358899 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1588.94 | 0.217439 | 8162.04ms | 3450 | 80 | 1621.77 | 2070.68 | 0.729687 | 2.49724 | 7.03159 | 1.28899 | 0.00350362 | 0 | 0 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1286.45 | 0.0800782 | 8136.73ms | 3450 | 320 | 1342.24 | 2557.56 | 0.0150312 | 3.04284 | 11.0012 | 2.06551 | 0.00493478 | 0 | 0 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1281.67 | 0.224269 | 8181.99ms | 3450 | 80 | 2651.64 | 2567.1 | 0.145866 | 3.05176 | 8.4913 | 1.54203 | 0.00814493 | 0 | 0 | 3(Tie) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1998.88 | 0.208044 | 8117.14ms | 3450 | 80 | 938.139 | 1646.01 | 0.183354 | 2.01185 | 5.36464 | 0.963478 | 0.0036413 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1823.52 | 0.323477 | 8138.17ms | 3450 | 30 | 1021.94 | 1804.3 | 0.611435 | 2.19194 | 6.26087 | 1.08 | 0.0037971 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1568.45 | 0.485093 | 8161.92ms | 3450 | 320 | 33135.9 | 2097.73 | 0.0672893 | 2.51337 | 7.16406 | 1.20319 | 0.00807699 | 0 | 0 | 3(Loss) | true |
| Glaze | 1523.42 | 0.535335 | 8144.59ms | 3450 | 40 | 5346.97 | 2159.72 | 0.0490272 | 2.5988 | 9.58058 | 1.7029 | 0.00494203 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6601.83 | 0.114407 | 8022.13ms | 3450 | 640 | 208.062 | 498.373 | 0.251124 | 0.71158 | 1.32551 | 0.217101 | 0.002899 | 0 | 0 | 1(Win) | true |
| Glaze | 2771.77 | 0.525689 | 8069.81ms | 3450 | 2560 | 99683 | 1187.03 | 1.04443 | 1.48036 | 3.50551 | 0.557972 | 0.00347736 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8989.6 | 0.0353451 | 7994.72ms | 3450 | 2560 | 42.8406 | 365.998 | 0.0662346 | 0.564836 | 1.22899 | 0.194203 | 0.00144928 | 0 | 0 | 1(Win) | true |
| Glaze | 3607.75 | 0.600201 | 8019.51ms | 3450 | 640 | 19175.2 | 911.975 | 0.206365 | 1.18237 | 2.91594 | 0.428116 | 0.00180389 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1917.92 | 0.338809 | 8109.97ms | 4321 | 80 | 4239.41 | 2148.59 | 0.383694 | 2.06382 | 5.91275 | 1.09859 | 0.00323421 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1838.58 | 0.193165 | 8172.11ms | 4321 | 2560 | 47984.4 | 2241.31 | 0.306123 | 2.13691 | 6.15275 | 1.10623 | 0.00300549 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1566.73 | 0.0868993 | 8167.99ms | 4321 | 640 | 3343.43 | 2630.21 | 0.0552171 | 2.49339 | 6.94631 | 1.24439 | 0.00654507 | 0 | 0 | 3(Loss) | true |
| Glaze | 1401.01 | 0.237846 | 8134.98ms | 4321 | 40 | 1957.66 | 2941.32 | 0.0223872 | 2.77579 | 10.3946 | 1.97107 | 0.0045302 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2236.3 | 0.236256 | 8121.49ms | 4321 | 40 | 758.113 | 1842.7 | 0.0959658 | 1.78554 | 5.29738 | 0.931729 | 0.00300278 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2113.97 | 0.315878 | 8125.72ms | 4321 | 2560 | 97061.7 | 1949.33 | 0.577472 | 1.86874 | 5.53738 | 0.939367 | 0.00286311 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1898.02 | 0.340496 | 8139.96ms | 4321 | 2560 | 139904 | 2171.12 | 0.502994 | 2.06393 | 5.8866 | 0.973849 | 0.00639853 | 0 | 0 | 3(Loss) | true |
| Glaze | 1607.63 | 0.121139 | 8111.29ms | 4321 | 160 | 1542.71 | 2563.3 | 0.0717364 | 2.43415 | 9.36519 | 1.70678 | 0.00434506 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7157.12 | 0.180966 | 8040.33ms | 4654 | 80 | 100.753 | 620.138 | 0.0423472 | 0.628118 | 1.41298 | 0.234852 | 0.00214869 | 0 | 0 | 1(Win) | true |
| Glaze | 2345.28 | 0.378138 | 8113.46ms | 4654 | 2560 | 131101 | 1892.49 | 0.21922 | 1.68965 | 3.64676 | 0.588527 | 0.00253738 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9446.92 | 0.101073 | 8042.48ms | 4654 | 40 | 9.01987 | 469.825 | 0.00886776 | 0.50361 | 1.30748 | 0.210357 | 0.00107434 | 0 | 0 | 1(Win) | true |
| Glaze | 2749.39 | 0.418433 | 8069.02ms | 4654 | 2560 | 116807 | 1614.32 | 0.346154 | 1.45571 | 3.22067 | 0.493554 | 0.0013039 | 0 | 0 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3910.78 | 0.505767 | 8100.9ms | 3450 | 1280 | 23175.2 | 841.31 | 0.792918 | 1.10042 | 2.57536 | 0.417101 | 0.00347871 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3695.43 | 0.642504 | 8089.26ms | 3450 | 320 | 10471.6 | 890.337 | 0.342331 | 1.15092 | 2.81919 | 0.455375 | 0.00406431 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2854.94 | 0.185973 | 8091.4ms | 3450 | 40 | 183.741 | 1152.45 | 0.0303609 | 1.45041 | 3.07884 | 0.621449 | 0.00347826 | 0 | 0 | 3(Loss) | true |
| Glaze | 2287.7 | 0.334576 | 8068.15ms | 3450 | 40 | 926.164 | 1438.2 | 0.0231825 | 1.77693 | 5.8942 | 1.0113 | 0.00397826 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 4367.79 | 0.919231 | 8105.07ms | 3450 | 1280 | 61372.4 | 753.281 | 0.714044 | 0.993118 | 2.43913 | 0.38087 | 0.00261481 | 0 | 0 | 1(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 4367.68 | 0.232167 | 8044.71ms | 3450 | 160 | 489.394 | 753.3 | 0.0265569 | 1.00317 | 2.55913 | 0.397391 | 0.00319746 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 3028.43 | 0.0863435 | 8075.6ms | 3450 | 320 | 281.588 | 1086.43 | 0.247983 | 1.37623 | 2.94348 | 0.585217 | 0.00261051 | 0 | 0 | 3(Loss) | true |
| Glaze | 2380.51 | 0.103902 | 8105.55ms | 3450 | 320 | 659.93 | 1382.13 | 0.29734 | 1.71069 | 5.67391 | 0.962029 | 0.00316304 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4502.79 | 0.436642 | 8120.94ms | 4321 | 640 | 10219.7 | 915.172 | 0.173423 | 0.940843 | 2.296 | 0.344134 | 0.00277822 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4346.99 | 0.440973 | 8064.37ms | 4321 | 640 | 11184 | 947.973 | 0.00708799 | 0.973393 | 2.4175 | 0.376765 | 0.00325518 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2915.27 | 0.348258 | 8083.3ms | 4321 | 2560 | 62037.2 | 1413.53 | 0.187216 | 1.38512 | 3.12081 | 0.609813 | 0.00303686 | 0 | 0 | 3(Loss) | true |
| Glaze | 2604.46 | 0.102842 | 8120.92ms | 4321 | 320 | 847.283 | 1582.22 | 0.0740103 | 1.54645 | 5.76765 | 1.03263 | 0.00311921 | 0 | 0 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) STATISTICAL TIE | 4950.61 | 0.341461 | 8083.32ms | 4321 | 2560 | 20681.1 | 832.388 | 0.676694 | 0.866141 | 2.20991 | 0.330479 | 0.00260953 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 4920.09 | 0.547444 | 8057.06ms | 4321 | 1280 | 26909.9 | 837.551 | 0.263931 | 0.871194 | 2.18724 | 0.315207 | 0.00208828 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 3108.06 | 0.254863 | 8107.76ms | 4321 | 2560 | 29230.9 | 1325.85 | 0.538337 | 1.30966 | 3.01042 | 0.580886 | 0.0023423 | 0 | 0 | 3(Loss) | true |
| Glaze | 2719.61 | 0.16088 | 8105.38ms | 4321 | 160 | 950.779 | 1515.22 | 0.167748 | 1.48529 | 5.59107 | 0.993289 | 0.0025081 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1253.05 | 0.191815 | 8134.14ms | 2889 | 2560 | 45537 | 2198.76 | 0.923887 | 3.13308 | 8.61683 | 1.49291 | 0.00486409 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1249.48 | 0.368241 | 8145.71ms | 2889 | 320 | 21098.5 | 2205.05 | 0.1823 | 3.1429 | 6.28314 | 1.1433 | 0.00450091 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 1200.32 | 0.464301 | 8150.46ms | 2889 | 1280 | 145382 | 2295.36 | 0.00898471 | 3.24914 | 5.5116 | 1.02562 | 0.00520671 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1084.88 | 0.340364 | 8181.53ms | 2889 | 1280 | 95638 | 2539.61 | 0.0527242 | 3.5887 | 7.46487 | 1.24126 | 0.0155823 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze STATISTICAL TIE | 1391.14 | 0.58248 | 8168.8ms | 2889 | 640 | 85171.4 | 1980.5 | 0.24052 | 2.83649 | 8.04811 | 1.34683 | 0.00382648 | 0 | 0 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1381.73 | 0.464614 | 8125.44ms | 2889 | 1280 | 109861 | 1993.99 | 0.0646498 | 2.84125 | 5.73486 | 1.00104 | 0.00347601 | 0 | 0 | 1(Tie) | true |
| Jsonifier | 1346.15 | 0.427182 | 8161.4ms | 2889 | 2560 | 195692 | 2046.7 | 0.0702048 | 2.90887 | 4.96608 | 0.883352 | 0.00452633 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1164.69 | 0.31614 | 8138.94ms | 2889 | 640 | 35794.4 | 2365.58 | 0.0881009 | 3.36571 | 7.03842 | 1.13153 | 0.0155828 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4498.15 | 0.524436 | 8050.42ms | 2963 | 30 | 325.614 | 628.2 | 0.211797 | 0.994308 | 1.48599 | 0.231522 | 0.00337496 | 0 | 0 | 1(Win) | true |
| Glaze | 2544.92 | 0.231409 | 8077.93ms | 2963 | 2560 | 16901.1 | 1110.34 | 0.948394 | 1.63037 | 3.16032 | 0.487346 | 0.00372102 | 0 | 0 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5914.06 | 0.292631 | 8016.15ms | 2963 | 30 | 58.6483 | 477.8 | 0.596394 | 0.79955 | 1.31826 | 0.193048 | 0.00168748 | 0 | 0 | 1(Win) | true |
| Glaze | 2801.06 | 0.784389 | 8027.18ms | 2963 | 2560 | 160295 | 1008.81 | 1.05783 | 1.47782 | 2.6976 | 0.379346 | 0.00170343 | 0 | 0 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1601.33 | 0.288213 | 8149.05ms | 3808 | 320 | 13671.3 | 2267.86 | 0.0544587 | 2.45551 | 4.85294 | 0.889181 | 0.00394318 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1540.16 | 0.432069 | 8130.28ms | 3808 | 320 | 33214 | 2357.94 | 0.348136 | 2.55097 | 5.18067 | 0.91229 | 0.00391199 | 0 | 0 | 2(Loss) | true |
| Glaze | 1450.84 | 0.242709 | 8179.02ms | 3808 | 160 | 5905.36 | 2503.09 | 0.116241 | 2.69823 | 8.21192 | 1.48346 | 0.00370765 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1368.94 | 0.878715 | 8169ms | 3808 | 640 | 347778 | 2652.85 | 0.301527 | 2.81129 | 5.86371 | 0.958247 | 0.0117089 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1761.67 | 0.532961 | 8183.94ms | 3808 | 1280 | 154507 | 2061.45 | 0.0651512 | 2.22649 | 4.43909 | 0.781253 | 0.00317465 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1719.3 | 0.302828 | 8120ms | 3808 | 2560 | 104743 | 2112.26 | 0.237071 | 2.28765 | 4.76471 | 0.804361 | 0.00294877 | 0 | 0 | 2(Loss) | true |
| Glaze | 1601.38 | 0.107755 | 8185.55ms | 3808 | 640 | 3821.72 | 2267.79 | 0.00516722 | 2.45496 | 7.75919 | 1.36922 | 0.00289604 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1469.05 | 0.323521 | 8163.33ms | 3808 | 2560 | 163745 | 2472.07 | 0.0564743 | 2.64961 | 5.54019 | 0.875002 | 0.0118442 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5188.01 | 0.137054 | 8061.28ms | 4300 | 320 | 375.551 | 790.438 | 0.0712138 | 0.835093 | 1.38093 | 0.232791 | 0.00232558 | 0 | 0 | 1(Win) | true |
| Glaze | 1931.05 | 0.528658 | 8123.95ms | 4300 | 1280 | 161328 | 2123.61 | 0.21978 | 2.03357 | 3.87372 | 0.649535 | 0.00281722 | 0 | 0 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6446.66 | 0.178892 | 8057.9ms | 4300 | 80 | 103.595 | 636.112 | 0.045176 | 0.696642 | 1.26419 | 0.205581 | 0.00116279 | 0 | 0 | 1(Win) | true |
| Glaze | 2335.48 | 0.553819 | 8122.38ms | 4300 | 2560 | 242080 | 1755.87 | 0.0305988 | 1.69153 | 3.17326 | 0.490467 | 0.00141733 | 0 | 0 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3688.06 | 0.143832 | 8051.53ms | 2889 | 160 | 184.727 | 747.05 | 0.320615 | 1.18475 | 2.26341 | 0.294912 | 0.00519211 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3573.52 | 0.706306 | 8079.54ms | 2889 | 320 | 9489.38 | 770.994 | 0.00243187 | 1.21241 | 2.47664 | 0.393908 | 0.00518778 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2456.08 | 0.254841 | 8045.74ms | 2889 | 40 | 326.897 | 1121.78 | 0.037872 | 1.69425 | 3.50675 | 0.893043 | 0.00519211 | 0 | 0 | 3(Loss) | true |
| Glaze | 2135.78 | 0.14388 | 8051.21ms | 2889 | 320 | 1102.39 | 1290.01 | 0.316891 | 1.91844 | 6.46729 | 1.21322 | 0.00417424 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 4026.18 | 1.00387 | 8059.53ms | 2889 | 160 | 7550.62 | 684.312 | 0.269615 | 1.09809 | 2.40083 | 0.376255 | 0.00415369 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 3901.34 | 0.767079 | 8063ms | 2889 | 640 | 18781.4 | 706.209 | 0.336546 | 1.12095 | 2.18833 | 0.276919 | 0.00416342 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2664.38 | 0.192894 | 8073.85ms | 2889 | 40 | 159.148 | 1034.08 | 0.320513 | 1.57189 | 3.43268 | 0.875043 | 0.00384216 | 0 | 0 | 3(Loss) | true |
| Glaze | 2219.82 | 0.246176 | 8049.9ms | 2889 | 30 | 280.075 | 1241.17 | 0.0375849 | 1.85467 | 6.39183 | 1.19592 | 0.00341525 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4320.56 | 0.154083 | 8063.04ms | 3808 | 160 | 268.376 | 840.538 | 0.241499 | 0.994008 | 1.93986 | 0.233718 | 0.00393579 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3632.18 | 1.51934 | 8128.04ms | 3808 | 320 | 73844.1 | 999.837 | 0.306612 | 1.13606 | 2.07931 | 0.315389 | 0.003976 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 2898.44 | 0.210419 | 8066.08ms | 3808 | 320 | 2224.26 | 1252.95 | 0.0535948 | 1.41622 | 3.40074 | 0.81355 | 0.00368632 | 0 | 0 | 3(Loss) | true |
| Glaze | 2488.22 | 0.173479 | 8095ms | 3808 | 160 | 1025.72 | 1459.51 | 0.555479 | 1.62612 | 6.14942 | 1.198 | 0.0031529 | 0 | 0 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) | 4725.96 | 0.721816 | 8117.27ms | 3808 | 2560 | 78760.2 | 768.435 | 0.314028 | 0.912339 | 2.0218 | 0.301997 | 0.00318993 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 4378.97 | 0.915287 | 8102.59ms | 3808 | 1280 | 73752.1 | 829.325 | 1.0472 | 0.974454 | 1.88288 | 0.220063 | 0.00315229 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3073.55 | 0.133246 | 8081.78ms | 3808 | 640 | 1586.36 | 1181.56 | 0.148461 | 1.34597 | 3.34191 | 0.799895 | 0.00289071 | 0 | 0 | 3(Loss) | true |
| Glaze | 2611.16 | 0.131456 | 8117.31ms | 3808 | 160 | 534.819 | 1390.79 | 0.127014 | 1.55711 | 6.09191 | 1.18487 | 0.00258994 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2085.04 | 0.37529 | 8185.24ms | 4557 | 2560 | 156641 | 2084.32 | 0.284484 | 1.88558 | 4.87667 | 0.95282 | 0.00370404 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1697.31 | 0.424118 | 8179.11ms | 4557 | 320 | 37736.6 | 2560.47 | 0.117426 | 2.30823 | 6.27321 | 1.14066 | 0.00381282 | 0 | 0 | 2(Loss) | true |
| Glaze | 1520.36 | 0.228697 | 8210.47ms | 4557 | 2560 | 109403 | 2858.46 | 0.026149 | 2.54496 | 9.11982 | 1.68005 | 0.00500938 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1437.85 | 0.41924 | 8172.53ms | 4557 | 1280 | 205527 | 3022.5 | 0.101633 | 2.68352 | 6.11916 | 1.11806 | 0.00984406 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2943.72 | 0.457716 | 8141.53ms | 4557 | 640 | 29223.8 | 1476.33 | 0.0894062 | 1.37748 | 3.5666 | 0.644284 | 0.00258599 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2238.15 | 0.433923 | 8127.88ms | 4557 | 2560 | 181738 | 1941.73 | 0.107171 | 1.76308 | 4.96511 | 0.833663 | 0.00238567 | 0 | 0 | 2(Loss) | true |
| Glaze | 1891.76 | 0.265345 | 8183.84ms | 4557 | 2560 | 95123.6 | 2297.27 | 0.570485 | 2.06522 | 7.7968 | 1.36954 | 0.00477751 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1550.45 | 0.357183 | 8170.95ms | 4557 | 2560 | 256604 | 2802.99 | 0.401711 | 2.48915 | 5.54334 | 0.965768 | 0.00992584 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7829.29 | 0.376252 | 8081.09ms | 4743 | 160 | 756.031 | 577.737 | 0.00216366 | 0.581886 | 1.04512 | 0.175838 | 0.00210837 | 0 | 0 | 1(Win) | true |
| Glaze | 3377.5 | 0.324331 | 8088.71ms | 4743 | 640 | 12074.6 | 1339.24 | 0.169236 | 1.20823 | 3.1906 | 0.53405 | 0.00253564 | 0 | 0 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10615.8 | 0.239039 | 8068.59ms | 4743 | 160 | 165.98 | 426.087 | 0.173387 | 0.462977 | 0.937171 | 0.150538 | 0.00105419 | 0 | 0 | 1(Win) | true |
| Glaze | 4203.47 | 0.347673 | 8080.31ms | 4743 | 1280 | 17916.1 | 1076.08 | 0.159758 | 0.992912 | 2.58402 | 0.401645 | 0.00125695 | 0 | 0 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2191.58 | 0.45553 | 8162.01ms | 5312 | 2560 | 283842 | 2311.54 | 0.313781 | 1.77223 | 4.97741 | 0.945973 | 0.00306396 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1835.93 | 0.35529 | 8186.1ms | 5312 | 2560 | 246042 | 2759.32 | 0.511985 | 2.103 | 5.84281 | 1.03784 | 0.00317317 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1671.72 | 0.284163 | 8189.67ms | 5312 | 2560 | 189829 | 3030.36 | 0.6287 | 2.30567 | 5.33434 | 0.962726 | 0.0088837 | 0 | 0 | 3(Loss) | true |
| Glaze | 1522.72 | 0.365621 | 8201.72ms | 5312 | 2560 | 378771 | 3326.88 | 0.0190411 | 2.50251 | 8.99285 | 1.67395 | 0.00434894 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3061.74 | 0.647273 | 8123.59ms | 5312 | 160 | 18351.6 | 1654.59 | 0.543989 | 1.31675 | 3.85222 | 0.681288 | 0.00208726 | 0 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 2364.55 | 0.37697 | 8178.62ms | 5312 | 2560 | 166983 | 2142.44 | 0.191423 | 1.66148 | 4.71612 | 0.773156 | 0.00218726 | 0 | 0 | 2(Loss) | true |
| Glaze | 1899.72 | 0.191575 | 8202.37ms | 5312 | 160 | 4175.76 | 2666.67 | 0.126958 | 2.05512 | 7.85956 | 1.40832 | 0.00383683 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1820.95 | 0.313019 | 8190.86ms | 5312 | 2560 | 194134 | 2782.03 | 0.0261512 | 2.12761 | 4.88649 | 0.844881 | 0.00870251 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8082.31 | 0.155144 | 8070.49ms | 5865 | 640 | 737.762 | 692.042 | 0.154447 | 0.548214 | 1.12089 | 0.193521 | 0.0017053 | 0 | 0 | 1(Win) | true |
| Glaze | 2628.61 | 0.7353 | 8139.68ms | 5865 | 640 | 156673 | 2127.86 | 0.0430119 | 1.49528 | 3.45252 | 0.585849 | 0.00216805 | 0 | 0 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10411.8 | 0.21255 | 8074.29ms | 5865 | 160 | 208.605 | 537.206 | 0.253103 | 0.445011 | 1.03461 | 0.173061 | 0.000852515 | 0 | 0 | 1(Win) | true |
| Glaze | 3668.61 | 0.732975 | 8101.01ms | 5865 | 1280 | 159853 | 1524.64 | 0.753715 | 1.09124 | 2.95449 | 0.475535 | 0.00118446 | 0 | 0 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4741.81 | 0.470837 | 8074.07ms | 4557 | 2560 | 47670.7 | 916.505 | 0.822249 | 0.890148 | 1.95041 | 0.300198 | 0.0032913 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4284.85 | 0.286719 | 8041.18ms | 4557 | 640 | 5412.27 | 1014.25 | 0.0190992 | 0.97876 | 2.07966 | 0.326531 | 0.00427673 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3695.15 | 0.36915 | 8131.15ms | 4557 | 160 | 3015.91 | 1176.11 | 0.358926 | 1.11529 | 2.24073 | 0.407285 | 0.0032889 | 0 | 0 | 3(Loss) | true |
| Glaze | 3485.11 | 0.373101 | 8072.82ms | 4557 | 2560 | 55413.8 | 1246.99 | 0.0481867 | 1.16989 | 3.63442 | 0.601713 | 0.00364943 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5615.48 | 0.277382 | 8095.02ms | 4557 | 80 | 368.663 | 773.913 | 0.0500452 | 0.772241 | 1.86 | 0.277375 | 0.00218894 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4737.31 | 0.361362 | 8108.79ms | 4557 | 640 | 7033.3 | 917.377 | 0.555723 | 0.895581 | 1.98905 | 0.303713 | 0.00315209 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4086.6 | 0.298458 | 8094.66ms | 4557 | 1280 | 12894.7 | 1063.45 | 0.216907 | 1.01891 | 2.15032 | 0.384463 | 0.00219391 | 0 | 0 | 3(Loss) | true |
| Glaze | 3859.58 | 0.121667 | 8089.44ms | 4557 | 640 | 1201.18 | 1126 | 0.276486 | 1.07317 | 3.54378 | 0.57889 | 0.00253971 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5031.89 | 0.898428 | 8084.98ms | 5312 | 80 | 6545.02 | 1006.76 | 0.33288 | 0.833897 | 1.86879 | 0.271084 | 0.00287321 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4737.71 | 0.486873 | 8098.49ms | 5312 | 40 | 1084.1 | 1069.28 | 0.0943897 | 0.879824 | 1.89759 | 0.289533 | 0.0038686 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 3945.66 | 0.345733 | 8059.21ms | 5312 | 2560 | 50442.8 | 1283.92 | 0.815872 | 1.03318 | 2.38686 | 0.436371 | 0.00285409 | 0 | 0 | 3(Loss) | true |
| Glaze | 3530.01 | 0.29786 | 8100.66ms | 5312 | 30 | 548.162 | 1435.1 | 0.0790348 | 1.14762 | 3.9759 | 0.687123 | 0.00352033 | 0 | 0 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5644.49 | 0.714246 | 8065.25ms | 5312 | 1280 | 52598.4 | 897.498 | 0.160337 | 0.749917 | 1.79123 | 0.251506 | 0.00188135 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5136.06 | 0.549673 | 8101.15ms | 5312 | 2560 | 75249.6 | 986.343 | 0.369912 | 0.814506 | 1.81984 | 0.269955 | 0.00293153 | 0 | 0 | 2(Loss) | true |
| Jsonifier | 4305.15 | 0.686518 | 8062.65ms | 5312 | 160 | 10441.5 | 1176.71 | 0.00424895 | 0.958104 | 2.3093 | 0.416792 | 0.00197666 | 0 | 0 | 3(Loss) | true |
| Glaze | 3906.36 | 0.258388 | 8083.85ms | 5312 | 80 | 898.264 | 1296.84 | 0.0241029 | 1.04597 | 3.89816 | 0.667545 | 0.0023814 | 0 | 0 | 4(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19571.6 | 0.165615 | 9218.57ms | 466906 | 30 | 42592 | 22751.1 | 0.183536 | 0.191131 | 0.594402 | 0.0590269 | 0.000132075 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 17885.4 | 0.236398 | 9362.33ms | 466906 | 640 | 2.21681e+06 | 24896.1 | 0.0662065 | 0.207207 | 0.56696 | 0.0439361 | 0.000399575 | 0 | 0 | 2(Loss) | true |
| Glaze | 1995.56 | 0.12498 | 9776.49ms | 466906 | 320 | 2.48865e+07 | 223134 | 0.00301958 | 1.84454 | 7.79244 | 1.51077 | 0.00265092 | 0 | 0 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19500.3 | 0.119632 | 9221.48ms | 466906 | 2560 | 1.91034e+06 | 22834.3 | 0.175975 | 0.190082 | 0.593265 | 0.0587742 | 0.000118121 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) | 17319.2 | 0.135864 | 9397.24ms | 466906 | 2560 | 3.12361e+06 | 25710 | 0.102598 | 0.213612 | 0.565893 | 0.0436962 | 0.00039623 | 0 | 0 | 2(Loss) | true |
| Glaze | 1988.37 | 0.063721 | 9763.04ms | 466906 | 1280 | 2.60639e+07 | 223940 | 0.0432389 | 1.85113 | 7.79132 | 1.51052 | 0.00261426 | 0 | 0 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3909.34 | 0.119202 | 8500.38ms | 699405 | 160 | 6.61816e+06 | 170618 | 0.0680479 | 0.950599 | 3.57547 | 0.622849 | 0.00209292 | 0 | 0 | 1(Win) | true |
| Glaze | 2582.61 | 0.0770855 | 5311.27ms | 699405 | 640 | 2.53668e+07 | 258268 | 0.201242 | 1.42314 | 5.20799 | 1.16677 | 0.00355908 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1874.3 | 0.178797 | 7279.53ms | 767297 | 320 | 1.55926e+08 | 390413 | 0.147356 | 1.94158 | 6.85912 | 1.04905 | 0.00290026 | 0 | 0 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3874.78 | 0.0695281 | 8480.34ms | 699405 | 1280 | 1.83355e+07 | 172140 | 0.120746 | 0.948154 | 3.57497 | 0.622745 | 0.00207991 | 0 | 0 | 1(Win) | true |
| Glaze | 2627.33 | 0.152507 | 5271ms | 699405 | 160 | 2.39842e+07 | 253871 | 0.467208 | 1.39978 | 5.2075 | 1.16667 | 0.00342586 | 0 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 1810.34 | 0.587823 | 7408.99ms | 767297 | 30 | 1.69364e+08 | 404207 | 0.0107547 | 2.01519 | 6.86002 | 1.04929 | 0.00378319 | 0 | 0 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4829.92 | 0.0628143 | 7197.16ms | 631514 | 1280 | 7.85259e+06 | 124693 | 0.0547438 | 0.763941 | 3.03145 | 0.308879 | 0.000397721 | 0 | 0 | 1(Win) | true |
| Glaze | 1960.35 | 0.111239 | 5899.31ms | 631514 | 320 | 3.73735e+07 | 307220 | 0.169195 | 1.87903 | 8.30514 | 1.51054 | 0.00348735 | 0 | 0 | 2(Loss) | true |
