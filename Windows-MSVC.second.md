# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)
Just a bit of performance profiling of some JSON libraries (compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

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

> **How the sampling/convergence works (INTEL(R) XEON(R) PLATINUM 8573C-AVX512):**  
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

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1812.55 | 1.09714 | 5666.82ms | 824646 | 160 | 3.62576e+09 | 433888 | 0.675449 | 1.20963 | 1(Win) | true |
| Glaze | 617.285 | 0.414545 | 6195.41ms | 824646 | 30 | 8.36813e+08 | 1.27404e+06 | 0.17525 | 3.55057 | 2(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 2121.54 | 0.460644 | 9566.6ms | 824646 | 160 | 4.66533e+08 | 370694 | 0.0649541 | 1.03341 | 1(Win) | true |
| Jsonifier | 1902.19 | 0.766607 | 5352.3ms | 824646 | 80 | 8.03643e+08 | 413441 | 1.0587 | 1.1525 | 2(Loss) | true |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2188.45 | 0.244548 | 6104.01ms | 532959 | 640 | 2.06454e+08 | 232251 | 0.309519 | 1.002 | 1(Win) | true |
| simdjson (ondemand) | 1739.43 | 0.437838 | 7625.18ms | 532959 | 80 | 1.30945e+08 | 292204 | 0.00983999 | 1.26071 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 1484.68 | 0.170209 | 8919.77ms | 532959 | 640 | 2.17303e+08 | 342342 | 0.1916 | 1.47709 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1476.26 | 0.425402 | 8941.63ms | 532959 | 160 | 3.43227e+08 | 344296 | 0.0590321 | 1.48552 | 3(Tie) | true |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2618.35 | 0.164093 | 5741.59ms | 532959 | 1280 | 1.29874e+08 | 194118 | 0.347401 | 0.837327 | 1(Win) | true |
| simdjson (ondemand) | 2044.42 | 0.885521 | 7099.96ms | 532959 | 30 | 1.45401e+08 | 248613 | 0.00938627 | 1.07249 | 2(Loss) | true |
| Glaze | 1701.87 | 0.619532 | 8511.97ms | 532959 | 160 | 5.47749e+08 | 298653 | 0.163175 | 1.28851 | 3(Loss) | true |
| Jsonifier | 1677.26 | 0.18268 | 8474.23ms | 532959 | 640 | 1.96131e+08 | 303035 | 0.00510435 | 1.30735 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2428.14 | 0.45639 | 7231.37ms | 704785 | 80 | 1.27682e+08 | 276811 | 0.184352 | 0.903135 | 1(Win) | true |
| simdjson (ondemand) | 2174.79 | 0.262196 | 8074.44ms | 704785 | 320 | 2.10126e+08 | 309058 | 0.132229 | 1.00834 | 2(Loss) | true |
| Jsonifier | 1832.93 | 0.142409 | 9506.15ms | 704785 | 640 | 1.74531e+08 | 366700 | 0.232379 | 1.19644 | 3(Loss) | true |
| Glaze | 1666.35 | 0.147055 | 5268.97ms | 704785 | 640 | 2.25175e+08 | 403358 | 0.185362 | 1.31608 | 4(Loss) | true |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2865.1 | 0.177621 | 6792.83ms | 704785 | 640 | 1.11123e+08 | 234594 | 0.107148 | 0.765235 | 1(Win) | true |
| simdjson (ondemand) | 2521.87 | 0.143802 | 7609.42ms | 704785 | 1280 | 1.88023e+08 | 266523 | 0.167068 | 0.869486 | 2(Loss) | true |
| Jsonifier | 2058.75 | 0.165823 | 9187.7ms | 704785 | 640 | 1.87576e+08 | 326477 | 0.331187 | 1.06513 | 3(Loss) | true |
| Glaze | 1854 | 0.227452 | 5045.87ms | 704785 | 320 | 2.17581e+08 | 362532 | 0.0578732 | 1.18281 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 882.576 | 0.50295 | 289.162ms | 2632 | 4890 | 1.00052e+06 | 2844.03 | 0.45647 | 2.4549 | 1(Win) | true |
| Jsonifier (two-stage) | 779.525 | 0.15528 | 333.036ms | 2632 | 160 | 4000 | 3220 | 0.350604 | 2.78637 | 2(Loss) | true |
| Glaze | 540.575 | 0.352947 | 443.607ms | 2632 | 30 | 8057.47 | 4643.33 | 0.0718391 | 4.0271 | 3(Loss) | true |
| simdjson (ondemand) | 510.869 | 0.253218 | 520.715ms | 2632 | 30 | 4643.68 | 4913.33 | 0.472654 | 4.2535 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1197.05 | 0.191087 | 260.699ms | 2632 | 160 | 2568.79 | 2096.88 | 0.56313 | 1.7972 | 1(Win) | true |
| Jsonifier (two-stage) | 1027.93 | 0.175917 | 302.409ms | 2632 | 160 | 2952.44 | 2441.88 | 0.988343 | 2.10121 | 2(Loss) | true |
| Glaze | 989.19 | 0.305504 | 302.166ms | 2632 | 40 | 2403.85 | 2537.5 | 0.490196 | 2.18207 | 3(Loss) | true |
| simdjson (ondemand) | 756.33 | 0.161642 | 388.456ms | 2632 | 80 | 2302.22 | 3318.75 | 0.412603 | 2.86884 | 4(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5028.37 | 1.10684 | 53.4677ms | 2632 | 4890 | 149277 | 499.182 | 0.606212 | 0.406818 | 1(Win) | true |
| Glaze | 2046.95 | 0.2474 | 129.41ms | 2632 | 320 | 2945.14 | 1226.25 | 0.0509944 | 1.0471 | 2(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6173.89 | 0.370015 | 46.1874ms | 2632 | 1280 | 2896.7 | 406.562 | 2.10685 | 0.32626 | 1(Win) | true |
| Glaze | 2287.08 | 0.627242 | 110.847ms | 2632 | 80 | 3791.14 | 1097.5 | 0.91954 | 0.924003 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 993.208 | 0.750494 | 326.75ms | 3370 | 1280 | 754890 | 3235.86 | 0.296086 | 2.18056 | 1(Win) | true |
| Jsonifier (two-stage) | 946.652 | 0.20226 | 349.184ms | 3370 | 80 | 3772.15 | 3395 | 0.369549 | 2.29582 | 2(Loss) | true |
| Glaze | 682.389 | 0.317646 | 485.92ms | 3370 | 4890 | 1.09444e+06 | 4709.75 | 1.14061 | 3.18929 | 3(Loss) | true |
| simdjson (ondemand) | 632.343 | 0.163327 | 521.273ms | 3370 | 80 | 5512.66 | 5082.5 | 0.395062 | 3.4408 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1335.64 | 0.200343 | 298.207ms | 3370 | 80 | 1859.18 | 2406.25 | 0.0519751 | 1.61875 | 1(Win) | true |
| Jsonifier (two-stage) | 1212.79 | 0.394327 | 318.596ms | 3370 | 30 | 3275.86 | 2650 | 0 | 1.78129 | 2(Loss) | true |
| Glaze | 1102.53 | 0.196148 | 337.514ms | 3370 | 40 | 1307.69 | 2915 | 0.401837 | 1.95927 | 3(Loss) | true |
| simdjson (ondemand) | 929.539 | 0.16889 | 395.798ms | 3370 | 80 | 2727.85 | 3457.5 | 0.0722543 | 2.32841 | 4(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5299.63 | 1.11775 | 70.0193ms | 3643 | 4890 | 262560 | 655.562 | 0.325184 | 0.394033 | 1(Win) | true |
| Glaze | 2236.36 | 0.751925 | 160.84ms | 3682 | 1280 | 178421 | 1570.16 | 0.188717 | 0.960314 | 2(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6259.88 | 0.37421 | 61.52ms | 3643 | 640 | 2760.56 | 555 | 0.338983 | 0.328136 | 1(Win) | true |
| Glaze | 2660.8 | 0.199274 | 143.543ms | 3682 | 320 | 2213.07 | 1319.69 | 1.23948 | 0.801901 | 2(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1539.92 | 0.450184 | 188.933ms | 2632 | 40 | 2153.85 | 1630 | 0 | 1.4022 | 1(Win) | true |
| Jsonifier | 1465.2 | 0.220328 | 178.836ms | 2632 | 160 | 2279.48 | 1713.12 | 0.0364697 | 1.46915 | 2(Loss) | true |
| Glaze | 1009.72 | 0.493508 | 277.812ms | 2632 | 4890 | 735983 | 2485.91 | 0.139191 | 2.14385 | 3(Loss) | true |
| simdjson (ondemand) | 928.366 | 0.222574 | 279.859ms | 2632 | 80 | 2897.15 | 2703.75 | 0.322581 | 2.32989 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1824.88 | 0.130856 | 160.451ms | 2632 | 640 | 2073.33 | 1375.47 | 0.0794552 | 1.17427 | 1(Win) | true |
| Jsonifier | 1720.7 | 0.379683 | 167.17ms | 2632 | 80 | 2454.11 | 1458.75 | 1.10169 | 1.23759 | 2(Loss) | true |
| Glaze | 1621.11 | 0.732106 | 173.387ms | 2632 | 4890 | 628352 | 1548.36 | 0.0280582 | 1.32067 | 3(Loss) | true |
| simdjson (ondemand) | 1466.81 | 0.186726 | 194.455ms | 2632 | 160 | 1633.65 | 1711.25 | 0.0729927 | 1.47253 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1843.53 | 0.527832 | 180.159ms | 3370 | 30 | 2540.23 | 1743.33 | 0.19084 | 1.17945 | 1(Win) | true |
| Jsonifier | 1568.11 | 0.128574 | 215.97ms | 3370 | 640 | 4444.22 | 2049.53 | 0.296443 | 1.37599 | 2(Loss) | true |
| simdjson (ondemand) | 1154 | 0.375933 | 297.219ms | 3370 | 40 | 4384.62 | 2785 | 0.541516 | 1.87929 | 3(Loss) | true |
| Glaze | 1096.89 | 0.437563 | 296.917ms | 3370 | 30 | 4931.03 | 2930 | 0.22805 | 1.97984 | 4(Loss) | true |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2109.19 | 0.314213 | 178.09ms | 3370 | 80 | 1833.86 | 1523.75 | 0.408497 | 1.01694 | 1(Win) | true |
| simdjson (ondemand) | 1864.92 | 0.455747 | 195.754ms | 3370 | 30 | 1850.57 | 1723.33 | 0.583658 | 1.15163 | 2(Loss) | true |
| Jsonifier | 1756.38 | 0.603764 | 205.93ms | 3370 | 4890 | 596854 | 1829.84 | 0.0644027 | 1.22373 | 3(Loss) | true |
| Glaze | 1711.79 | 0.356147 | 231.125ms | 3370 | 40 | 1788.46 | 1877.5 | 0.044405 | 1.2585 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 350.444 | 0.270693 | 1414.08ms | 4953 | 4890 | 6.50971e+06 | 13478.8 | 0.031328 | 6.24304 | 1(Win) | true |
| Jsonifier | 347.746 | 0.226246 | 1392.53ms | 4953 | 30 | 28333.3 | 13583.3 | 0.195934 | 6.28823 | 2(Loss) | true |
| simdjson (ondemand) | 206.818 | 0.311374 | 2355.07ms | 4953 | 1280 | 6.47342e+06 | 22839.1 | 0.158628 | 10.5853 | 3(Loss) | true |
| Glaze | 194.032 | 0.330135 | 2484.08ms | 4953 | 2560 | 1.65354e+07 | 24344.2 | 0.610075 | 11.2867 | 4(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 430.734 | 0.290642 | 1384ms | 4953 | 2560 | 2.60062e+06 | 10966.3 | 0.442224 | 5.07536 | 1(Win) | true |
| Jsonifier | 420.955 | 0.275229 | 1382.5ms | 4953 | 4890 | 4.66405e+06 | 11221 | 0.207805 | 5.1951 | 2(Loss) | true |
| simdjson (ondemand) | 236.507 | 0.32941 | 2305.54ms | 4953 | 2560 | 1.10805e+07 | 19972.1 | 0.0566876 | 9.25497 | 3(Loss) | true |
| Glaze | 218.72 | 0.235696 | 2416.17ms | 4953 | 4890 | 1.26699e+07 | 21596.3 | 0.220024 | 10.01 | 4(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 933.512 | 0.289383 | 496.009ms | 4630 | 30 | 5620.69 | 4730 | 0.560617 | 2.32363 | 1(Win) | true |
| Glaze | 642.393 | 0.342473 | 703.552ms | 4630 | 4890 | 2.70971e+06 | 6873.54 | 0.0263802 | 3.39686 | 2(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 932.034 | 1.14623 | 487.696ms | 4630 | 640 | 1.88723e+06 | 4737.5 | 0.24466 | 2.32687 | 1(Win) | true |
| Glaze | 694.306 | 0.640916 | 650.92ms | 4630 | 1280 | 2.12654e+06 | 6359.61 | 0.185153 | 3.13758 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 788.249 | 0.337486 | 1490.47ms | 11902 | 2560 | 6.04596e+06 | 14399.8 | 0.00841011 | 2.77545 | 1(Win) | true |
| Jsonifier | 762.363 | 0.921425 | 1514.4ms | 11902 | 320 | 6.02263e+06 | 14888.8 | 0.172407 | 2.86954 | 2(Loss) | true |
| simdjson (ondemand) | 476.78 | 0.253818 | 2463.35ms | 11902 | 2560 | 9.34735e+06 | 23806.9 | 0.373036 | 4.59058 | 3(Loss) | true |
| Glaze | 408.318 | 0.303162 | 2858.84ms | 11902 | 1280 | 9.0908e+06 | 27798.5 | 0.196834 | 5.36357 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 958.754 | 0.294093 | 1477.83ms | 11902 | 4890 | 5.92793e+06 | 11838.9 | 0.17497 | 2.27938 | 1(Win) | true |
| Jsonifier | 918.162 | 0.294199 | 1514.75ms | 11902 | 2560 | 3.38628e+06 | 12362.3 | 0.365339 | 2.38041 | 2(Loss) | true |
| simdjson (ondemand) | 542.357 | 0.221824 | 2410.99ms | 11902 | 4890 | 1.05389e+07 | 20928.3 | 0.125225 | 4.03484 | 3(Loss) | true |
| Glaze | 460.241 | 0.213515 | 2801.98ms | 11902 | 4890 | 1.35593e+07 | 24662.4 | 0.0413891 | 4.75771 | 4(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2008.08 | 0.648185 | 719.121ms | 14795 | 1280 | 2.65506e+06 | 7026.41 | 0.122456 | 1.08638 | 1(Win) | true |
| Glaze | 1715.45 | 0.135931 | 827.139ms | 14795 | 40 | 5000 | 8225 | 0.468241 | 1.27003 | 2(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2083.1 | 0.470311 | 689.421ms | 14795 | 2560 | 2.59788e+06 | 6773.36 | 0.645183 | 1.04565 | 1(Win) | true |
| Glaze | 1808.71 | 0.420573 | 800.897ms | 14795 | 2560 | 2.75561e+06 | 7800.94 | 0.19366 | 1.20674 | 2(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9548.55 | 0.626652 | 53.803ms | 4953 | 320 | 3075.14 | 494.688 | 0.0631313 | 0.214463 | 1(Win) | true |
| Glaze | 7941.33 | 1.28393 | 62.5458ms | 4953 | 4890 | 285197 | 594.806 | 0.117897 | 0.261239 | 2(Loss) | true |
| Jsonifier (two-stage) | 5955.62 | 0.29834 | 85.1569ms | 4953 | 160 | 895.833 | 793.125 | 0.0787402 | 0.353314 | 3(Loss) | true |
| simdjson (ondemand) | 4299.02 | 0.548894 | 115.369ms | 4953 | 80 | 2909.81 | 1098.75 | 0.802752 | 0.494544 | 4(Loss) | true |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11078.3 | 0.705641 | 47.1995ms | 4953 | 4890 | 44266.1 | 426.38 | 0.216314 | 0.179971 | 1(Win) | true |
| Glaze | 8777.79 | 0.411953 | 56.8371ms | 4953 | 640 | 3145.15 | 538.125 | 1.11568 | 0.230483 | 2(Loss) | true |
| Jsonifier (two-stage) | 6412.28 | 0.318849 | 79.2301ms | 4953 | 1280 | 7061.42 | 736.641 | 0.45397 | 0.326068 | 3(Loss) | true |
| simdjson (ondemand) | 4629.51 | 0.220774 | 108.827ms | 4953 | 320 | 1623.73 | 1020.31 | 0.517977 | 0.458384 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13444.3 | 0.620486 | 87.0976ms | 11902 | 4890 | 134196 | 844.274 | 0.412776 | 0.156964 | 1(Win) | true |
| Glaze | 10842.4 | 0.279965 | 131.4ms | 11902 | 320 | 2748.82 | 1046.88 | 1.00473 | 0.195745 | 2(Loss) | true |
| Jsonifier (two-stage) | 8314.53 | 0.138073 | 143.694ms | 11902 | 640 | 2273.84 | 1365.16 | 0.330824 | 0.257955 | 3(Loss) | true |
| simdjson (ondemand) | 6453.81 | 0.330763 | 211.9ms | 11902 | 80 | 2707.28 | 1758.75 | 0.787966 | 0.331923 | 4(Loss) | true |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15024.8 | 0.711242 | 78.4453ms | 11902 | 4890 | 141178 | 755.46 | 0.237271 | 0.139745 | 1(Win) | true |
| Glaze | 11458.1 | 0.153348 | 104.796ms | 11902 | 640 | 1476.92 | 990.625 | 0.439698 | 0.18348 | 2(Loss) | true |
| Jsonifier (two-stage) | 8727.06 | 0.0563601 | 145.891ms | 11902 | 640 | 343.897 | 1300.62 | 0.0962001 | 0.244377 | 3(Loss) | true |
| simdjson (ondemand) | 6667.04 | 0.404346 | 196.986ms | 11902 | 80 | 3791.14 | 1702.5 | 0.147059 | 0.322362 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 546.3 | 0.339227 | 607.532ms | 3223 | 4890 | 1.78134e+06 | 5626.38 | 0.706406 | 3.98596 | 1(Win) | true |
| Jsonifier (two-stage) | 465.987 | 1.09048 | 693.711ms | 3223 | 640 | 3.31121e+06 | 6596.09 | 0.263633 | 4.67641 | 2(Loss) | true |
| Glaze | 402.667 | 0.229356 | 883.667ms | 3223 | 30 | 9195.4 | 7633.33 | 2.26206 | 5.42399 | 3(Loss) | true |
| simdjson (ondemand) | 324.013 | 0.254531 | 996.499ms | 3223 | 4890 | 2.85093e+06 | 9486.32 | 0.296436 | 6.73797 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 768.423 | 0.145355 | 560.487ms | 3223 | 160 | 5408.81 | 4000 | 0.439422 | 2.82014 | 1(Win) | true |
| Jsonifier (two-stage) | 615.267 | 0.727235 | 668.151ms | 3223 | 1280 | 1.68948e+06 | 4995.7 | 0.0641587 | 3.53666 | 2(Loss) | true |
| Glaze | 476.841 | 0.394552 | 879.651ms | 3223 | 4890 | 3.16295e+06 | 6445.95 | 0.298034 | 4.57539 | 3(Loss) | true |
| simdjson (ondemand) | 381.194 | 0.192526 | 1011.3ms | 3223 | 30 | 7229.89 | 8063.33 | 0.370675 | 5.7161 | 4(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3788.83 | 0.619979 | 72.1907ms | 3223 | 80 | 2023.73 | 811.25 | 0.154321 | 0.548131 | 1(Win) | true |
| Glaze | 1771.58 | 0.448099 | 186.346ms | 3223 | 80 | 4835.44 | 1735 | 0.289017 | 1.20871 | 2(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5299.47 | 0.989111 | 102.659ms | 3223 | 80 | 2632.91 | 580 | 0.429185 | 0.392608 | 1(Win) | true |
| Glaze | 2448.85 | 0.181524 | 149.573ms | 3223 | 640 | 3322.35 | 1255.16 | 0.606286 | 0.870693 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 960.087 | 0.246936 | 720.669ms | 5839 | 40 | 8205.13 | 5800 | 0.51458 | 2.27124 | 1(Win) | true |
| Jsonifier | 815.506 | 0.656252 | 751.279ms | 5839 | 1280 | 2.57024e+06 | 6828.28 | 0.498634 | 2.67445 | 2(Loss) | true |
| Glaze | 589.26 | 0.156223 | 1092.73ms | 5839 | 40 | 8717.95 | 9450 | 0.596073 | 3.70265 | 3(Loss) | true |
| simdjson (ondemand) | 579.557 | 0.421794 | 980.715ms | 5839 | 1280 | 2.1023e+06 | 9608.2 | 0.669553 | 3.76793 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 1070.18 | 0.338355 | 657.493ms | 5839 | 30 | 9298.85 | 5203.33 | 0.128287 | 2.03206 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1068.81 | 0.1761 | 697.04ms | 5839 | 80 | 6734.18 | 5210 | 0.579151 | 2.03796 | 1(Tie) | true |
| Glaze | 721.762 | 0.694791 | 970.208ms | 5839 | 1280 | 3.67797e+06 | 7715.16 | 0.0182304 | 3.02582 | 3(Loss) | true |
| simdjson (ondemand) | 674.529 | 0.645712 | 959.595ms | 5839 | 2560 | 7.27433e+06 | 8255.39 | 0.209582 | 3.23215 | 4(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4831.83 | 0.141698 | 144.386ms | 6938 | 640 | 2409.62 | 1369.38 | 0.227687 | 0.443341 | 1(Win) | true |
| Glaze | 2305.71 | 0.465286 | 279.088ms | 6960 | 80 | 14352.8 | 2878.75 | 0.130095 | 0.940341 | 2(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5145.95 | 0.396904 | 158.35ms | 6938 | 4890 | 127356 | 1285.79 | 0.274646 | 0.415194 | 1(Win) | true |
| Glaze | 2826.81 | 0.63853 | 236.59ms | 6960 | 4890 | 1.09925e+06 | 2348.08 | 0.0479168 | 0.761272 | 2(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3345.52 | 0.336912 | 98.1958ms | 3223 | 160 | 1533.02 | 918.75 | 0.13624 | 0.633897 | 1(Win) | true |
| Jsonifier | 3269.89 | 0.413313 | 98.7265ms | 3223 | 160 | 2415.09 | 940 | 0.939597 | 0.644892 | 2(Loss) | true |
| simdjson (ondemand) | 2604.13 | 0.22903 | 137.723ms | 3223 | 320 | 2338.46 | 1180.31 | 0.132556 | 0.816553 | 3(Loss) | true |
| Glaze | 2181.86 | 0.382885 | 146.628ms | 3223 | 80 | 2327.53 | 1408.75 | 0.266904 | 0.984099 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3809.38 | 0.191953 | 87.7247ms | 3223 | 320 | 767.633 | 806.875 | 0.154679 | 0.550921 | 1(Win) | true |
| Jsonifier | 3479.65 | 0.783448 | 93.0177ms | 3223 | 30 | 1436.78 | 883.333 | 0 | 0.594581 | 2(Loss) | true |
| simdjson (ondemand) | 3181.05 | 0.580553 | 102.758ms | 3223 | 80 | 2517.41 | 966.25 | 0.651042 | 0.661053 | 3(Loss) | true |
| Glaze | 2613.48 | 1.11188 | 127.313ms | 3223 | 1280 | 218881 | 1176.09 | 1.337 | 0.807649 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5282.9 | 0.187032 | 119.818ms | 5839 | 640 | 2487.38 | 1054.06 | 0.413345 | 0.402371 | 1(Win) | true |
| Jsonifier (two-stage) | 5057.97 | 0.177477 | 116.379ms | 5839 | 320 | 1221.69 | 1100.94 | 0.142126 | 0.421028 | 2(Loss) | true |
| simdjson (ondemand) | 3973.5 | 0.496689 | 145.146ms | 5839 | 4890 | 236924 | 1401.41 | 0.237833 | 0.538943 | 3(Loss) | true |
| Glaze | 3288.89 | 0.189699 | 176.055ms | 5839 | 160 | 1650.55 | 1693.12 | 0.110619 | 0.653522 | 4(Loss) | true |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5733.34 | 0.188516 | 104.286ms | 5839 | 640 | 2145.54 | 971.25 | 0.256739 | 0.363931 | 1(Win) | true |
| Jsonifier (two-stage) | 5367.23 | 0.370057 | 109.193ms | 5839 | 160 | 2358.49 | 1037.5 | 0 | 0.395999 | 2(Loss) | true |
| simdjson (ondemand) | 4581.78 | 0.72977 | 128.38ms | 5839 | 4890 | 384671 | 1215.36 | 0.109918 | 0.464356 | 3(Loss) | true |
| Glaze | 3737.46 | 0.498292 | 171.423ms | 5839 | 4890 | 269526 | 1489.92 | 0.953268 | 0.567458 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 748.835 | 0.349016 | 629.716ms | 4857 | 4890 | 2.2791e+06 | 6185.6 | 0.226548 | 2.9098 | 1(Win) | true |
| Jsonifier (two-stage) | 627.967 | 0.451186 | 755.95ms | 4857 | 2560 | 2.83539e+06 | 7376.17 | 0.101575 | 3.47368 | 2(Loss) | true |
| Glaze | 547.973 | 0.444393 | 875.053ms | 4857 | 2560 | 3.61237e+06 | 8452.97 | 0.807782 | 3.98278 | 3(Loss) | true |
| simdjson (ondemand) | 427.676 | 0.119478 | 1128.92ms | 4857 | 160 | 26792.1 | 10830.6 | 0.476683 | 5.10837 | 4(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1120.64 | 0.211785 | 517.154ms | 4857 | 30 | 2298.85 | 4133.33 | 0.161031 | 1.93806 | 1(Win) | true |
| Glaze | 971.426 | 0.42277 | 553.853ms | 4857 | 2560 | 1.04032e+06 | 4768.24 | 0.0221141 | 2.241 | 2(Loss) | true |
| Jsonifier (two-stage) | 875.782 | 0.535479 | 637.782ms | 4857 | 1280 | 1.02669e+06 | 5288.98 | 0.284275 | 2.48847 | 3(Loss) | true |
| simdjson (ondemand) | 606.282 | 0.160991 | 871.759ms | 4857 | 40 | 6051.28 | 7640 | 0.130719 | 3.60199 | 4(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5282.39 | 0.216782 | 94.4642ms | 4857 | 640 | 2312.6 | 876.875 | 0.602196 | 0.399249 | 1(Win) | true |
| Glaze | 2177.38 | 0.492827 | 222.183ms | 4857 | 4890 | 537482 | 2127.32 | 1.21995 | 0.990293 | 2(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5835.87 | 0.996612 | 90.8461ms | 4857 | 2560 | 160183 | 793.711 | 0.350652 | 0.357676 | 1(Win) | true |
| Glaze | 2588.24 | 0.499473 | 195.073ms | 4857 | 4890 | 390715 | 1789.63 | 1.92328 | 0.829937 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 879.411 | 0.140566 | 758.843ms | 6701 | 160 | 16694.6 | 7266.88 | 0.146425 | 2.48295 | 1(Win) | true |
| Jsonifier (two-stage) | 823.482 | 0.325436 | 822.008ms | 6701 | 4890 | 3.11896e+06 | 7760.43 | 0.0780778 | 2.65157 | 2(Loss) | true |
| Glaze | 667.123 | 0.391535 | 991.531ms | 6701 | 2560 | 3.6012e+06 | 9579.3 | 0.0399465 | 3.27309 | 3(Loss) | true |
| simdjson (ondemand) | 585.955 | 0.143448 | 1153.65ms | 6701 | 80 | 19580.7 | 10906.2 | 0.149219 | 3.72668 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1199.76 | 0.639161 | 631.242ms | 6701 | 1280 | 1.48363e+06 | 5326.56 | 0.0587027 | 1.8163 | 1(Win) | true |
| Jsonifier (two-stage) | 1129.08 | 0.248421 | 686.419ms | 6701 | 30 | 5931.03 | 5660 | 0.468933 | 1.92617 | 2(Loss) | true |
| Glaze | 1116.58 | 0.216572 | 654.355ms | 6701 | 30 | 4609.2 | 5723.33 | 0.175029 | 1.95241 | 3(Loss) | true |
| simdjson (ondemand) | 798.321 | 0.269182 | 887.835ms | 6701 | 4890 | 2.27052e+06 | 8005.01 | 0.0657058 | 2.73279 | 4(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3734.2 | 0.394415 | 176.863ms | 7376 | 80 | 4416.14 | 1883.75 | 0.0664011 | 0.575664 | 1(Win) | true |
| Glaze | 1764.09 | 1.71362 | 390.2ms | 7376 | 40 | 186763 | 3987.5 | 0.478369 | 1.23066 | 2(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4503.75 | 0.259353 | 162.488ms | 7376 | 160 | 2625.39 | 1561.88 | 0.199681 | 0.47661 | 1(Win) | true |
| Glaze | 2268.47 | 0.794087 | 326.973ms | 7376 | 2560 | 1.55221e+06 | 3100.9 | 1.71722 | 0.951495 | 2(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2070.74 | 0.184315 | 234.182ms | 4857 | 160 | 2719.73 | 2236.88 | 0.250836 | 1.045 | 1(Win) | true |
| simdjson (ondemand) | 1561.35 | 0.406727 | 326.903ms | 4857 | 30 | 4367.82 | 2966.67 | 0.335946 | 1.38858 | 2(Loss) | true |
| Jsonifier | 1468.92 | 0.364074 | 321.925ms | 4857 | 30 | 3954.02 | 3153.33 | 0 | 1.47411 | 3(Loss) | true |
| Glaze | 1175.63 | 0.260999 | 423.805ms | 4857 | 30 | 3172.41 | 3940 | 0.853242 | 1.85184 | 4(Loss) | true |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2428.31 | 0.203788 | 221.53ms | 4857 | 80 | 1208.86 | 1907.5 | 0.262812 | 0.885068 | 1(Win) | true |
| simdjson (ondemand) | 1854.89 | 0.1319 | 305.652ms | 4857 | 320 | 3471.69 | 2497.19 | 0.389447 | 1.1669 | 2(Loss) | true |
| Jsonifier | 1688.46 | 0.335426 | 310.247ms | 4857 | 30 | 2540.23 | 2743.33 | 0.121359 | 1.27943 | 3(Loss) | true |
| Glaze | 1481.45 | 0.3406 | 342.232ms | 4857 | 30 | 3402.3 | 3126.67 | 0 | 1.46494 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2579.44 | 0.36811 | 281.118ms | 6701 | 40 | 3326.92 | 2477.5 | 0.0336474 | 0.834547 | 1(Win) | true |
| simdjson (ondemand) | 1927.5 | 0.422389 | 337.192ms | 6701 | 2560 | 502058 | 3315.47 | 0.143946 | 1.12563 | 2(Loss) | true |
| Jsonifier | 1752.04 | 0.219229 | 375.177ms | 6701 | 40 | 2557.69 | 3647.5 | 0.0684932 | 1.24193 | 3(Loss) | true |
| Glaze | 1336.9 | 0.643196 | 486.099ms | 6701 | 1280 | 1.20999e+06 | 4780.16 | 0.159911 | 1.62928 | 4(Loss) | true |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3019.17 | 0.326951 | 243.901ms | 6701 | 30 | 1436.78 | 2116.67 | 0.313972 | 0.72037 | 1(Win) | true |
| simdjson (ondemand) | 2274.98 | 0.118113 | 332.753ms | 6701 | 320 | 3522.63 | 2809.06 | 0.390887 | 0.951064 | 2(Loss) | true |
| Jsonifier | 1944.39 | 0.28187 | 388.565ms | 6701 | 30 | 2574.71 | 3286.67 | 0.407332 | 1.11512 | 3(Loss) | true |
| Glaze | 938.41 | 0.275843 | 423.19ms | 6701 | 30 | 10586.2 | 6810 | 0.0977995 | 2.32396 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 758.009 | 0.2601 | 219.729ms | 1691 | 160 | 4899.37 | 2127.5 | 0.409596 | 2.84729 | 1(Win) | true |
| Glaze | 655.835 | 0.67194 | 247.946ms | 1691 | 2560 | 698873 | 2458.95 | 0.119002 | 3.29992 | 2(Loss) | true |
| Jsonifier (two-stage) | 640.793 | 0.384979 | 258.894ms | 1691 | 30 | 2816.09 | 2516.67 | 0.265604 | 3.35774 | 3(Loss) | true |
| simdjson (ondemand) | 428.615 | 0.106855 | 388.569ms | 1691 | 320 | 5172.41 | 3762.5 | 0.786874 | 5.07132 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1097.28 | 0.575914 | 188.561ms | 1691 | 2560 | 183403 | 1469.69 | 0.0585075 | 1.94224 | 1(Win) | true |
| Glaze | 928.422 | 0.735534 | 215.28ms | 1691 | 4890 | 798200 | 1736.99 | 0.0113421 | 2.31671 | 2(Loss) | true |
| Jsonifier (two-stage) | 896.936 | 0.250975 | 251.88ms | 1691 | 640 | 13031.9 | 1797.97 | 0.406786 | 2.40212 | 3(Loss) | true |
| simdjson (ondemand) | 519.347 | 0.338173 | 354.594ms | 1691 | 4890 | 539210 | 3105.17 | 0.0949504 | 4.17426 | 4(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3769.37 | 0.779764 | 41.4199ms | 1996 | 80 | 1240.51 | 505 | 0.492611 | 0.546506 | 1(Win) | true |
| Glaze | 2320.23 | 0.838373 | 86.1209ms | 1996 | 4890 | 231336 | 820.409 | 1.19739 | 0.904882 | 2(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 3053.8 | 1.26001 | 38.0439ms | 1996 | 30 | 1850.57 | 623.333 | 0 | 0.668771 | 1(Tie) | true |
| Glaze STATISTICAL TIE | 3045.65 | 0.634441 | 71.7746ms | 1996 | 160 | 2515.72 | 625 | 0 | 0.66808 | 1(Tie) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 810.835 | 0.373465 | 258.377ms | 2158 | 4890 | 439386 | 2538.16 | 0.0629596 | 2.67036 | 1(Win) | true |
| Jsonifier (two-stage) | 769.098 | 0.386212 | 289.367ms | 2158 | 2560 | 273420 | 2675.9 | 0.288408 | 2.81826 | 2(Loss) | true |
| Glaze | 747.695 | 0.503605 | 284.354ms | 2158 | 40 | 7685.9 | 2752.5 | 0.0909091 | 2.90971 | 3(Loss) | true |
| simdjson (ondemand) | 533.676 | 0.668046 | 402.464ms | 2158 | 1280 | 849514 | 3856.33 | 0.213172 | 4.06853 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1146.53 | 0.490919 | 224.019ms | 2158 | 2560 | 198787 | 1795 | 0.0914833 | 1.87772 | 1(Win) | true |
| Jsonifier (two-stage) | 1028.29 | 0.688435 | 257.519ms | 2158 | 1280 | 243000 | 2001.41 | 0.054679 | 2.09888 | 2(Loss) | true |
| Glaze | 982.28 | 1.01101 | 251.748ms | 2158 | 640 | 287160 | 2095.16 | 0.022368 | 2.19662 | 3(Loss) | true |
| simdjson (ondemand) | 679.358 | 0.174626 | 376.43ms | 2158 | 160 | 4477.59 | 3029.38 | 0.268928 | 3.19031 | 4(Loss) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2606.76 | 1.2718 | 74.7798ms | 2866 | 1280 | 227613 | 1048.52 | 1.98328 | 0.804161 | 1(Win) | true |
| Glaze | 2201.86 | 1.05731 | 141.637ms | 2866 | 1280 | 220488 | 1241.33 | 2.07691 | 0.968047 | 2(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5961.04 | 0.329076 | 50.7101ms | 2866 | 1280 | 2914.14 | 458.516 | 1.55988 | 0.341341 | 1(Win) | true |
| Glaze | 2873.3 | 0.603979 | 107.431ms | 2866 | 160 | 5281.45 | 951.25 | 1.42487 | 0.727992 | 2(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2543.7 | 0.247607 | 65.931ms | 1691 | 2560 | 6308.46 | 633.984 | 0.160454 | 0.817771 | 1(Win) | true |
| Jsonifier | 2399.13 | 0.442339 | 72.3813ms | 1691 | 320 | 2829.06 | 672.188 | 0.232992 | 0.86719 | 2(Loss) | true |
| simdjson (ondemand) | 1989.31 | 0.185779 | 86.0271ms | 1691 | 2560 | 5806.51 | 810.664 | 0.33138 | 1.05947 | 3(Loss) | true |
| Glaze | 1912.37 | 0.900355 | 99.987ms | 1691 | 2560 | 147575 | 843.281 | 0.306663 | 1.10328 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3080.91 | 0.45311 | 61.5891ms | 1691 | 320 | 1800.06 | 523.438 | 0.540216 | 0.659961 | 1(Win) | true |
| Jsonifier | 2798.55 | 0.413471 | 67.7104ms | 1691 | 320 | 1816.61 | 576.25 | 0 | 0.723193 | 2(Loss) | true |
| Glaze | 2396.94 | 0.486165 | 77.0094ms | 1691 | 4890 | 52318 | 672.802 | 0.169699 | 0.849821 | 3(Loss) | true |
| simdjson (ondemand) | 1356.96 | 0.239532 | 87.5296ms | 1691 | 320 | 2593.16 | 1188.44 | 0.343008 | 1.54969 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3084.63 | 0.291883 | 72.6212ms | 2158 | 640 | 2427.13 | 667.188 | 0.74384 | 0.677844 | 1(Win) | true |
| Jsonifier | 2482.36 | 0.315794 | 115.31ms | 2158 | 320 | 2193.48 | 829.062 | 0.338092 | 0.849988 | 2(Loss) | true |
| simdjson (ondemand) | 2409.33 | 0.371295 | 90.0868ms | 2158 | 4890 | 49187.8 | 854.192 | 0.530745 | 0.876351 | 3(Loss) | true |
| Glaze | 1990.84 | 0.824277 | 104.114ms | 2158 | 80 | 5808.54 | 1033.75 | 1.10024 | 1.06421 | 4(Loss) | true |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3604.65 | 0.451966 | 67.1188ms | 2158 | 320 | 2130.78 | 570.938 | 0.490196 | 0.568736 | 1(Win) | true |
| simdjson (ondemand) | 3004.42 | 0.433186 | 78.7604ms | 2158 | 160 | 1408.81 | 685 | 0 | 0.689139 | 2(Loss) | true |
| Jsonifier | 2848.48 | 0.3236 | 83.1385ms | 2158 | 320 | 1749.22 | 722.5 | 0.260191 | 0.732953 | 3(Loss) | true |
| Glaze | 2596.88 | 0.286337 | 90.6106ms | 2158 | 160 | 823.899 | 792.5 | 0.475436 | 0.803446 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 764.425 | 0.482675 | 568.367ms | 4390 | 2560 | 1.78899e+06 | 5476.84 | 0.121814 | 2.84708 | 1(Win) | true |
| Jsonifier (two-stage) | 630.037 | 0.357971 | 680.986ms | 4390 | 4890 | 2.76696e+06 | 6645.05 | 0.724323 | 3.46059 | 2(Loss) | true |
| Glaze | 506.08 | 0.322572 | 834.193ms | 4390 | 4890 | 3.4822e+06 | 8272.66 | 0.358022 | 4.31355 | 3(Loss) | true |
| simdjson (ondemand) | 346.92 | 0.243115 | 1242.06ms | 4390 | 4890 | 4.20924e+06 | 12068 | 0.0538017 | 6.30256 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 954.218 | 0.233513 | 546.585ms | 4390 | 40 | 4198.72 | 4387.5 | 0.284091 | 2.27424 | 1(Win) | true |
| Jsonifier (two-stage) | 754.773 | 0.0997252 | 670.818ms | 4390 | 160 | 4895.83 | 5546.88 | 1.16927 | 2.89156 | 2(Loss) | true |
| Glaze | 651.869 | 0.307829 | 762.778ms | 4390 | 40 | 15634.6 | 6422.5 | 0.0129735 | 3.34777 | 3(Loss) | true |
| simdjson (ondemand) | 252.257 | 0.259172 | 1138.84ms | 4390 | 30 | 55505.7 | 16596.7 | 0.240433 | 8.67227 | 4(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5106.62 | 0.210499 | 100.983ms | 4390 | 640 | 1906.08 | 819.844 | 1.68605 | 0.412304 | 1(Win) | true |
| Glaze | 1892.26 | 0.368594 | 208.921ms | 4390 | 40 | 2660.26 | 2212.5 | 0.0376506 | 1.13707 | 2(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5600.84 | 1.1721 | 79.0262ms | 4390 | 40 | 3070.51 | 747.5 | 0.560538 | 0.3759 | 1(Win) | true |
| Glaze | 2432.32 | 0.149451 | 181.475ms | 4390 | 320 | 2117.55 | 1721.25 | 0.510949 | 0.876515 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1293.15 | 0.324307 | 719.778ms | 9378 | 4890 | 2.46006e+06 | 6916.11 | 0.514648 | 1.6866 | 1(Win) | true |
| Jsonifier (two-stage) | 1179.99 | 0.477974 | 757.86ms | 9378 | 2560 | 3.35982e+06 | 7579.38 | 0.213939 | 1.84944 | 2(Loss) | true |
| Glaze | 827.06 | 0.392182 | 1116.52ms | 9378 | 1280 | 2.30214e+06 | 10813.7 | 0.187469 | 2.64309 | 3(Loss) | true |
| simdjson (ondemand) | 709.525 | 0.17267 | 1289.99ms | 9378 | 40 | 18948.7 | 12605 | 0.119142 | 3.08643 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1531.1 | 0.279227 | 684.482ms | 9378 | 160 | 42564.5 | 5841.25 | 0.341224 | 1.42431 | 1(Win) | true |
| Jsonifier (two-stage) | 1366.06 | 0.345946 | 752.334ms | 9378 | 2560 | 1.31321e+06 | 6546.95 | 0.29388 | 1.59693 | 2(Loss) | true |
| Glaze | 987.804 | 0.391018 | 1039.12ms | 9378 | 2560 | 3.20858e+06 | 9053.98 | 0.0405718 | 2.20984 | 3(Loss) | true |
| simdjson (ondemand) | 831.208 | 0.300217 | 1202.13ms | 9378 | 4890 | 5.10248e+06 | 10759.7 | 0.461586 | 2.63022 | 4(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6928.28 | 0.879851 | 163.923ms | 11521 | 1280 | 249206 | 1585.86 | 0.232076 | 0.309749 | 1(Win) | true |
| Glaze | 2760.38 | 0.414444 | 421.599ms | 11521 | 4890 | 1.33071e+06 | 3980.35 | 0.164699 | 0.785258 | 2(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8034.58 | 0.42701 | 144.568ms | 11521 | 80 | 2727.85 | 1367.5 | 0.182482 | 0.265997 | 1(Win) | true |
| Glaze | 3398.56 | 0.348964 | 344.49ms | 11521 | 4890 | 622389 | 3232.92 | 0.614979 | 0.635208 | 2(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1347.63 | 0.306084 | 316.499ms | 4390 | 30 | 2712.64 | 3106.67 | 0.215054 | 1.6091 | 1(Win) | true |
| Jsonifier | 1323.84 | 0.181184 | 332.335ms | 4390 | 80 | 2626.58 | 3162.5 | 0.158353 | 1.63806 | 2(Loss) | true |
| Glaze | 938.005 | 0.347813 | 460.467ms | 4390 | 30 | 7229.89 | 4463.33 | 0.374813 | 2.32563 | 3(Loss) | true |
| simdjson (ondemand) | 738.817 | 0.297145 | 578.105ms | 4390 | 30 | 8505.75 | 5666.67 | 0.642899 | 2.95503 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1478.07 | 0.264784 | 327.736ms | 4390 | 40 | 2250 | 2832.5 | 0.0294118 | 1.46752 | 1(Win) | true |
| Jsonifier | 1435.42 | 0.288655 | 322.756ms | 4390 | 30 | 2126.44 | 2916.67 | 0.114155 | 1.51564 | 2(Loss) | true |
| Glaze | 1044.05 | 0.279525 | 432.071ms | 4390 | 40 | 5025.64 | 4010 | 0.0830565 | 2.07308 | 3(Loss) | true |
| simdjson (ondemand) | 809.793 | 0.229987 | 558.672ms | 4390 | 30 | 4241.38 | 5170 | 0.129116 | 2.68869 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2455.94 | 0.580736 | 368.217ms | 9378 | 2560 | 1.14494e+06 | 3641.6 | 0.117058 | 0.885202 | 1(Win) | true |
| Jsonifier | 2083.13 | 0.221483 | 449.717ms | 9378 | 30 | 2712.64 | 4293.33 | 0.233463 | 1.04648 | 2(Loss) | true |
| Glaze | 1544.66 | 0.239288 | 623.051ms | 9378 | 30 | 5758.62 | 5790 | 0.579039 | 1.41418 | 3(Loss) | true |
| simdjson (ondemand) | 1426.34 | 0.30208 | 639.16ms | 9378 | 4890 | 1.75438e+06 | 6270.27 | 0.647538 | 1.52946 | 4(Loss) | true |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2635.3 | 0.127156 | 379.621ms | 9378 | 160 | 2979.56 | 3393.75 | 0.742115 | 0.824653 | 1(Win) | true |
| Jsonifier | 2224.77 | 0.128254 | 431.796ms | 9378 | 80 | 2126.58 | 4020 | 0.309981 | 0.975387 | 2(Loss) | true |
| Glaze | 1704.35 | 0.20456 | 575.915ms | 9378 | 40 | 4608.97 | 5247.5 | 0.0158831 | 1.27615 | 3(Loss) | true |
| simdjson (ondemand) | 1547.4 | 0.298636 | 610.839ms | 9378 | 4890 | 1.45683e+06 | 5779.73 | 0.0461105 | 1.40903 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1365.76 | 0.770653 | 329.14ms | 4669 | 1280 | 808027 | 3260.23 | 0.198498 | 1.58838 | 1(Win) | true |
| Jsonifier (two-stage) | 985.384 | 0.152946 | 481.6ms | 4669 | 80 | 3821.2 | 4518.75 | 0.0829187 | 2.2078 | 2(Loss) | true |
| Glaze | 749.725 | 0.372152 | 615.028ms | 4669 | 4890 | 2.38888e+06 | 5939.12 | 0.299159 | 2.90916 | 3(Loss) | true |
| simdjson (ondemand) | 532.849 | 0.534537 | 842.452ms | 4669 | 1280 | 2.55391e+06 | 8356.41 | 0.035514 | 4.0976 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1617.69 | 0.105329 | 304.429ms | 4669 | 320 | 2689.66 | 2752.5 | 0.273224 | 1.33828 | 1(Win) | true |
| Jsonifier (two-stage) | 1065.99 | 0.312955 | 462.003ms | 4669 | 4890 | 835628 | 4177.06 | 0.175863 | 2.03903 | 2(Loss) | true |
| Glaze | 927.164 | 0.229647 | 546.519ms | 4669 | 40 | 4865.38 | 4802.5 | 0.540823 | 2.34014 | 3(Loss) | true |
| simdjson (ondemand) | 604.987 | 0.13587 | 785.406ms | 4669 | 40 | 4000 | 7360 | 0.226963 | 3.60653 | 4(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6926.49 | 0.159057 | 69.8161ms | 4669 | 2560 | 2676.51 | 642.852 | 0.224324 | 0.300569 | 1(Win) | true |
| Glaze | 1755.34 | 2.66289 | 242.965ms | 4669 | 30 | 136885 | 2536.67 | 0.263505 | 1.22797 | 2(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7822.49 | 0.40221 | 61.0541ms | 4669 | 640 | 3354.63 | 569.219 | 0.358127 | 0.263167 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2395.54 | 2.2151 | 219.005ms | 4669 | 80 | 135619 | 1858.75 | 2.97784 | 0.894903 | -(Loss) | false |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1658.89 | 0.204759 | 490.658ms | 7932 | 40 | 3487.18 | 4560 | 0.662252 | 1.31454 | 1(Win) | true |
| Jsonifier (two-stage) | 1502.88 | 0.683931 | 498.785ms | 7932 | 1280 | 1.51688e+06 | 5033.36 | 0.0108662 | 1.44868 | 2(Loss) | true |
| Glaze | 991.097 | 0.135863 | 815.422ms | 7932 | 40 | 4301.28 | 7632.5 | 0.141736 | 2.20101 | 3(Loss) | true |
| simdjson (ondemand) | 933.126 | 0.2127 | 906.664ms | 7932 | 30 | 8919.54 | 8106.67 | 0.246103 | 2.34392 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1812.59 | 0.279848 | 465.007ms | 7932 | 30 | 4091.95 | 4173.33 | 0.397772 | 1.1977 | 1(Win) | true |
| Jsonifier (two-stage) | 1692.77 | 0.16216 | 506.036ms | 7932 | 80 | 4200.95 | 4468.75 | 0.306748 | 1.28664 | 2(Loss) | true |
| Glaze | 1117.36 | 0.120605 | 730.229ms | 7932 | 40 | 2666.67 | 6770 | 0.19656 | 1.95304 | 3(Loss) | true |
| simdjson (ondemand) | 964.561 | 0.22251 | 822.17ms | 7932 | 4890 | 1.48907e+06 | 7842.47 | 0.367556 | 2.26139 | 4(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5200.02 | 0.384527 | 150.109ms | 9249 | 80 | 3403.48 | 1696.25 | 0.221566 | 0.411131 | 1(Win) | true |
| Glaze | 1937.18 | 0.582756 | 474.969ms | 9249 | 4890 | 3.44297e+06 | 4553.29 | 1.12546 | 1.12304 | 2(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6545.85 | 0.6502 | 162.624ms | 9249 | 40 | 3070.51 | 1347.5 | 0.559701 | 0.323965 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1442.2 | 0.410445 | 633.586ms | 9249 | 4890 | 3.08148e+06 | 6116.03 | 4.39964 | 1.5043 | -(Loss) | false |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3065.55 | 0.272654 | 155.706ms | 4669 | 160 | 2509.43 | 1452.5 | 0.343053 | 0.700645 | 1(Win) | true |
| Jsonifier | 2460.06 | 0.552486 | 186.548ms | 4669 | 30 | 3000 | 1810 | 0 | 0.880046 | 2(Loss) | true |
| simdjson (ondemand) | 2417.9 | 0.173093 | 192.873ms | 4669 | 320 | 3251.47 | 1841.56 | 0.0509338 | 0.891776 | 3(Loss) | true |
| Glaze | 1918.49 | 0.113608 | 241.73ms | 4669 | 320 | 2224.82 | 2320.94 | 0.636856 | 1.12558 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3267.86 | 0.647563 | 152.308ms | 4669 | 4890 | 380710 | 1362.58 | 0.501219 | 0.65108 | 1(Win) | true |
| simdjson (ondemand) | 2833.51 | 0.724223 | 161.43ms | 4669 | 2560 | 331576 | 1571.45 | 1.10837 | 0.757187 | 2(Loss) | true |
| Jsonifier | 2654.52 | 0.493351 | 184.464ms | 4669 | 4890 | 334885 | 1677.4 | 0.078105 | 0.804254 | 3(Loss) | true |
| Glaze | 2295.95 | 0.229036 | 208.918ms | 4669 | 160 | 3156.84 | 1939.38 | 0.925926 | 0.932868 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4209.75 | 0.504603 | 201.067ms | 7932 | 4890 | 402034 | 1796.91 | 0.242992 | 0.511663 | 1(Win) | true |
| simdjson (ondemand) | 3527.11 | 0.134624 | 225.214ms | 7932 | 320 | 2667.61 | 2144.69 | 0.823699 | 0.612829 | 2(Loss) | true |
| Jsonifier | 3455.12 | 0.123299 | 228.146ms | 7932 | 320 | 2331.9 | 2189.38 | 0.689853 | 0.626217 | 3(Loss) | true |
| Glaze | 2718 | 0.667676 | 309.535ms | 7932 | 160 | 55248 | 2783.12 | 0.975057 | 0.797509 | 4(Loss) | true |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4727.84 | 0.294161 | 195.958ms | 7932 | 80 | 1772.15 | 1600 | 0 | 0.453145 | 1(Win) | true |
| simdjson (ondemand) | 4249.74 | 0.306408 | 194.454ms | 7932 | 80 | 2379.75 | 1780 | 0 | 0.504885 | 2(Loss) | true |
| Jsonifier | 3747.14 | 0.217529 | 214.648ms | 7932 | 80 | 1542.72 | 2018.75 | 0.9375 | 0.575864 | 3(Loss) | true |
| Glaze | 3082.07 | 0.113623 | 276.308ms | 7932 | 320 | 2488.64 | 2454.38 | 0.0763359 | 0.699555 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 304.195 | 0.22541 | 1493.45ms | 4604 | 4890 | 5.17632e+06 | 14433.9 | 1.66847 | 7.18917 | 1(Win) | true |
| Jsonifier (two-stage) | 279.841 | 0.39975 | 1601.74ms | 4604 | 2560 | 1.00708e+07 | 15690 | 0.885617 | 7.81799 | 2(Loss) | true |
| simdjson (ondemand) | 181.79 | 0.200559 | 2471.31ms | 4604 | 4890 | 1.14743e+07 | 24152.7 | 0.332676 | 12.0418 | 3(Loss) | true |
| Glaze | 153.191 | 0.176513 | 2917.11ms | 4604 | 4890 | 1.25161e+07 | 28661.7 | 0.886506 | 14.2962 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 397.917 | 0.38834 | 1369.86ms | 4604 | 2560 | 4.70056e+06 | 11034.3 | 0.119866 | 5.49336 | 1(Win) | true |
| Jsonifier (two-stage) | 349.278 | 0.348797 | 1536.82ms | 4604 | 2560 | 4.92168e+06 | 12570.8 | 0.6175 | 6.26205 | 2(Loss) | true |
| simdjson (ondemand) | 211.537 | 0.414484 | 2354.12ms | 4604 | 80 | 592112 | 20756.2 | 0.526698 | 10.3466 | 3(Loss) | true |
| Glaze | 174.619 | 0.236033 | 2766.06ms | 4604 | 2560 | 9.01723e+06 | 25144.6 | 0.0209769 | 12.5419 | 4(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1426.67 | 0.248065 | 335.875ms | 4918 | 40 | 2660.26 | 3287.5 | 0.025355 | 1.51717 | 1(Win) | true |
| Glaze | 533.177 | 0.176884 | 858.396ms | 4604 | 40 | 8487.18 | 8235 | 0.426829 | 4.09018 | 2(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1576.2 | 0.101429 | 308.088ms | 4918 | 320 | 2914.97 | 2975.62 | 0.0210084 | 1.37644 | 1(Win) | true |
| Glaze | 570.067 | 0.520456 | 794.914ms | 4604 | 1280 | 2.05683e+06 | 7702.11 | 0.356782 | 3.83207 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1030.37 | 0.719518 | 1729.63ms | 18245 | 640 | 9.44847e+06 | 16886.9 | 0.0907592 | 2.12335 | 1(Win) | true |
| Jsonifier | 863.205 | 0.315175 | 2079.55ms | 18245 | 2560 | 1.03325e+07 | 20157.2 | 0.782788 | 2.53516 | 2(Loss) | true |
| simdjson (ondemand) | 677.958 | 0.187224 | 2612.23ms | 18245 | 4890 | 1.12905e+07 | 25665 | 0.628162 | 3.2293 | 3(Loss) | true |
| Glaze | 535.738 | 0.170538 | 3304.14ms | 18245 | 4890 | 1.50014e+07 | 32478.2 | 2.31494 | 4.08828 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1290.15 | 0.121776 | 1648.75ms | 18245 | 30 | 8091.95 | 13486.7 | 0.295712 | 1.69542 | 1(Win) | true |
| Jsonifier | 1010.88 | 0.305895 | 2019.52ms | 18245 | 2560 | 7.09694e+06 | 17212.5 | 0.673763 | 2.16374 | 2(Loss) | true |
| simdjson (ondemand) | 771.342 | 0.315262 | 2530.6ms | 18245 | 2560 | 1.29473e+07 | 22557.8 | 0.0910025 | 2.83756 | 3(Loss) | true |
| Glaze | 601.306 | 0.18242 | 3185.93ms | 18245 | 4890 | 1.36255e+07 | 28936.7 | 0.166543 | 3.64227 | 4(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3726.38 | 0.282107 | 639.147ms | 24893 | 4890 | 1.57949e+06 | 6370.74 | 0.319139 | 0.584871 | 1(Win) | true |
| Glaze | 1683.75 | 0.250681 | 1411.51ms | 24579 | 4890 | 5.9556e+06 | 13921.5 | 0.474666 | 1.29812 | 2(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4032.24 | 0.435115 | 630.291ms | 24893 | 40 | 26250 | 5887.5 | 0.436866 | 0.541192 | 1(Win) | true |
| Glaze | 1825.51 | 0.390797 | 1321.21ms | 24579 | 1280 | 3.2231e+06 | 12840.5 | 0.401163 | 1.19652 | 2(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4695.17 | 0.201976 | 127.539ms | 4604 | 640 | 2283.23 | 935.156 | 0.083612 | 0.450474 | 1(Win) | true |
| Glaze | 3768.86 | 0.573377 | 120.18ms | 4604 | 80 | 3569.62 | 1165 | 0.214133 | 0.565736 | 2(Loss) | true |
| Jsonifier (two-stage) | 3046.6 | 0.663886 | 148.962ms | 4604 | 4890 | 447647 | 1441.19 | 0.0199637 | 0.704227 | 3(Loss) | true |
| simdjson (ondemand) | 2636.82 | 0.611437 | 173.233ms | 4604 | 640 | 66342.7 | 1665.16 | 0.103325 | 0.816381 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5338.26 | 0.200843 | 90.1392ms | 4604 | 640 | 1746.48 | 822.5 | 0.265252 | 0.386466 | 1(Win) | true |
| Glaze | 4216.14 | 0.318231 | 110.896ms | 4604 | 2560 | 28116.8 | 1041.41 | 0.373692 | 0.497613 | 2(Loss) | true |
| Jsonifier (two-stage) | 3381.2 | 0.496494 | 137.538ms | 4604 | 4890 | 203267 | 1298.57 | 0.121537 | 0.632469 | 3(Loss) | true |
| simdjson (ondemand) | 1522.79 | 0.374917 | 165.705ms | 4604 | 30 | 3505.75 | 2883.33 | 0.345622 | 1.41654 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10481.8 | 0.548023 | 173.736ms | 18245 | 30 | 2482.76 | 1660 | 0.403226 | 0.205664 | 1(Win) | true |
| Glaze | 8046.14 | 0.394873 | 221.698ms | 18245 | 40 | 2916.67 | 2162.5 | 0.0385208 | 0.268649 | 2(Loss) | true |
| Jsonifier (two-stage) | 7053.37 | 0.10832 | 264.429ms | 18245 | 320 | 2284.87 | 2466.88 | 0.10124 | 0.307267 | 3(Loss) | true |
| simdjson (ondemand) | 5956.28 | 0.0990994 | 320.77ms | 18245 | 320 | 2681.82 | 2921.25 | 0.27891 | 0.364198 | 4(Loss) | true |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 8603.11 | 0.232295 | 209.498ms | 18245 | 80 | 1765.82 | 2022.5 | 0.123762 | 0.248875 | 1(Win) | true |
| Jsonifier (two-stage) | 7490.32 | 0.0716322 | 242.556ms | 18245 | 640 | 1772.08 | 2322.97 | 0.26164 | 0.288921 | 2(Loss) | true |
| simdjson (ondemand) | 6292.87 | 0.194081 | 307.871ms | 18245 | 80 | 2303.8 | 2765 | 0.0903342 | 0.344867 | 3(Loss) | true |
| Jsonifier | 4359.48 | 0.315771 | 169.687ms | 18245 | 80 | 12707.3 | 3991.25 | 0.0938673 | 0.496859 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 416.18 | 0.238663 | 287.318ms | 1219 | 30 | 1333.33 | 2793.33 | 0.239234 | 5.17791 | 1(Win) | true |
| Jsonifier (two-stage) | 388.562 | 0.122089 | 314.502ms | 1219 | 160 | 2134.83 | 2991.88 | 0.229262 | 5.58794 | 2(Loss) | true |
| simdjson (ondemand) | 199.405 | 0.289375 | 639.456ms | 1219 | 40 | 11384.6 | 5830 | 0.229226 | 10.9322 | 3(Loss) | true |
| Glaze | 175.256 | 0.220822 | 690.678ms | 1219 | 30 | 6436.78 | 6633.33 | 0.150981 | 12.4597 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 532.659 | 0.398074 | 261.751ms | 1219 | 40 | 3019.23 | 2182.5 | 0.114679 | 4.04578 | 1(Win) | true |
| Jsonifier (two-stage) | 474.086 | 0.535636 | 280.416ms | 1219 | 4890 | 843609 | 2452.15 | 0.287551 | 4.56682 | 2(Loss) | true |
| simdjson (ondemand) | 394.511 | 0.631101 | 337.744ms | 1219 | 2560 | 885374 | 2946.76 | 0.349855 | 5.48519 | 3(Loss) | true |
| Glaze | 288.23 | 0.217035 | 455.075ms | 1219 | 30 | 2298.85 | 4033.33 | 0.165563 | 7.5009 | 4(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 933.892 | 0.656567 | 143.081ms | 1251 | 40 | 2814.1 | 1277.5 | 0.327225 | 2.26823 | 1(Win) | true |
| Glaze | 534.564 | 0.512066 | 214.109ms | 1181 | 4890 | 569195 | 2106.93 | 0.195266 | 4.04032 | 2(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1098.95 | 0.243591 | 115.336ms | 1251 | 320 | 2237.85 | 1085.62 | 0.34662 | 1.93309 | 1(Win) | true |
| Glaze | 574.637 | 0.541923 | 202.249ms | 1181 | 40 | 4512.82 | 1960 | 0.512821 | 3.73315 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 668.696 | 0.117034 | 324.578ms | 2157 | 160 | 2073.9 | 3076.25 | 0.485241 | 3.25218 | 1(Win) | true |
| Jsonifier | 562.811 | 0.25826 | 375.036ms | 2157 | 40 | 3564.1 | 3655 | 0.318182 | 3.88424 | 2(Loss) | true |
| simdjson (ondemand) | 336.979 | 0.774799 | 625.426ms | 2157 | 1280 | 2.8634e+06 | 6104.45 | 0.690137 | 6.47257 | 3(Loss) | true |
| Glaze | 290.63 | 0.335798 | 726.799ms | 2157 | 4890 | 2.76237e+06 | 7077.98 | 0.231712 | 7.51087 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 812.898 | 0.509536 | 290.149ms | 2157 | 2560 | 425616 | 2530.55 | 0.0216156 | 2.66312 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 679.549 | 0.549242 | 343.663ms | 2157 | 4890 | 1.35175e+06 | 3027.12 | 0.198094 | 3.18507 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 678.157 | 0.288586 | 343.597ms | 2157 | 30 | 2298.85 | 3033.33 | 0.220264 | 3.19969 | 2(Tie) | true |
| Glaze | 466.368 | 0.329099 | 507.262ms | 2157 | 4890 | 1.0304e+06 | 4410.84 | 0.0756934 | 4.66877 | 4(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1341.81 | 0.280062 | 156.415ms | 2566 | 80 | 2087.03 | 1823.75 | 0.899032 | 1.6045 | 1(Win) | true |
| Glaze | 874.705 | 0.32026 | 284.143ms | 2507 | 30 | 2298.85 | 2733.33 | 0 | 2.47443 | 2(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1743.8 | 0.869949 | 145.94ms | 2566 | 30 | 4471.26 | 1403.33 | 0.238095 | 1.22328 | 1(Win) | true |
| Glaze | 1051.8 | 0.245837 | 239.5ms | 2507 | 160 | 4996.46 | 2273.12 | 1.43631 | 2.04781 | 2(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1705.68 | 0.331539 | 72.1643ms | 1219 | 320 | 1633.91 | 681.562 | 0.506912 | 1.19164 | 1(Win) | true |
| Jsonifier (two-stage) | 1616.73 | 0.222565 | 77.0453ms | 1219 | 640 | 1639.18 | 719.062 | 0.34647 | 1.30379 | 2(Loss) | true |
| simdjson (ondemand) | 857.164 | 1.15286 | 138.13ms | 1219 | 1280 | 312924 | 1356.25 | 0.0691722 | 2.49682 | 3(Loss) | true |
| Glaze | 809.068 | 0.299913 | 159.11ms | 1219 | 160 | 2971.31 | 1436.88 | 0.734024 | 2.65172 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1987.96 | 0.623361 | 63.0407ms | 1219 | 4890 | 64980.2 | 584.785 | 0.415732 | 1.03975 | 1(Win) | true |
| Jsonifier (two-stage) | 1895.35 | 0.15614 | 67.4519ms | 1219 | 1280 | 1174.01 | 613.359 | 0.0381971 | 1.09631 | 2(Loss) | true |
| simdjson (ondemand) | 1779.95 | 0.717352 | 66.7563ms | 1219 | 160 | 3512.19 | 653.125 | 0.0956023 | 1.15914 | 3(Loss) | true |
| Glaze DID NOT CONVERGE | 1491.16 | 0.672152 | 82.3105ms | 1219 | 4890 | 134276 | 779.611 | 2.80484 | 1.37506 | -(Loss) | false |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2563.33 | 0.311526 | 83.5087ms | 2157 | 80 | 500 | 802.5 | 0.3125 | 0.817617 | 1(Win) | true |
| Jsonifier | 2217.87 | 0.191932 | 99.7702ms | 2157 | 640 | 2028.17 | 927.5 | 0.576076 | 0.954152 | 2(Loss) | true |
| simdjson (ondemand) | 1442.3 | 0.368816 | 147.027ms | 2157 | 80 | 2213.61 | 1426.25 | 0.0875657 | 1.4845 | 3(Loss) | true |
| Glaze | 1329.29 | 0.397799 | 161.752ms | 2157 | 80 | 3031.65 | 1547.5 | 0.16129 | 1.62775 | 4(Loss) | true |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2938.68 | 0 | 75.1957ms | 2157 | 80 | 0 | 700 | 0.719424 | 0.709145 | 1(Win) | true |
| simdjson (ondemand) | 2645.76 | 0.569628 | 81.7534ms | 2157 | 160 | 3138.36 | 777.5 | 0.974026 | 0.782893 | 2(Loss) | true |
| Jsonifier STATISTICAL TIE | 2478.4 | 1.1768 | 88.7126ms | 2157 | 30 | 2862.07 | 830 | 0.4 | 0.858971 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 2418.31 | 0.3412 | 103.363ms | 2157 | 320 | 2695.53 | 850.625 | 0.442804 | 0.865371 | 3(Tie) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 964.983 | 0.714138 | 369.019ms | 3450 | 2560 | 1.51776e+06 | 3409.57 | 0.122737 | 2.24827 | 1(Win) | true |
| Jsonifier (two-stage) | 826.418 | 0.190065 | 422.684ms | 3450 | 80 | 4580.7 | 3981.25 | 0.15674 | 2.62652 | 2(Loss) | true |
| Glaze | 665.116 | 0.35783 | 523.129ms | 3450 | 4890 | 1.53216e+06 | 4946.77 | 0.190509 | 3.274 | 3(Loss) | true |
| simdjson (ondemand) | 598.234 | 0.364716 | 566.195ms | 3450 | 4890 | 1.9675e+06 | 5499.82 | 0.0200959 | 3.64467 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1290.27 | 0.287634 | 328.799ms | 3450 | 80 | 4303.8 | 2550 | 0.0981354 | 1.67914 | 1(Win) | true |
| Jsonifier (two-stage) | 1000.58 | 0.880594 | 412.005ms | 3450 | 640 | 536623 | 3288.28 | 0.156561 | 2.16955 | 2(Loss) | true |
| Glaze | 893.463 | 0.255177 | 469.278ms | 3450 | 40 | 3532.05 | 3682.5 | 0.249546 | 2.43642 | 3(Loss) | true |
| simdjson (ondemand) | 707.565 | 0.224724 | 572.871ms | 3450 | 30 | 3275.86 | 4650 | 0.287563 | 3.08064 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5506.57 | 1.11911 | 50.9362ms | 3450 | 40 | 1788.46 | 597.5 | 0.139665 | 0.378087 | 1(Win) | true |
| Glaze | 2233.15 | 0.97266 | 145.551ms | 3450 | 30 | 6160.92 | 1473.33 | 0.454545 | 0.951053 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8686.04 | 0.238758 | 42.8961ms | 3450 | 2560 | 2093.88 | 378.789 | 1.32706 | 0.229933 | 1(Win) | true |
| Glaze | 3516.33 | 0.705943 | 98.2659ms | 3450 | 4890 | 213357 | 935.685 | 0.0732697 | 0.596468 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1038.69 | 0.622809 | 417.448ms | 4321 | 1280 | 781482 | 3967.34 | 0.189401 | 2.0938 | 1(Win) | true |
| Jsonifier (two-stage) | 974.959 | 0.375088 | 443.375ms | 4321 | 30 | 7540.23 | 4226.67 | 0.395883 | 2.23387 | 2(Loss) | true |
| Glaze | 785.293 | 0.200485 | 562.309ms | 4321 | 80 | 8854.43 | 5247.5 | 0.379687 | 2.77384 | 3(Loss) | true |
| simdjson (ondemand) | 748.603 | 1.06172 | 576.245ms | 4321 | 640 | 2.18608e+06 | 5504.69 | 1.20029 | 2.91238 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1307.42 | 0.166359 | 393.256ms | 4321 | 160 | 4398.98 | 3151.88 | 0.0992457 | 1.65873 | 1(Win) | true |
| Jsonifier (two-stage) | 1224.01 | 0.29646 | 415.915ms | 4321 | 30 | 2988.51 | 3366.67 | 0.198413 | 1.77829 | 2(Loss) | true |
| Glaze | 965.091 | 0.577235 | 492.732ms | 4321 | 2560 | 1.55517e+06 | 4269.88 | 0.2081 | 2.2527 | 3(Loss) | true |
| simdjson (ondemand) | 875.375 | 0.192233 | 583.059ms | 4321 | 40 | 3275.64 | 4707.5 | 0.23066 | 2.48736 | 4(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5054.41 | 1.51186 | 90.8544ms | 4654 | 1280 | 225604 | 878.125 | 1.45537 | 0.416566 | 1(Win) | true |
| Glaze | 2787.32 | 0.46652 | 167.886ms | 4654 | 4890 | 269854 | 1592.35 | 0.419669 | 0.77069 | 2(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6908.02 | 0.989609 | 69.9772ms | 4654 | 80 | 3234.18 | 642.5 | 0.390625 | 0.302154 | 1(Win) | true |
| Glaze | 3479.39 | 0.432665 | 154.708ms | 4654 | 160 | 4873.82 | 1275.62 | 0.344149 | 0.610657 | 2(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3099.37 | 0.256563 | 112.321ms | 3450 | 320 | 2373.73 | 1061.56 | 0.622038 | 0.68917 | 1(Win) | true |
| simdjson (ondemand) | 2333.46 | 0.445543 | 149.38ms | 3450 | 160 | 6314.47 | 1410 | 0 | 0.915362 | 2(Loss) | true |
| Jsonifier | 2102.35 | 0.272889 | 163.248ms | 3450 | 160 | 2918.24 | 1565 | 0.0798085 | 1.02191 | 3(Loss) | true |
| Glaze | 1626.12 | 0.774535 | 210.218ms | 3450 | 30 | 7367.82 | 2023.33 | 1.16667 | 1.32077 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3765.58 | 0.412047 | 119.258ms | 3450 | 160 | 2073.9 | 873.75 | 1.27119 | 0.561551 | 1(Win) | true |
| simdjson (ondemand) | 2861.63 | 0.773672 | 139.761ms | 3450 | 4890 | 386931 | 1149.75 | 0.0145465 | 0.743694 | 2(Loss) | true |
| Jsonifier | 2314.99 | 0.323833 | 160.843ms | 3450 | 80 | 1694.62 | 1421.25 | 0.0880282 | 0.919493 | 3(Loss) | true |
| Glaze | 1929.72 | 0.293255 | 193.201ms | 3450 | 40 | 1000 | 1705 | 0.486381 | 1.11078 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3527.73 | 0.342596 | 121.93ms | 4321 | 160 | 2562.5 | 1168.12 | 0.483871 | 0.602832 | 1(Win) | true |
| simdjson (ondemand) | 2733.55 | 0.687878 | 153.919ms | 4321 | 40 | 4301.28 | 1507.5 | 0.604396 | 0.778095 | 2(Loss) | true |
| Jsonifier | 2369.99 | 0.813145 | 178.27ms | 4321 | 1280 | 255870 | 1738.75 | 0.384925 | 0.907701 | 3(Loss) | true |
| Glaze | 1865.68 | 0.281241 | 245.365ms | 4321 | 80 | 3087.03 | 2208.75 | 0.506757 | 1.1599 | 4(Loss) | true |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4162.45 | 0.742428 | 115.248ms | 4321 | 30 | 1620.69 | 990 | 0.668896 | 0.510545 | 1(Win) | true |
| simdjson (ondemand) | 3396.29 | 0.520255 | 147.661ms | 4321 | 30 | 1195.4 | 1213.33 | 0 | 0.62521 | 2(Loss) | true |
| Jsonifier | 2630.76 | 0.39631 | 171.411ms | 4321 | 4890 | 188445 | 1566.4 | 0.216834 | 0.812075 | 3(Loss) | true |
| Glaze | 2085.36 | 0.419692 | 211.815ms | 4321 | 4890 | 336339 | 1976.07 | 0.553412 | 1.02837 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1130.03 | 0.153773 | 246.493ms | 2889 | 320 | 4498.04 | 2438.12 | 0.788403 | 1.91126 | 1(Win) | true |
| simdjson (ondemand) | 1004.31 | 0.451828 | 325.493ms | 2889 | 30 | 4609.2 | 2743.33 | 0 | 2.15565 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 909.719 | 0.396995 | 330.219ms | 2889 | 4890 | 706902 | 3028.59 | 0.0427032 | 2.38532 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 905.56 | 0.330515 | 316.587ms | 2889 | 40 | 4044.87 | 3042.5 | 0.0273823 | 2.39207 | 3(Tie) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1465.51 | 0.592645 | 229.145ms | 2889 | 30 | 3724.14 | 1880 | 0 | 1.46394 | 1(Win) | true |
| Glaze | 1091.46 | 0.660264 | 301.158ms | 2889 | 2560 | 711141 | 2524.3 | 0.34236 | 1.98319 | 2(Loss) | true |
| Jsonifier (two-stage) | 1072.85 | 0.353583 | 293.707ms | 2889 | 4890 | 403188 | 2568.08 | 0.22039 | 2.01791 | 3(Loss) | true |
| simdjson (ondemand) | 970.342 | 0.1048 | 313.106ms | 2889 | 320 | 2833.46 | 2839.38 | 0.0659921 | 2.22697 | 4(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5776.94 | 0.233688 | 53.6933ms | 2963 | 1280 | 1672.44 | 489.141 | 0.368708 | 0.354445 | 1(Win) | true |
| Glaze | 2267.39 | 0.604655 | 110.833ms | 2963 | 80 | 4542.72 | 1246.25 | 0.301811 | 0.933058 | 2(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6871.09 | 1.29724 | 44.5647ms | 2963 | 80 | 2276.9 | 411.25 | 0.30303 | 0.294322 | 1(Win) | true |
| Glaze | 3147.57 | 0.751825 | 99.6735ms | 2963 | 4890 | 222769 | 897.751 | 0.573597 | 0.668388 | 2(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1165.37 | 0.103187 | 337.994ms | 3808 | 320 | 3308.78 | 3116.25 | 0.0801603 | 1.85625 | 1(Win) | true |
| Jsonifier (two-stage) | 1123.52 | 0.614591 | 326.787ms | 3808 | 2560 | 1.01029e+06 | 3232.34 | 0.0774031 | 1.93014 | 2(Loss) | true |
| simdjson (ondemand) | 1080.03 | 1.07108 | 360.185ms | 3808 | 640 | 830141 | 3362.5 | 0.796253 | 2.00818 | 3(Loss) | true |
| Glaze | 1042.56 | 0.339493 | 358.856ms | 3808 | 30 | 4195.4 | 3483.33 | 1.69332 | 2.0684 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1394.98 | 0.389965 | 301.784ms | 3808 | 30 | 3091.95 | 2603.33 | 0.128205 | 1.54515 | 1(Win) | true |
| Jsonifier (two-stage) | 1362.7 | 0.259387 | 344.447ms | 3808 | 80 | 3822.78 | 2665 | 0.28222 | 1.58531 | 2(Loss) | true |
| simdjson (ondemand) | 1227.93 | 0.293761 | 342.002ms | 3808 | 40 | 3019.23 | 2957.5 | 0.19685 | 1.75482 | 3(Loss) | true |
| Glaze | 1214.07 | 0.189876 | 347.793ms | 3808 | 80 | 2580.7 | 2991.25 | 0.951987 | 1.78089 | 4(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3994.69 | 0.175568 | 108.444ms | 4300 | 640 | 2078.93 | 1026.56 | 0.489446 | 0.532047 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 1913.75 | 1.27282 | 231.404ms | 4300 | 1280 | 952161 | 2142.81 | 3.46284 | 1.128 | -(Loss) | false |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4487.88 | 0.328883 | 97.6768ms | 4300 | 160 | 1444.97 | 913.75 | 0 | 0.47214 | 1(Win) | true |
| Glaze | 1936.62 | 1.85033 | 191.867ms | 4300 | 640 | 982479 | 2117.5 | 0.206186 | 1.10991 | 2(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3853.38 | 0.799681 | 96.5296ms | 2889 | 40 | 1307.69 | 715 | 0.233645 | 0.546677 | 1(Win) | true |
| Jsonifier | 2189.15 | 0.836229 | 128.86ms | 2889 | 2560 | 283553 | 1258.55 | 0.527941 | 0.976172 | 2(Loss) | true |
| simdjson (ondemand) | 1752.09 | 0.221462 | 101.28ms | 2889 | 320 | 3880.88 | 1572.5 | 0.559552 | 1.21573 | 3(Loss) | true |
| Glaze | 1679.34 | 0.271819 | 164.045ms | 2889 | 160 | 3182 | 1640.62 | 1.19507 | 1.27927 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4102.62 | 0.271789 | 74.8566ms | 2889 | 640 | 2132.14 | 671.562 | 0.373657 | 0.508698 | 1(Win) | true |
| simdjson (ondemand) | 3715.35 | 0.372095 | 80.7613ms | 2889 | 320 | 2436.42 | 741.562 | 1.45349 | 0.561607 | 2(Loss) | true |
| Jsonifier | 2352.05 | 0.516906 | 120.789ms | 2889 | 4890 | 179282 | 1171.39 | 0.0787585 | 0.897972 | 3(Loss) | true |
| Glaze | 1783.28 | 0.362281 | 160.605ms | 2889 | 80 | 2506.33 | 1545 | 0.161551 | 1.18098 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4391.95 | 0.212088 | 95.5682ms | 3808 | 640 | 1968.31 | 826.875 | 0.0755287 | 0.479929 | 1(Win) | true |
| simdjson (ondemand) | 3904.94 | 0.700206 | 108.741ms | 3808 | 80 | 3392.41 | 930 | 0 | 0.542096 | 2(Loss) | true |
| Jsonifier | 2961.54 | 0.428969 | 142.537ms | 3808 | 80 | 2213.61 | 1226.25 | 0.101833 | 0.722387 | 3(Loss) | true |
| Glaze | 2011.96 | 0.277008 | 186.214ms | 3808 | 40 | 1000 | 1805 | 0.277778 | 1.07277 | 4(Loss) | true |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4895.15 | 0.372334 | 82.0174ms | 3808 | 320 | 2441.61 | 741.875 | 0.252101 | 0.428484 | 1(Win) | true |
| simdjson (ondemand) | 4435.53 | 0.266911 | 91.3187ms | 3808 | 320 | 1528.21 | 818.75 | 0.455927 | 0.475599 | 2(Loss) | true |
| Jsonifier | 2793.53 | 0.477057 | 140.836ms | 3808 | 40 | 1538.46 | 1300 | 0 | 0.760228 | 3(Loss) | true |
| Glaze | 2093.14 | 0.440209 | 201.481ms | 3808 | 40 | 2333.33 | 1735 | 0.0961538 | 1.0119 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 963.079 | 0.138679 | 475.08ms | 4557 | 80 | 3132.91 | 4512.5 | 0.0554324 | 2.25715 | 1(Win) | true |
| Glaze | 921.472 | 0.522333 | 482.037ms | 4557 | 1280 | 776780 | 4716.25 | 0.0961698 | 2.36282 | 2(Loss) | true |
| Jsonifier (two-stage) | 829.172 | 0.390734 | 548.685ms | 4557 | 4890 | 2.05088e+06 | 5241.25 | 0.255031 | 2.62756 | 3(Loss) | true |
| simdjson (ondemand) | 758.115 | 0.295537 | 636.152ms | 4557 | 40 | 11480.8 | 5732.5 | 0.0726322 | 2.87689 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1340.03 | 0.127127 | 431.714ms | 4557 | 160 | 2719.73 | 3243.12 | 0.0964506 | 1.61758 | 1(Win) | true |
| Glaze | 1209.43 | 0.398809 | 449.139ms | 4557 | 30 | 6160.92 | 3593.33 | 0.0928505 | 1.79248 | 2(Loss) | true |
| Jsonifier (two-stage) | 1054.27 | 0.413988 | 495.817ms | 4557 | 4890 | 1.42408e+06 | 4122.17 | 0.451396 | 2.06104 | 3(Loss) | true |
| simdjson (ondemand) | 897.912 | 0.140439 | 571.377ms | 4557 | 80 | 3696.2 | 4840 | 0.30896 | 2.42719 | 4(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6932.23 | 0.449466 | 72.5726ms | 4743 | 320 | 2752.35 | 652.5 | 0.772201 | 0.30053 | 1(Win) | true |
| Glaze | 3090.86 | 0.226566 | 151.95ms | 4743 | 320 | 3517.93 | 1463.44 | 0.0641026 | 0.691916 | 2(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10114.9 | 0.625024 | 49.7356ms | 4743 | 320 | 2499.9 | 447.188 | 1.44628 | 0.200493 | 1(Win) | true |
| Glaze | 4306.12 | 0.752799 | 113.134ms | 4743 | 2560 | 160078 | 1050.43 | 1.2812 | 0.492178 | 2(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1010.53 | 0.0850471 | 540.832ms | 5312 | 160 | 2908.41 | 5013.12 | 0.384998 | 2.15492 | 1(Win) | true |
| Glaze | 984.151 | 0.19659 | 542.923ms | 5312 | 40 | 4096.15 | 5147.5 | 0.145914 | 2.21842 | 2(Loss) | true |
| Jsonifier (two-stage) | 939.873 | 0.173228 | 573.513ms | 5312 | 40 | 3487.18 | 5390 | 0.0618047 | 2.32422 | 3(Loss) | true |
| simdjson (ondemand) | 821.056 | 0.292313 | 629.224ms | 5312 | 30 | 9758.62 | 6170 | 0.107933 | 2.65924 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1264.37 | 0.204952 | 485.294ms | 5312 | 30 | 2022.99 | 4006.67 | 0.248963 | 1.72369 | 1(Win) | true |
| Jsonifier | 1250.18 | 0.322715 | 498.569ms | 5312 | 4890 | 836212 | 4052.15 | 0.560281 | 1.73682 | 2(Loss) | true |
| Jsonifier (two-stage) | 1157.23 | 0.336361 | 519.635ms | 5312 | 4890 | 1.06022e+06 | 4377.61 | 0.380685 | 1.87997 | 3(Loss) | true |
| simdjson (ondemand) | 954.785 | 0.392683 | 608.094ms | 5312 | 2560 | 1.11129e+06 | 5305.82 | 0.0581276 | 2.28108 | 4(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5610.83 | 0.273014 | 106.548ms | 5865 | 160 | 1185.14 | 996.875 | 0.3125 | 0.378544 | 1(Win) | true |
| Glaze DID NOT CONVERGE | 2897.73 | 0.762282 | 201.455ms | 5865 | 2560 | 554232 | 1930.23 | 2.61716 | 0.742161 | -(Loss) | false |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7622.98 | 0.954396 | 77.5927ms | 5865 | 4890 | 239802 | 733.742 | 0.107404 | 0.274776 | 1(Win) | true |
| Glaze | 3530.15 | 0.726984 | 156.253ms | 5865 | 4890 | 648796 | 1584.44 | 0.511964 | 0.606878 | 2(Loss) | true |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4423.3 | 0.238817 | 105.045ms | 4557 | 320 | 1761.76 | 982.5 | 0.380228 | 0.480684 | 1(Win) | true |
| simdjson (ondemand) | 3641.81 | 1.05795 | 123.558ms | 4557 | 30 | 4781.61 | 1193.33 | 0 | 0.586395 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 3098.68 | 0.698583 | 160.51ms | 4557 | 40 | 3839.74 | 1402.5 | 0.296209 | 0.687975 | 3(Tie) | true |
| Jsonifier STATISTICAL TIE | 3090.41 | 0.462097 | 146.632ms | 4557 | 80 | 3378.16 | 1406.25 | 0.442478 | 0.692879 | 3(Tie) | true |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5251.84 | 0.607091 | 95.0353ms | 4557 | 80 | 2018.99 | 827.5 | 0 | 0.40226 | 1(Win) | true |
| simdjson (ondemand) | 4302.87 | 0.593213 | 113.243ms | 4557 | 40 | 1435.9 | 1010 | 0.328947 | 0.494053 | 2(Loss) | true |
| Glaze | 3515.38 | 0.437496 | 137.548ms | 4557 | 80 | 2340.19 | 1236.25 | 0.10101 | 0.601783 | 3(Loss) | true |
| Jsonifier | 3413.01 | 0.644902 | 151.184ms | 4557 | 30 | 2022.99 | 1273.33 | 0 | 0.623539 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4409.94 | 0.579293 | 120.591ms | 5312 | 80 | 3542.72 | 1148.75 | 0.108932 | 0.483429 | 1(Win) | true |
| simdjson (ondemand) | 4257.07 | 0.840336 | 143.518ms | 5312 | 40 | 4000 | 1190 | 0.27933 | 0.501233 | 2(Loss) | true |
| Jsonifier | 3242.75 | 0.666347 | 158.838ms | 5312 | 4890 | 529907 | 1562.23 | 0.603887 | 0.662112 | 3(Loss) | true |
| Glaze | 3019.92 | 0.28007 | 174.924ms | 5312 | 80 | 1765.82 | 1677.5 | 0.445104 | 0.712222 | 4(Loss) | true |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5068.92 | 0.560922 | 110.306ms | 5312 | 4890 | 153673 | 999.407 | 0.265776 | 0.417258 | 1(Win) | true |
| simdjson (ondemand) | 4739.03 | 0.537956 | 119.633ms | 5312 | 4890 | 161711 | 1068.98 | 1.24563 | 0.447958 | 2(Loss) | true |
| Jsonifier | 3761.82 | 0.687929 | 164.83ms | 5312 | 30 | 2574.71 | 1346.67 | 0.492611 | 0.570005 | 3(Loss) | true |
| Glaze | 3347.52 | 0.523802 | 164.911ms | 5312 | 30 | 1885.06 | 1513.33 | 0.442478 | 0.639947 | 4(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9651.92 | 1.1747 | 4814.71ms | 466906 | 4890 | 1.43613e+09 | 46133.4 | 0.00185868 | 0.226979 | 1(Win) | true |
| simdjson (ondemand) | 8832.77 | 1.44076 | 5169.95ms | 466906 | 2560 | 1.35049e+09 | 50411.9 | 0.145 | 0.24806 | 2(Loss) | true |
| Glaze | 997.963 | 0.76395 | 5690.69ms | 466906 | 320 | 3.718e+09 | 446185 | 1.64883 | 2.19743 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13285.8 | 0.119243 | 3451.96ms | 466906 | 4890 | 7.81007e+06 | 33515.2 | 0.283588 | 0.164676 | 1(Win) | true |
| simdjson (ondemand) | 11772.5 | 0.210777 | 3851.36ms | 466906 | 1280 | 8.13536e+06 | 37823.4 | 0.404234 | 0.186013 | 2(Loss) | true |
| Glaze | 1059.41 | 0.222316 | 5478.37ms | 466906 | 320 | 2.79395e+08 | 420304 | 0.031014 | 2.07 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Glaze | 1488.91 | 0.702699 | 5722.46ms | 699405 | 640 | 6.3422e+09 | 447982 | 0.591885 | 1.47269 | 1(Win) | true |
| Jsonifier | 1333.04 | 0.351276 | 6513.44ms | 699405 | 160 | 4.94295e+08 | 500363 | 0.265724 | 1.64467 | 2(Loss) | true |
| simdjson (ondemand) | 760.323 | 1.92351 | 6018.83ms | 767297 | 80 | 2.74164e+10 | 962421 | 2.40267 | 2.88254 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2501.57 | 0.312018 | 6867.07ms | 699405 | 320 | 2.21483e+08 | 266634 | 0.153418 | 0.876539 | 1(Win) | true |
| Glaze | 1590.82 | 0.198789 | 5425.6ms | 699405 | 320 | 2.22306e+08 | 419285 | 0.295794 | 1.37848 | 2(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 742.632 | 1.05092 | 5995.54ms | 767297 | 320 | 3.43138e+10 | 985349 | 4.74776 | 2.9512 | -(Loss) | false |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3265.51 | 0.148607 | 9872.9ms | 631514 | 1280 | 9.61505e+07 | 184430 | 0.217301 | 0.671368 | 1(Win) | true |
| Glaze | 1404.79 | 0.41312 | 5450.04ms | 631514 | 80 | 2.5095e+08 | 428719 | 0.458982 | 1.56113 | 2(Loss) | true |
