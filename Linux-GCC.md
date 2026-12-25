# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, AMD)
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-1024-azure using the GCC 16.2.0 compiler).  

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
| Jsonifier | 3194.5 | 0.907394 | 31.1218ms | 905 | 40 | 240.404 | 270.175 | 0.287676 | 0.693066 | 1(Win) | true |
| simdjson (reflection) | 1639.58 | 0.105932 | 57.4244ms | 905 | 80 | 24.8759 | 526.4 | 0.0237406 | 1.4317 | 2(Loss) | true |
| Glaze | 684.369 | 0.0310448 | 131.254ms | 905 | 80 | 12.2627 | 1261.12 | 0.00198232 | 3.37022 | 3(Loss) | true |
| simdjson (ondemand) | 565.716 | 0.0567853 | 169.825ms | 905 | 30 | 22.5161 | 1525.63 | 0.0459036 | 4.29882 | 4(Loss) | true |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2522.55 | 0.0319732 | 37.5172ms | 905 | 1280 | 15.3179 | 342.144 | 0.0570524 | 0.9035 | 1(Win) | true |
| simdjson (reflection) | 243.894 | 0.174614 | 359.699ms | 905 | 2560 | 97744.4 | 3538.73 | 0.323368 | 10.0721 | 2(Loss) | true |
| Glaze | 229.282 | 0.0790175 | 382.053ms | 905 | 160 | 1415.55 | 3764.26 | 0.0190977 | 10.7195 | 3(Loss) | true |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6584.94 | 0.0448764 | 20.9997ms | 905 | 2560 | 8.85665 | 131.068 | 0.0685005 | 0.298469 | 1(Win) | true |
| simdjson (reflection) | 2461.36 | 0.109292 | 44.1415ms | 905 | 80 | 11.7494 | 350.65 | 0.0997151 | 0.927555 | 2(Loss) | true |
| Glaze | 1838.68 | 0.115026 | 55.572ms | 905 | 160 | 46.644 | 469.4 | 0.0159804 | 1.26639 | 3(Loss) | true |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1528.03 | 0.267749 | 115.778ms | 1811 | 4890 | 44785.5 | 1130.28 | 0.0429117 | 1.58145 | 1(Win) | true |
| Glaze | 1202.61 | 0.10375 | 146.603ms | 1811 | 30 | 66.6023 | 1436.13 | 0.0208938 | 2.02089 | 2(Loss) | true |
| simdjson (ondemand) | 384.827 | 0.322245 | 571.795ms | 1811 | 40 | 8366.41 | 4488 | 0.132379 | 6.39551 | 3(Loss) | true |
| simdjson (reflection) | 358.53 | 0.2083 | 490.026ms | 1811 | 80 | 8054.84 | 4817.19 | 0.202767 | 6.86748 | 4(Loss) | true |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 445.065 | 0.331865 | 463.578ms | 1997 | 640 | 129066 | 4279.12 | 0.00872772 | 5.52804 | 1(Win) | true |
| simdjson (reflection) | 334.168 | 0.0469643 | 579.583ms | 1997 | 30 | 214.924 | 5699.2 | 0.104 | 7.37675 | 2(Loss) | true |
| Glaze | 297.073 | 0.0644506 | 589.059ms | 1798 | 30 | 415.172 | 5772 | 0.00577534 | 8.29448 | 3(Loss) | true |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1120.93 | 0.0538731 | 175.631ms | 1997 | 40 | 33.5122 | 1699.03 | 0.00539554 | 2.17519 | 1(Win) | true |
| simdjson (reflection) | 730.295 | 0.0683507 | 269.967ms | 1997 | 30 | 95.3161 | 2607.83 | 0.0396085 | 3.3568 | 2(Loss) | true |
| Glaze | 540.426 | 0.0385907 | 327.804ms | 1798 | 160 | 239.879 | 3172.88 | 0.039184 | 4.54271 | 3(Loss) | true |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2345.49 | 0.0505527 | 55.7202ms | 1313 | 320 | 23.3079 | 533.866 | 0.0368909 | 1.00227 | 1(Win) | true |
| simdjson (reflection) | 1164.98 | 0.0711005 | 110.134ms | 1313 | 40 | 23.3615 | 1074.85 | 0.0511961 | 2.0707 | 2(Loss) | true |
| Glaze | 1075.74 | 0.0560999 | 121.666ms | 1313 | 80 | 34.1138 | 1164.01 | 0.0633183 | 2.24417 | 3(Loss) | true |
| simdjson (ondemand) | 359.979 | 0.0314841 | 354.266ms | 1313 | 30 | 35.9816 | 3478.47 | 0.160289 | 6.82564 | 4(Loss) | true |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1681.05 | 0.418683 | 78.6939ms | 1313 | 80 | 778.085 | 744.875 | 0 | 1.42316 | 1(Win) | true |
| simdjson (reflection) | 357.88 | 0.0891114 | 355.987ms | 1313 | 30 | 291.637 | 3498.87 | 0.169867 | 6.86332 | 2(Loss) | true |
| Glaze | 328.543 | 0.0500703 | 396.81ms | 1313 | 30 | 109.252 | 3811.3 | 0.228619 | 7.48375 | 3(Loss) | true |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3610 | 0.0553827 | 43.2082ms | 1313 | 640 | 23.618 | 346.863 | 0.0712244 | 0.634659 | 1(Win) | true |
| simdjson (reflection) | 2508.79 | 0.0533088 | 59.5014ms | 1313 | 320 | 22.6543 | 499.116 | 0.115696 | 0.936748 | 2(Loss) | true |
| Glaze | 738.31 | 0.0521278 | 179.385ms | 1313 | 30 | 23.4483 | 1696 | 0.0196502 | 3.26458 | 3(Loss) | true |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1792.84 | 0.0719075 | 226.615ms | 4215 | 160 | 415.889 | 2242.1 | 0.0100342 | 1.36391 | 1(Win) | true |
| Glaze | 1228.99 | 0.149167 | 343.14ms | 4215 | 80 | 1904.3 | 3270.78 | 0.125958 | 1.99854 | 2(Loss) | true |
| simdjson (reflection) | 1125.01 | 0.0796125 | 357.806ms | 4215 | 30 | 242.754 | 3573.07 | 0.00652991 | 2.18422 | 3(Loss) | true |
| simdjson (ondemand) | 768.832 | 0.31289 | 531.416ms | 4215 | 640 | 171276 | 5228.37 | 0.106665 | 3.20391 | 4(Loss) | true |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3092.34 | 0.0927494 | 133.537ms | 4215 | 40 | 58.1436 | 1299.9 | 0.0307621 | 0.78414 | 1(Win) | true |
| Glaze | 1618.92 | 0.0467884 | 253.349ms | 4215 | 160 | 215.942 | 2482.97 | 0.0757088 | 1.51229 | 2(Loss) | true |
| simdjson (reflection) | 1406.9 | 0.045379 | 295.633ms | 4215 | 160 | 268.967 | 2857.16 | 0.0525272 | 1.74353 | 3(Loss) | true |
| simdjson (ondemand) | 886.968 | 0.3476 | 482.215ms | 4215 | 640 | 158825 | 4532 | 0.387155 | 2.77453 | 4(Loss) | true |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3335.43 | 0.0436925 | 123.192ms | 4215 | 160 | 44.3634 | 1205.16 | 0.105683 | 0.725657 | 1(Win) | true |
| simdjson (reflection) | 1378.83 | 0.18712 | 294.109ms | 4215 | 2560 | 76181.8 | 2915.31 | 0.232248 | 1.77893 | 2(Loss) | true |
| Glaze | 1048.38 | 0.0652854 | 390.744ms | 4215 | 160 | 1002.56 | 3834.24 | 0.16736 | 2.34492 | 3(Loss) | true |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7649.36 | 0.171021 | 60.5569ms | 4215 | 40 | 32.3077 | 525.5 | 0.196252 | 0.307764 | 1(Win) | true |
| simdjson (reflection) | 4445.87 | 0.0893934 | 95.809ms | 4215 | 40 | 26.1308 | 904.15 | 0.130707 | 0.539881 | 2(Loss) | true |
| Glaze | 3842.69 | 0.0512472 | 113.283ms | 4215 | 160 | 45.9818 | 1046.08 | 0.122033 | 0.627654 | 3(Loss) | true |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2274.05 | 0.0964308 | 54.3421ms | 1213 | 80 | 19.2506 | 508.7 | 0.049169 | 1.0325 | 1(Win) | true |
| simdjson (reflection) | 1286.37 | 0.0488144 | 92.8087ms | 1213 | 160 | 30.8324 | 899.281 | 0.0340434 | 1.86645 | 2(Loss) | true |
| Glaze | 1068.18 | 0.152821 | 111.579ms | 1213 | 30 | 82.1713 | 1082.97 | 0.027694 | 2.24122 | 3(Loss) | true |
| simdjson (ondemand) | 328.893 | 0.0291863 | 356.305ms | 1213 | 40 | 42.1532 | 3517.28 | 0.0286762 | 7.46824 | 4(Loss) | true |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1793.85 | 0.419584 | 66.7162ms | 1213 | 80 | 585.706 | 644.875 | 0.36965 | 1.32271 | 1(Win) | true |
| simdjson (reflection) | 321.342 | 0.131024 | 367.101ms | 1213 | 40 | 889.917 | 3599.93 | 0.0973609 | 7.6467 | 2(Loss) | true |
| Glaze | 306.963 | 0.232003 | 380.92ms | 1213 | 1280 | 97846.5 | 3768.55 | 0.0735815 | 8.01082 | 3(Loss) | true |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3873.97 | 0.0401384 | 38.2219ms | 1213 | 1280 | 18.3882 | 298.61 | 0.0431501 | 0.581258 | 1(Win) | true |
| simdjson (reflection) | 2385.41 | 0.162426 | 57.792ms | 1213 | 40 | 24.8179 | 484.95 | 0.0309215 | 0.979988 | 2(Loss) | true |
| Glaze | 671.677 | 0.0192741 | 181.924ms | 1213 | 30 | 3.30575 | 1722.27 | 0.0734924 | 3.58021 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1799.71 | 0.0704188 | 5116.98ms | 94653 | 2560 | 3.19359e+06 | 50156.9 | 0.0630279 | 1.37494 | 1(Win) | true |
| Jsonifier (two-stage) | 1648.53 | 0.0640783 | 5541.72ms | 94653 | 2560 | 3.15165e+06 | 54756.8 | 0.226561 | 1.50109 | 2(Loss) | true |
| Glaze | 1464.38 | 0.0842061 | 6196.69ms | 94653 | 1280 | 3.44872e+06 | 61642.5 | 0.339517 | 1.68997 | 3(Loss) | true |
| simdjson (ondemand) | 1387.61 | 0.0684486 | 6527.31ms | 94653 | 2560 | 5.07581e+06 | 65053.2 | 0.231582 | 1.7835 | 4(Loss) | true |
| simdjson (reflection) | 1150.03 | 0.137354 | 7847.63ms | 94653 | 2560 | 2.97555e+07 | 78491.7 | 0.217248 | 2.15209 | 5(Loss) | true |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2527 | 0.106458 | 4822.79ms | 94653 | 640 | 925534 | 35721.5 | 0.401969 | 0.979009 | 1(Win) | true |
| Jsonifier (two-stage) | 2315.2 | 0.20647 | 5123.52ms | 94653 | 160 | 1.03688e+06 | 38989.3 | 0.0907597 | 1.06861 | 2(Loss) | true |
| Glaze | 1971.97 | 0.285775 | 5897.44ms | 94653 | 80 | 1.369e+06 | 45775.5 | 0.0853805 | 1.25478 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1831.96 | 0.069705 | 6061.22ms | 94653 | 2560 | 3.01999e+06 | 49274.1 | 0.102499 | 1.35072 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1817.77 | 1.09334 | 6108.08ms | 94653 | 30 | 8.84346e+06 | 49658.7 | 0.00939659 | 1.3613 | 4(Tie) | true |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 25949.7 | 0.108214 | 340.872ms | 94653 | 80 | 1133.59 | 3478.57 | 0.0258794 | 0.0946466 | 1(Win) | true |
| simdjson (reflection) | 17495.9 | 0.049302 | 545.527ms | 94653 | 30 | 194.11 | 5159.4 | 0.0129231 | 0.140767 | 2(Loss) | true |
| Glaze | 6138.68 | 0.0439336 | 1504.58ms | 94653 | 40 | 1669.45 | 14704.8 | 0.0287805 | 0.402581 | 3(Loss) | true |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26470.8 | 0.0479148 | 336.29ms | 94653 | 30 | 80.0931 | 3410.1 | 0.00195494 | 0.0927704 | 1(Win) | true |
| simdjson (reflection) | 17078.8 | 0.039599 | 537.991ms | 94653 | 40 | 175.221 | 5285.4 | 0.00378415 | 0.144231 | 2(Loss) | true |
| Glaze | 6383.91 | 0.0175657 | 1359.94ms | 94653 | 40 | 246.767 | 14140 | 0.916444 | 0.387034 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2224.61 | 0.126694 | 5620.97ms | 124597 | 320 | 1.46545e+06 | 53414 | 0.227115 | 1.1124 | 1(Win) | true |
| Jsonifier (two-stage) | 1871.28 | 0.0802315 | 6454.18ms | 124597 | 1280 | 3.32229e+06 | 63499.3 | 0.0869256 | 1.3225 | 2(Loss) | true |
| simdjson (reflection) | 1834.92 | 0.102261 | 6531.21ms | 124597 | 640 | 2.80662e+06 | 64757.6 | 0.651281 | 1.34874 | 3(Loss) | true |
| simdjson (ondemand) | 1828.33 | 0.0465382 | 6589.81ms | 124597 | 4890 | 4.47337e+06 | 64991 | 0.388654 | 1.3536 | 4(Loss) | true |
| Glaze | 1653.86 | 0.10282 | 7280.62ms | 124597 | 1280 | 6.98529e+06 | 71846.9 | 0.0740761 | 1.49644 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2914.3 | 0.0580809 | 5254.02ms | 124597 | 2560 | 1.43567e+06 | 40773.1 | 0.210895 | 0.848986 | 1(Win) | true |
| simdjson (ondemand) | 2487.41 | 0.0579687 | 6028.62ms | 124597 | 2560 | 1.96313e+06 | 47770.6 | 0.297732 | 0.994814 | 2(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2372.36 | 0.0508216 | 6155.88ms | 124597 | 80 | 51837.1 | 50087.3 | 0.0659534 | 1.04303 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2356.91 | 0.483725 | 6236.97ms | 124597 | 30 | 1.78421e+06 | 50415.5 | 0.0746359 | 1.04993 | 3(Tie) | true |
| Glaze | 2093.39 | 0.0950506 | 6887.98ms | 124597 | 2560 | 7.45183e+06 | 56761.8 | 0.318593 | 1.18209 | 5(Loss) | true |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24799.5 | 0.0387698 | 529.038ms | 136037 | 40 | 164.541 | 5231.35 | 0.0991804 | 0.0993833 | 1(Win) | true |
| Glaze | 6245.18 | 0.104874 | 2188ms | 136076 | 2560 | 1.21577e+06 | 20779.6 | 0.423857 | 0.395948 | 2(Loss) | true |
| simdjson (reflection) | 657.509 | 0.303544 | 5186.66ms | 136037 | 30 | 1.07616e+07 | 197313 | 0.277401 | 3.76453 | 3(Loss) | true |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24470.3 | 0.0414838 | 525.591ms | 136037 | 40 | 193.487 | 5301.73 | 0.0659025 | 0.100721 | 1(Win) | true |
| Glaze | 6743.41 | 0.31791 | 2019.61ms | 136076 | 160 | 598872 | 19244.3 | 0.118454 | 0.366671 | 2(Loss) | true |
| simdjson (reflection) | 647.182 | 0.278222 | 5159.31ms | 136037 | 30 | 9.33179e+06 | 200461 | 1.42079 | 3.82474 | 3(Loss) | true |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 991.056 | 0.122587 | 6762.23ms | 2251027 | 80 | 5.64088e+08 | 2.16612e+06 | 0.22088 | 2.49814 | 1(Win) | true |
| Jsonifier (two-stage) | 928.761 | 0.104821 | 7125.51ms | 2251027 | 160 | 9.3923e+08 | 2.31141e+06 | 0.634309 | 2.6657 | 2(Loss) | true |
| Glaze | 783.972 | 0.202894 | 8521.53ms | 2251027 | 80 | 2.46937e+09 | 2.73829e+06 | 0.360534 | 3.15803 | 3(Loss) | true |
| simdjson (ondemand) | 740.754 | 0.0389152 | 9063.89ms | 2251027 | 80 | 1.01752e+08 | 2.89806e+06 | 0.0335229 | 3.3423 | 4(Loss) | true |
| simdjson (reflection) | 714.071 | 0.08067 | 9412.77ms | 2251027 | 40 | 2.35267e+08 | 3.00635e+06 | 0.14098 | 3.4672 | 5(Loss) | true |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1214.73 | 0.0724219 | 6768.23ms | 2251027 | 80 | 1.31048e+08 | 1.76726e+06 | 0.0434824 | 2.03816 | 1(Win) | true |
| Jsonifier (two-stage) | 1105.54 | 0.0758039 | 7235.41ms | 2251027 | 80 | 1.73335e+08 | 1.94181e+06 | 0.632937 | 2.23956 | 2(Loss) | true |
| Glaze | 913.834 | 0.179863 | 8582.86ms | 2251027 | 160 | 2.85646e+09 | 2.34917e+06 | 0.19911 | 2.70924 | 3(Loss) | true |
| simdjson (ondemand) | 868.464 | 0.0837816 | 9033.18ms | 2251027 | 160 | 6.86239e+08 | 2.47189e+06 | 0.338641 | 2.85079 | 4(Loss) | true |
| simdjson (reflection) | 825.355 | 0.0635474 | 9385.73ms | 2251027 | 40 | 1.09279e+08 | 2.601e+06 | 0.110653 | 2.99969 | 5(Loss) | true |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1565.82 | 0.106512 | 8144.62ms | 2090326 | 40 | 7.35535e+07 | 1.27313e+06 | 0.124148 | 1.58113 | 1(Win) | true |
| Glaze | 1315.03 | 0.0969812 | 9586.7ms | 2090234 | 40 | 8.64475e+07 | 1.51586e+06 | 0.0872357 | 1.88268 | 2(Loss) | true |
| simdjson (reflection) | 1239.67 | 0.148874 | 5015.5ms | 2090326 | 160 | 9.17004e+08 | 1.60808e+06 | 1.16342 | 1.99715 | 3(Loss) | true |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1555.36 | 0.10402 | 7959.95ms | 2090326 | 40 | 7.10981e+07 | 1.28169e+06 | 0.288864 | 1.59175 | 1(Win) | true |
| Glaze | 1364.33 | 0.0300459 | 9231.46ms | 2090234 | 320 | 6.16692e+07 | 1.46108e+06 | 0.0815695 | 1.81465 | 2(Loss) | true |
| simdjson (reflection) | 1250.7 | 0.175439 | 5077.48ms | 2090326 | 80 | 6.25553e+08 | 1.5939e+06 | 0.518172 | 1.97952 | 3(Loss) | true |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1989.56 | 0.0819083 | 7920.9ms | 5373214 | 80 | 3.56043e+08 | 2.5756e+06 | 0.0116433 | 1.24442 | 1(Win) | true |
| Jsonifier | 1982.25 | 0.144126 | 8076.47ms | 5373214 | 40 | 5.55258e+08 | 2.58508e+06 | 0.107405 | 1.24899 | 2(Loss) | true |
| simdjson (ondemand) | 1734.21 | 0.0857414 | 9364.21ms | 5373214 | 160 | 1.02699e+09 | 2.95482e+06 | 0.91112 | 1.42765 | 3(Loss) | true |
| simdjson (reflection) | 1628.26 | 0.113023 | 9842.97ms | 5373214 | 40 | 5.06078e+08 | 3.14711e+06 | 0.119536 | 1.52058 | 4(Loss) | true |
| Glaze | 1510.16 | 0.0774746 | 5095.35ms | 5373214 | 40 | 2.76439e+08 | 3.39321e+06 | 0.563041 | 1.63945 | 5(Loss) | true |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2446.08 | 0.125978 | 7755.53ms | 5373214 | 30 | 2.08948e+08 | 2.0949e+06 | 0.237543 | 1.01216 | 1(Win) | true |
| Jsonifier | 2335.97 | 0.0666982 | 8015.3ms | 5373214 | 40 | 8.56293e+07 | 2.19365e+06 | 0.948713 | 1.05986 | 2(Loss) | true |
| simdjson (ondemand) | 1947.45 | 0.162749 | 9358.26ms | 5373214 | 30 | 5.50164e+08 | 2.63129e+06 | 2.23103 | 1.27139 | 3(Loss) | true |
| simdjson (reflection) | 1931.11 | 0.120384 | 9617.86ms | 5373214 | 80 | 8.1636e+08 | 2.65355e+06 | 0.1518 | 1.2821 | 4(Loss) | true |
| Glaze | 1729.4 | 0.074067 | 5074.6ms | 5373214 | 80 | 3.85316e+08 | 2.96305e+06 | 0.506588 | 1.4316 | 5(Loss) | true |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4388.29 | 0.163088 | 9203.65ms | 6661989 | 320 | 1.78407e+09 | 1.4478e+06 | 0.534672 | 0.564183 | 1(Win) | true |
| Glaze | 3168.67 | 0.0493657 | 6304.29ms | 6661897 | 160 | 1.56752e+08 | 2.00503e+06 | 1.66018 | 0.781345 | 2(Loss) | true |
| simdjson (reflection) | 454.244 | 0.323285 | 9836.76ms | 6661989 | 40 | 8.17826e+10 | 1.39867e+07 | 2.30453 | 5.45041 | 3(Loss) | true |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4455.82 | 0.227539 | 8951.33ms | 6661989 | 160 | 1.68416e+09 | 1.42586e+06 | 1.27655 | 0.555637 | 1(Win) | true |
| Glaze | 3448.06 | 0.23428 | 5750.92ms | 6661897 | 80 | 1.49076e+09 | 1.84257e+06 | 1.09767 | 0.718036 | 2(Loss) | true |
| simdjson (reflection) | 448.274 | 0.775852 | 9951.5ms | 6661989 | 30 | 3.62744e+11 | 1.41729e+07 | 1.11027 | 5.52302 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2387.28 | 0.152542 | 5022.99ms | 500299 | 320 | 2.97425e+07 | 199860 | 0.419449 | 1.0369 | 1(Win) | true |
| Jsonifier (two-stage) | 2158.45 | 0.0748042 | 5764.62ms | 500299 | 320 | 8.74937e+06 | 221048 | 0.383213 | 1.14684 | 2(Loss) | true |
| simdjson (reflection) | 1695.82 | 0.117302 | 7306.78ms | 500299 | 320 | 3.48546e+07 | 281352 | 0.248662 | 1.45978 | 3(Loss) | true |
| Glaze | 1688.44 | 0.116127 | 7417.41ms | 500299 | 320 | 3.44593e+07 | 282583 | 0.103432 | 1.46615 | 4(Loss) | true |
| simdjson (ondemand) | 1571.51 | 0.109204 | 7910.55ms | 500299 | 160 | 1.75883e+07 | 303607 | 0.459002 | 1.57526 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3075.5 | 0.101572 | 9746.35ms | 500299 | 640 | 1.58912e+07 | 155137 | 0.0420058 | 0.804857 | 1(Win) | true |
| Jsonifier (two-stage) | 2517.49 | 0.115037 | 5565.65ms | 500299 | 640 | 3.04215e+07 | 189523 | 0.52894 | 0.983278 | 2(Loss) | true |
| simdjson (reflection) | 2036.85 | 0.0812207 | 7010.15ms | 500299 | 320 | 1.15831e+07 | 234245 | 0.0494469 | 1.21537 | 3(Loss) | true |
| simdjson (ondemand) | 1922.08 | 0.15031 | 7316.43ms | 500299 | 80 | 1.11375e+07 | 248233 | 0.141752 | 1.28795 | 4(Loss) | true |
| Glaze | 1882.95 | 0.10652 | 7227.99ms | 500299 | 320 | 2.33126e+07 | 253390 | 0.263791 | 1.31471 | 5(Loss) | true |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10498.9 | 0.0526452 | 4601.09ms | 500299 | 4890 | 2.79899e+06 | 45445.2 | 0.120709 | 0.235678 | 1(Win) | true |
| simdjson (reflection) | 10405.3 | 0.121107 | 4660.41ms | 500299 | 640 | 1.97366e+06 | 45853.8 | 0.148377 | 0.237795 | 2(Loss) | true |
| Glaze | 3883.13 | 0.191208 | 6457ms | 500299 | 160 | 8.83137e+06 | 122871 | 0.127007 | 0.637382 | 3(Loss) | true |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10484.3 | 0.272694 | 4628.7ms | 500299 | 160 | 2.46407e+06 | 45508.4 | 0.0262657 | 0.236006 | 1(Win) | true |
| simdjson (reflection) | 10365.4 | 0.247745 | 4702.32ms | 500299 | 320 | 4.1615e+06 | 46030.4 | 0.212518 | 0.238721 | 2(Loss) | true |
| Glaze | 4135.88 | 0.0937838 | 5875.84ms | 500299 | 2560 | 2.99653e+07 | 115362 | 0.0357609 | 0.598458 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4298.76 | 0.216198 | 6688.99ms | 1151920 | 160 | 4.88409e+07 | 255552 | 0.353005 | 0.575853 | 1(Win) | true |
| Jsonifier | 4183.71 | 0.0689804 | 6777.58ms | 1151920 | 1280 | 4.19936e+07 | 262579 | 1.33742 | 0.591697 | 2(Loss) | true |
| simdjson (reflection) | 3483.18 | 0.121197 | 8202.19ms | 1151920 | 320 | 4.67546e+07 | 315389 | 0.0796783 | 0.7107 | 3(Loss) | true |
| simdjson (ondemand) | 3279.93 | 0.166063 | 8687.29ms | 1151920 | 40 | 1.23743e+07 | 334933 | 0.0135879 | 0.754748 | 4(Loss) | true |
| Glaze | 2552.95 | 0.13904 | 5572.38ms | 1151920 | 160 | 5.72741e+07 | 430308 | 0.137202 | 0.969701 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 5073.97 | 0.203298 | 6376.91ms | 1151920 | 1280 | 2.47985e+08 | 216508 | 0.199448 | 0.487873 | 1(Win) | true |
| Jsonifier | 4930.27 | 0.0919971 | 6609.96ms | 1151920 | 640 | 2.68925e+07 | 222819 | 0.569311 | 0.502101 | 2(Loss) | true |
| simdjson (reflection) | 4044.16 | 0.126717 | 7883.72ms | 1151920 | 160 | 1.89572e+07 | 271640 | 0.0752337 | 0.612127 | 3(Loss) | true |
| simdjson (ondemand) | 3918.54 | 0.136969 | 8162.17ms | 1151920 | 80 | 1.17959e+07 | 280348 | 0.0500432 | 0.631756 | 4(Loss) | true |
| Glaze | 2925.05 | 0.177653 | 5377.25ms | 1151920 | 30 | 1.33551e+07 | 375569 | 0.0196008 | 0.846363 | 5(Loss) | true |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15246 | 0.0859514 | 9112.53ms | 1439562 | 1280 | 7.66773e+06 | 90048.3 | 0.383799 | 0.16234 | 1(Win) | true |
| Glaze | 5509.82 | 0.082278 | 6453.72ms | 1439584 | 320 | 1.34498e+07 | 249172 | 0.0309066 | 0.44928 | 2(Loss) | true |
| simdjson (reflection) | 578.364 | 1.81007 | 7330.59ms | 1439562 | 40 | 7.38431e+10 | 2.37372e+06 | 0.230267 | 4.2807 | 3(Loss) | true |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17622 | 0.124798 | 7949.36ms | 1439562 | 320 | 3.02493e+06 | 77907 | 0.068751 | 0.140439 | 1(Win) | true |
| Glaze | 6600.81 | 0.0977937 | 5362.7ms | 1439584 | 640 | 2.64778e+07 | 207989 | 0.110727 | 0.375027 | 2(Loss) | true |
| simdjson (reflection) | 579.741 | 0.186593 | 7368.69ms | 1439562 | 30 | 5.85741e+08 | 2.36808e+06 | 0.357541 | 4.27037 | 3(Loss) | true |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2658.45 | 0.139166 | 2084.06ms | 56369 | 640 | 506840 | 20221.4 | 0.0667359 | 0.930132 | 1(Win) | true |
| Jsonifier (two-stage) | 2280.48 | 0.0909243 | 2434.69ms | 56369 | 2560 | 1.17606e+06 | 23573 | 0.0675105 | 1.08446 | 2(Loss) | true |
| simdjson (reflection) | 1733.01 | 0.0767217 | 3171.36ms | 56369 | 4890 | 2.76965e+06 | 31019.8 | 0.0109175 | 1.42744 | 3(Loss) | true |
| Glaze | 1662.9 | 0.0875182 | 3352.67ms | 56369 | 1280 | 1.0246e+06 | 32327.7 | 0.296986 | 1.48768 | 4(Loss) | true |
| simdjson (ondemand) | 1561.8 | 0.073027 | 3534.22ms | 56369 | 2560 | 1.61747e+06 | 34420.2 | 0.168107 | 1.58405 | 5(Loss) | true |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3348.51 | 0.183863 | 1927.28ms | 56369 | 640 | 557630 | 16054.2 | 0.440554 | 0.738113 | 1(Win) | true |
| Jsonifier (two-stage) | 2933.81 | 0.0991378 | 2201.58ms | 56369 | 2560 | 844763 | 18323.5 | 0.352633 | 0.842658 | 2(Loss) | true |
| Glaze | 2080.89 | 0.138633 | 2982.01ms | 56369 | 640 | 820913 | 25834 | 0.198821 | 1.18862 | 3(Loss) | true |
| simdjson (ondemand) | 1902.61 | 0.10367 | 3183.67ms | 56369 | 1280 | 1.09824e+06 | 28254.7 | 0.165304 | 1.30009 | 4(Loss) | true |
| simdjson (reflection) | 1791.23 | 0.249593 | 3381.17ms | 56369 | 160 | 897760 | 30011.5 | 0.00376952 | 1.38102 | 5(Loss) | true |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16618.4 | 0.0609579 | 343.174ms | 56369 | 40 | 155.533 | 3234.82 | 0.124582 | 0.147826 | 1(Win) | true |
| simdjson (reflection) | 14302 | 0.122771 | 379.535ms | 56369 | 4890 | 104132 | 3758.75 | 0.016041 | 0.17192 | 2(Loss) | true |
| Glaze | 5670.21 | 0.235888 | 953.624ms | 56369 | 1280 | 640185 | 9480.71 | 0.0469099 | 0.435464 | 3(Loss) | true |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17109 | 0.0742078 | 323.249ms | 56369 | 30 | 163.099 | 3142.07 | 0.0847979 | 0.143506 | 1(Win) | true |
| simdjson (reflection) | 14979.7 | 0.0690377 | 381.249ms | 56369 | 30 | 184.148 | 3588.7 | 0.092798 | 0.164109 | 2(Loss) | true |
| Glaze | 6342.86 | 0.0753408 | 865.585ms | 56369 | 30 | 1223.18 | 8475.3 | 0.106863 | 0.389075 | 3(Loss) | true |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3185.03 | 0.102704 | 2525.61ms | 83958 | 2560 | 1.70653e+06 | 25139 | 0.0411556 | 0.776543 | 1(Win) | true |
| Jsonifier (two-stage) | 2948.15 | 0.173828 | 2792.6ms | 83958 | 320 | 713205 | 27158.9 | 0.0212798 | 0.838984 | 2(Loss) | true |
| simdjson (reflection) | 2499.39 | 0.126604 | 3233.96ms | 83958 | 1280 | 2.10554e+06 | 32035.3 | 0.0149057 | 0.989777 | 3(Loss) | true |
| simdjson (ondemand) | 2234.42 | 0.143914 | 3662.77ms | 83958 | 640 | 1.70209e+06 | 35834.1 | 0.00470462 | 1.10724 | 4(Loss) | true |
| Glaze | 1992.77 | 0.058669 | 4062.65ms | 83958 | 4890 | 2.71729e+06 | 40179.5 | 0.161022 | 1.24161 | 5(Loss) | true |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4006.59 | 0.0664636 | 2312.92ms | 83958 | 4890 | 862682 | 19984.2 | 0.135198 | 0.617144 | 1(Win) | true |
| Jsonifier (two-stage) | 3686.64 | 0.128415 | 2519.38ms | 83958 | 1280 | 995639 | 21718.6 | 0.0643979 | 0.670747 | 2(Loss) | true |
| simdjson (reflection) | 2829.16 | 0.173499 | 3219.41ms | 83958 | 320 | 771537 | 28301.2 | 0.113184 | 0.874313 | 3(Loss) | true |
| simdjson (ondemand) | 2639.52 | 0.193364 | 3409.51ms | 83958 | 2560 | 8.80775e+06 | 30334.5 | 0.00500821 | 0.937192 | 4(Loss) | true |
| Glaze | 2330.17 | 0.342165 | 3806.38ms | 83958 | 80 | 1.10589e+06 | 34361.8 | 0.000472907 | 1.06174 | 5(Loss) | true |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17594.5 | 0.0576051 | 559.814ms | 94370 | 40 | 347.292 | 5115.12 | 0.0418518 | 0.139986 | 1(Win) | true |
| Glaze | 5106.73 | 0.273858 | 1849.26ms | 94370 | 640 | 1.49077e+06 | 17623.5 | 0.455662 | 0.484116 | 2(Loss) | true |
| simdjson (reflection) | 577.88 | 0.262104 | 8335.22ms | 94370 | 30 | 4.99876e+06 | 155739 | 0.0847221 | 4.28317 | 3(Loss) | true |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17675.9 | 0.0505786 | 510.737ms | 94370 | 40 | 265.276 | 5091.57 | 0.105678 | 0.139338 | 1(Win) | true |
| Glaze | 5626.99 | 0.216851 | 1635.43ms | 94370 | 640 | 769872 | 15994 | 0.213909 | 0.439283 | 2(Loss) | true |
| simdjson (reflection) | 570.48 | 0.13778 | 8220.03ms | 94370 | 160 | 7.55924e+06 | 157759 | 0.106137 | 4.33899 | 3(Loss) | true |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2345.1 | 0.0633491 | 2214.21ms | 53331 | 4890 | 923054 | 21687.9 | 0.59649 | 1.05448 | 1(Win) | true |
| simdjson (reflection) | 1971.83 | 0.1002 | 2652.99ms | 53331 | 1280 | 855006 | 25793.5 | 0.143115 | 1.25433 | 2(Loss) | true |
| simdjson (ondemand) | 1777.65 | 0.104454 | 2955.7ms | 53331 | 1280 | 1.14321e+06 | 28611 | 0.0300182 | 1.39149 | 3(Loss) | true |
| Jsonifier (two-stage) | 1705.28 | 0.191533 | 3019.85ms | 53331 | 640 | 2.08851e+06 | 29825.3 | 0.157413 | 1.45061 | 4(Loss) | true |
| Glaze | 1535.79 | 0.173484 | 3265.96ms | 53331 | 640 | 2.1125e+06 | 33116.8 | 0.40728 | 1.61085 | 5(Loss) | true |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3141.52 | 0.400421 | 2079.87ms | 53331 | 160 | 672410 | 16189.8 | 0.560303 | 0.786806 | 1(Win) | true |
| Jsonifier (two-stage) | 2146.35 | 0.586142 | 2804.63ms | 53331 | 40 | 771657 | 23696.2 | 0.025538 | 1.15224 | 2(Loss) | true |
| simdjson (reflection) | 2120.83 | 0.0906418 | 2963.36ms | 53331 | 2560 | 1.20961e+06 | 23981.3 | 1.00723 | 1.16598 | 3(Loss) | true |
| simdjson (ondemand) | 1929.89 | 0.076231 | 3129.48ms | 53331 | 4890 | 1.97364e+06 | 26354.1 | 0.112552 | 1.28164 | 4(Loss) | true |
| Glaze | 1809.19 | 0.38038 | 2896.19ms | 53331 | 160 | 1.82956e+06 | 28112.3 | 1.23564 | 1.36718 | 5(Loss) | true |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16814.8 | 0.0782707 | 345.55ms | 58581 | 40 | 270.513 | 3322.5 | 0.0551489 | 0.146183 | 1(Win) | true |
| simdjson (reflection) | 12990.6 | 0.0328573 | 437.7ms | 58581 | 160 | 319.477 | 4300.59 | 0.00116265 | 0.189465 | 2(Loss) | true |
| Glaze | 6800.73 | 0.094441 | 827.708ms | 58581 | 4890 | 294329 | 8214.88 | 0.00829706 | 0.362914 | 3(Loss) | true |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16252.7 | 0.0674891 | 343.191ms | 58581 | 40 | 215.272 | 3437.4 | 0.0416808 | 0.151144 | 1(Win) | true |
| simdjson (reflection) | 12898.9 | 0.0671278 | 429.981ms | 58581 | 30 | 253.592 | 4331.17 | 0.0215446 | 0.190698 | 2(Loss) | true |
| Glaze | 7708.57 | 0.186604 | 736.425ms | 58581 | 1280 | 234108 | 7247.41 | 0.144035 | 0.320038 | 3(Loss) | true |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2438.82 | 0.0984709 | 2573.89ms | 65103 | 2560 | 1.60879e+06 | 25457.8 | 0.100115 | 1.01412 | 1(Win) | true |
| simdjson (reflection) | 2337.62 | 0.113149 | 2680.19ms | 65103 | 1280 | 1.15603e+06 | 26559.9 | 0.172142 | 1.05809 | 2(Loss) | true |
| simdjson (ondemand) | 2122.87 | 0.184198 | 2969.73ms | 65103 | 320 | 928696 | 29246.7 | 0.0134826 | 1.16524 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 1920.61 | 0.14722 | 3285.61ms | 65103 | 1280 | 2.89913e+06 | 32326.8 | 0.188829 | 1.28806 | 4(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1915.48 | 0.142071 | 3312.46ms | 65103 | 1280 | 2.71436e+06 | 32413.3 | 0.0503084 | 1.29149 | 4(Tie) | true |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3130.44 | 0.158187 | 2381.48ms | 65103 | 1280 | 1.25992e+06 | 19833.4 | 0.240844 | 0.789859 | 1(Win) | true |
| simdjson (reflection) | 2487.09 | 0.0973641 | 3086.6ms | 65103 | 2560 | 1.51237e+06 | 24963.8 | 0.671159 | 0.994312 | 2(Loss) | true |
| simdjson (ondemand) | 2380.4 | 0.14351 | 3101.41ms | 65103 | 640 | 896697 | 26082.6 | 0.114696 | 1.03907 | 3(Loss) | true |
| Glaze | 2354.83 | 0.0635195 | 3003.73ms | 65103 | 4890 | 1.37153e+06 | 26365.8 | 0.181163 | 1.05036 | 4(Loss) | true |
| Jsonifier (two-stage) | 2323.32 | 0.0768053 | 3069.43ms | 65103 | 2560 | 1.07846e+06 | 26723.4 | 0.0551421 | 1.06459 | 5(Loss) | true |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15089.9 | 0.0763825 | 510.283ms | 78778 | 30 | 433.857 | 4978.73 | 0.0535325 | 0.163171 | 1(Win) | true |
| Glaze | 5510.53 | 0.428501 | 1421.36ms | 78778 | 160 | 546069 | 13633.6 | 0.742458 | 0.44842 | 2(Loss) | true |
| simdjson (reflection) | 713.384 | 0.203524 | 5552.48ms | 78778 | 80 | 3.67523e+06 | 105313 | 0.184565 | 3.46932 | 3(Loss) | true |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15320.3 | 0.113957 | 496.515ms | 78778 | 4890 | 152709 | 4903.86 | 0.141121 | 0.160736 | 1(Win) | true |
| Glaze | 6256.31 | 0.144402 | 1208.56ms | 78778 | 1280 | 384883 | 12008.4 | 0.00925216 | 0.394878 | 2(Loss) | true |
| simdjson (reflection) | 687.21 | 0.230442 | 5448.65ms | 78778 | 160 | 1.01548e+07 | 109324 | 0.101978 | 3.60167 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2239.81 | 0.596336 | 536.508ms | 11812 | 320 | 287845 | 5029.36 | 0.244029 | 1.09948 | 1(Win) | true |
| Jsonifier (two-stage) | 1980.27 | 0.0617653 | 559.794ms | 11812 | 80 | 987.594 | 5688.52 | 0.702593 | 1.24414 | 2(Loss) | true |
| Glaze | 1739.89 | 0.104638 | 649.168ms | 11812 | 40 | 1835.89 | 6474.45 | 0.0321881 | 1.41703 | 3(Loss) | true |
| simdjson (reflection) | 1595.16 | 0.11143 | 722.515ms | 11812 | 30 | 1857.64 | 7061.87 | 0.146583 | 1.54623 | 4(Loss) | true |
| simdjson (ondemand) | 1324.52 | 0.0667994 | 845.263ms | 11812 | 80 | 2582.05 | 8504.81 | 0.021316 | 1.86329 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2519.2 | 0.117141 | 481.043ms | 11812 | 4890 | 134169 | 4471.58 | 0.15183 | 0.97708 | 1(Win) | true |
| Jsonifier (two-stage) | 2136.17 | 0.0769471 | 569.755ms | 11812 | 80 | 1317.2 | 5273.38 | 0.933564 | 1.15341 | 2(Loss) | true |
| Glaze | 1877.84 | 0.126295 | 640.639ms | 11812 | 40 | 2295.96 | 5998.8 | 0.147589 | 1.31271 | 3(Loss) | true |
| simdjson (reflection) | 1607.23 | 0.145014 | 773.396ms | 11812 | 2560 | 264454 | 7008.84 | 0.21926 | 1.53474 | 4(Loss) | true |
| simdjson (ondemand) | 1466.09 | 0.0568211 | 821.927ms | 11812 | 80 | 1524.88 | 7683.57 | 0.00520618 | 1.68316 | 5(Loss) | true |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14813.8 | 0.144125 | 79.9758ms | 11812 | 40 | 48.0455 | 760.425 | 0.0492902 | 0.161385 | 1(Win) | true |
| simdjson (reflection) | 12199.6 | 0.0432665 | 94.0194ms | 11812 | 640 | 102.15 | 923.373 | 0.0451604 | 0.197171 | 2(Loss) | true |
| Glaze | 4029.53 | 0.0785201 | 285.753ms | 11812 | 160 | 770.939 | 2795.56 | 0.427043 | 0.608741 | 3(Loss) | true |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15861.4 | 0.0873962 | 74.1744ms | 11812 | 80 | 30.8203 | 710.2 | 0.301818 | 0.150462 | 1(Win) | true |
| simdjson (reflection) | 13411.5 | 0.0983649 | 87.2993ms | 11812 | 30 | 20.4782 | 839.933 | 0.316481 | 0.179157 | 2(Loss) | true |
| Glaze | 4339.96 | 0.132467 | 258.149ms | 11812 | 30 | 354.662 | 2595.6 | 0.088533 | 0.56481 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3877.02 | 0.0685437 | 641.823ms | 25388 | 30 | 549.689 | 6244.97 | 0.468044 | 0.635961 | 1(Win) | true |
| Jsonifier (two-stage) | 3453.61 | 0.0900239 | 712.759ms | 25388 | 4890 | 194776 | 7010.61 | 0.0474987 | 0.714248 | 2(Loss) | true |
| simdjson (reflection) | 3114.67 | 0.133386 | 780.024ms | 25388 | 2560 | 275229 | 7773.5 | 0.0233511 | 0.792236 | 3(Loss) | true |
| simdjson (ondemand) | 2645.91 | 0.110814 | 938.949ms | 25388 | 30 | 3084.71 | 9150.67 | 0.345589 | 0.93326 | 4(Loss) | true |
| Glaze | 2499.46 | 0.0555311 | 948.753ms | 25388 | 30 | 868.075 | 9686.83 | 0.102783 | 0.987946 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4079.21 | 0.0680792 | 649.232ms | 25388 | 30 | 489.84 | 5935.43 | 0.37709 | 0.604352 | 1(Win) | true |
| Jsonifier (two-stage) | 3640.64 | 0.482802 | 715.799ms | 25388 | 160 | 164953 | 6650.44 | 0.409822 | 0.677398 | 2(Loss) | true |
| simdjson (reflection) | 3207.08 | 0.0560373 | 802.035ms | 25388 | 40 | 715.897 | 7549.5 | 0.0983644 | 0.769606 | 3(Loss) | true |
| simdjson (ondemand) | 2852.66 | 0.184372 | 891.779ms | 25388 | 1280 | 313442 | 8487.47 | 0.00940814 | 0.865253 | 4(Loss) | true |
| Glaze | 2733.69 | 0.178451 | 950.108ms | 25388 | 320 | 79937.2 | 8856.85 | 0.303466 | 0.903023 | 5(Loss) | true |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21952.6 | 0.035483 | 136.499ms | 31235 | 320 | 74.1824 | 1356.92 | 0.191978 | 0.110589 | 1(Win) | true |
| Glaze | 5849.12 | 0.0386101 | 528.23ms | 31235 | 80 | 309.31 | 5092.74 | 0.0027 | 0.421077 | 2(Loss) | true |
| simdjson (reflection) | 605.324 | 0.100258 | 5010.5ms | 31235 | 640 | 1.55785e+06 | 49210.1 | 0.133179 | 4.08793 | 3(Loss) | true |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 23494 | 0.0677647 | 127.847ms | 31235 | 40 | 29.5282 | 1267.9 | 0.0499264 | 0.103191 | 1(Win) | true |
| Glaze | 6305.59 | 0.0599753 | 521.707ms | 31235 | 30 | 240.823 | 4724.07 | 0.0289215 | 0.390446 | 2(Loss) | true |
| simdjson (reflection) | 597.116 | 0.0554811 | 5007.99ms | 31235 | 4890 | 3.74596e+06 | 49886.4 | 0.408609 | 4.14407 | 3(Loss) | true |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2873.22 | 0.0502782 | 3668.65ms | 108313 | 4890 | 1.59769e+06 | 35951.1 | 0.00864363 | 0.861045 | 1(Win) | true |
| Jsonifier (two-stage) | 2727.4 | 0.118213 | 3822.24ms | 108313 | 640 | 1.28285e+06 | 37873.2 | 0.103981 | 0.907127 | 2(Loss) | true |
| simdjson (reflection) | 1813.28 | 0.129192 | 5879.26ms | 108313 | 320 | 1.73323e+06 | 56966.1 | 0.0977585 | 1.36478 | 3(Loss) | true |
| Glaze | 1737.32 | 0.0491002 | 6003.21ms | 108313 | 4890 | 4.1675e+06 | 59456.6 | 0.323168 | 1.42447 | 4(Loss) | true |
| simdjson (ondemand) | 1586.92 | 0.0506687 | 6633.76ms | 108313 | 4890 | 5.31913e+06 | 65091.8 | 0.342749 | 1.55953 | 5(Loss) | true |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3212.12 | 0.0965303 | 3403.66ms | 108313 | 1280 | 1.23343e+06 | 32158 | 0.0083249 | 0.770161 | 1(Win) | true |
| Jsonifier (two-stage) | 3012.3 | 0.0987692 | 3613.01ms | 108313 | 2560 | 2.93661e+06 | 34291.1 | 0.115495 | 0.821281 | 2(Loss) | true |
| Glaze | 1871.69 | 0.271786 | 5767.36ms | 108313 | 80 | 1.79987e+06 | 55188.4 | 0.00246888 | 1.32219 | 3(Loss) | true |
| simdjson (reflection) | 1809.49 | 0.133255 | 6000.1ms | 108313 | 320 | 1.85168e+06 | 57085.5 | 0.465331 | 1.36764 | 4(Loss) | true |
| simdjson (ondemand) | 1652.93 | 0.121558 | 6490.57ms | 108313 | 320 | 1.84659e+06 | 62492.4 | 0.00208521 | 1.49723 | 5(Loss) | true |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17936.6 | 0.116734 | 581.095ms | 108313 | 4890 | 220996 | 5758.93 | 0.0536107 | 0.137418 | 1(Win) | true |
| simdjson (reflection) | 17389.2 | 0.116281 | 610.156ms | 108313 | 4890 | 233306 | 5940.19 | 0.0957801 | 0.141759 | 2(Loss) | true |
| Glaze | 2523 | 0.243695 | 4158.62ms | 108313 | 320 | 3.18544e+06 | 40941.5 | 0.0452145 | 0.980685 | 3(Loss) | true |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17992.9 | 0.0398994 | 580.448ms | 108313 | 30 | 157.403 | 5740.9 | 0.0394984 | 0.136968 | 1(Win) | true |
| simdjson (reflection) | 17822 | 0.0273496 | 595.246ms | 108313 | 40 | 100.51 | 5795.95 | 0.264965 | 0.1383 | 2(Loss) | true |
| Glaze | 2658.84 | 0.116125 | 3994.76ms | 108313 | 640 | 1.30259e+06 | 38849.7 | 0.196898 | 0.930549 | 3(Loss) | true |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3973.77 | 0.101858 | 4463.9ms | 183677 | 1280 | 2.58051e+06 | 44081 | 0.138878 | 0.622672 | 1(Win) | true |
| Jsonifier | 3922.52 | 0.109362 | 4518.25ms | 183677 | 1280 | 3.05296e+06 | 44657.1 | 0.0408084 | 0.630803 | 2(Loss) | true |
| simdjson (reflection) | 2869.72 | 0.376935 | 6252.18ms | 183677 | 40 | 2.1175e+06 | 61040.1 | 0.347451 | 0.862375 | 3(Loss) | true |
| simdjson (ondemand) | 2524.41 | 0.234175 | 7056.55ms | 183677 | 320 | 8.44933e+06 | 69389.7 | 0.0539997 | 0.980386 | 4(Loss) | true |
| Glaze | 2372.11 | 0.142339 | 7520.42ms | 183677 | 160 | 1.76771e+06 | 73844.9 | 0.119736 | 1.04336 | 5(Loss) | true |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 4352.77 | 0.299266 | 4280.25ms | 183677 | 80 | 1.16033e+06 | 40242.9 | 0.102888 | 0.568409 | 1(Win) | true |
| Jsonifier | 4260.83 | 0.0512392 | 4280.86ms | 183677 | 4890 | 2.16988e+06 | 41111.3 | 0.0781608 | 0.5807 | 2(Loss) | true |
| simdjson (reflection) | 2895.71 | 0.136546 | 6336.68ms | 183677 | 320 | 2.18325e+06 | 60492.2 | 0.0431584 | 0.854641 | 3(Loss) | true |
| simdjson (ondemand) | 2517.11 | 0.213645 | 6880.89ms | 183677 | 320 | 7.07359e+06 | 69591 | 0.134969 | 0.983224 | 4(Loss) | true |
| Glaze | 2459.56 | 0.0651913 | 7358.02ms | 183677 | 1280 | 2.7592e+06 | 71219.2 | 0.274329 | 1.00625 | 5(Loss) | true |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20751.6 | 0.0561201 | 1011.62ms | 213963 | 30 | 913.551 | 9833.03 | 0.655475 | 0.118996 | 1(Win) | true |
| Glaze | 4137.64 | 0.287283 | 4933.24ms | 213963 | 640 | 1.28461e+07 | 49315.8 | 0.569077 | 0.59801 | 2(Loss) | true |
| simdjson (reflection) | 526.421 | 0.262355 | 10063.9ms | 213963 | 640 | 6.61865e+08 | 387620 | 0.731744 | 4.70251 | 3(Loss) | true |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21071 | 0.353456 | 1057.31ms | 213963 | 160 | 187456 | 9683.99 | 0.710847 | 0.117194 | 1(Win) | true |
| Glaze | 4338.78 | 0.115486 | 4820.87ms | 213963 | 1280 | 3.77583e+06 | 47029.6 | 0.617674 | 0.570316 | 2(Loss) | true |
| simdjson (reflection) | 530.011 | 0.109604 | 9948.92ms | 213963 | 1280 | 2.27915e+08 | 384994 | 0.325206 | 4.67078 | 3(Loss) | true |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 896.704 | 0.121371 | 6322.42ms | 1834197 | 40 | 2.24226e+08 | 1.95073e+06 | 0.194224 | 2.76098 | 1(Win) | true |
| Jsonifier (two-stage) | 743.132 | 0.129503 | 7302.82ms | 1834197 | 80 | 7.43383e+08 | 2.35386e+06 | 0.00982739 | 3.33152 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 666.936 | 0.140062 | 8028.2ms | 1834197 | 30 | 4.04841e+08 | 2.62278e+06 | 1.62149 | 3.71218 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 663.349 | 0.409878 | 8347.48ms | 1834197 | 30 | 3.50459e+09 | 2.63696e+06 | 0.478278 | 3.73228 | 3(Tie) | true |
| simdjson (ondemand) | 645.075 | 0.0892524 | 8628.93ms | 1834197 | 40 | 2.343e+08 | 2.71166e+06 | 0.189308 | 3.83799 | 5(Loss) | true |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 947.952 | 0.131431 | 6294.04ms | 1834197 | 80 | 4.70551e+08 | 1.84527e+06 | 0.512907 | 2.61169 | 1(Win) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 841.372 | 0.156169 | 7123.78ms | 1834197 | 30 | 3.16248e+08 | 2.07902e+06 | 2.8948 | 2.94254 | -(Loss) | false |
| simdjson (reflection) | 749.532 | 0.143174 | 7896.24ms | 1834197 | 30 | 3.34938e+08 | 2.33376e+06 | 0.019153 | 3.30307 | 3(Loss) | true |
| Glaze | 736.821 | 0.10019 | 8180.54ms | 1834197 | 40 | 2.26297e+08 | 2.37402e+06 | 0.079168 | 3.3601 | 4(Loss) | true |
| simdjson (ondemand) | 685.88 | 0.0752638 | 8671.1ms | 1834197 | 160 | 5.89505e+08 | 2.55034e+06 | 1.78439 | 3.60965 | 5(Loss) | true |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1869.45 | 0.0445473 | 6150.52ms | 1922245 | 320 | 6.10638e+07 | 980608 | 0.262983 | 1.32429 | 1(Win) | true |
| simdjson (reflection) | 1061.6 | 0.235064 | 5241.26ms | 1922245 | 30 | 4.94297e+08 | 1.72682e+06 | 0.500686 | 2.33207 | 2(Loss) | true |
| Glaze | 898.711 | 0.433976 | 5961.55ms | 1833577 | 40 | 2.852e+09 | 1.94571e+06 | 0.369806 | 2.75479 | 3(Loss) | true |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1898.36 | 0.256948 | 6084.82ms | 1922245 | 320 | 1.97016e+09 | 965675 | 1.79772 | 1.30414 | 1(Win) | true |
| simdjson (reflection) | 1066.63 | 0.100595 | 5288.87ms | 1922245 | 40 | 1.19565e+08 | 1.71868e+06 | 0.527539 | 2.32103 | 2(Loss) | true |
| Glaze | 905.934 | 0.367773 | 5909.59ms | 1833577 | 160 | 8.06277e+09 | 1.9302e+06 | 0.636619 | 2.73285 | 3(Loss) | true |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2820.49 | 0.14364 | 7887.31ms | 7351818 | 30 | 3.82483e+08 | 2.48583e+06 | 1.78286 | 0.877735 | 1(Win) | true |
| Jsonifier | 2765.93 | 0.120524 | 7777.43ms | 7351818 | 30 | 2.8001e+08 | 2.53486e+06 | 1.95747 | 0.895078 | 2(Loss) | true |
| simdjson (reflection) | 2405.6 | 0.121204 | 9196.9ms | 7351818 | 30 | 3.74363e+08 | 2.91454e+06 | 0.0625207 | 1.02913 | 3(Loss) | true |
| simdjson (ondemand) | 2295.11 | 0.207604 | 9567.64ms | 7351818 | 160 | 6.43536e+09 | 3.05486e+06 | 0.699767 | 1.07871 | 4(Loss) | true |
| Glaze | 2035.86 | 0.145483 | 5243.11ms | 7351818 | 80 | 2.00821e+09 | 3.44387e+06 | 0.139525 | 1.21609 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3145.88 | 0.441929 | 7869.83ms | 7351818 | 40 | 3.88033e+09 | 2.2287e+06 | 1.00882 | 0.78699 | 1(Win) | true |
| Jsonifier (two-stage) | 2970.8 | 0.367672 | 7926.84ms | 7351818 | 80 | 6.02358e+09 | 2.36005e+06 | 2.17333 | 0.833369 | 2(Loss) | true |
| simdjson (reflection) | 2654.06 | 0.255915 | 8906.53ms | 7351818 | 80 | 3.65635e+09 | 2.6417e+06 | 0.204825 | 0.932822 | 3(Loss) | true |
| simdjson (ondemand) | 2451.46 | 0.12344 | 9567.92ms | 7351818 | 160 | 1.99421e+09 | 2.86003e+06 | 0.560107 | 1.00991 | 4(Loss) | true |
| Glaze | 2106.25 | 0.0949631 | 5374.84ms | 7351818 | 40 | 3.99706e+08 | 3.32878e+06 | 0.473539 | 1.17544 | 5(Loss) | true |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7129.23 | 0.0547443 | 8443.62ms | 10018896 | 160 | 8.61296e+07 | 1.34022e+06 | 0.526299 | 0.347259 | 1(Win) | true |
| Glaze | 2970.81 | 0.376142 | 10191.7ms | 9930228 | 160 | 2.30034e+10 | 3.18775e+06 | 1.29656 | 0.833285 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 383.62 | 0.191642 | 7406.22ms | 10018896 | 30 | 6.83505e+10 | 2.49068e+07 | 2.61984 | 6.45377 | -(Loss) | false |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7181.02 | 0.135401 | 8380.11ms | 10018896 | 40 | 1.2983e+08 | 1.33056e+06 | 1.44508 | 0.344759 | 1(Win) | true |
| Glaze | 3792.75 | 0.288421 | 7757.13ms | 9930228 | 160 | 8.29819e+09 | 2.49692e+06 | 0.346848 | 0.652761 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 364.962 | 3.57383 | 7472.12ms | 10018896 | 30 | 2.62623e+13 | 2.61801e+07 | 7.01459 | 6.7837 | -(Loss) | false |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1538.55 | 0.0995119 | 5253.9ms | 650573 | 320 | 5.15308e+07 | 403259 | 0.521686 | 1.60906 | 1(Win) | true |
| Jsonifier (two-stage) | 1269.66 | 0.196373 | 6491.6ms | 650573 | 30 | 2.76249e+07 | 488661 | 0.549447 | 1.9498 | 2(Loss) | true |
| Glaze | 1231.75 | 0.337686 | 6617.14ms | 650573 | 40 | 1.15728e+08 | 503704 | 0.305282 | 2.00985 | 3(Loss) | true |
| simdjson (ondemand) | 1114.93 | 0.142118 | 7097.4ms | 650573 | 80 | 5.00362e+07 | 556478 | 0.600682 | 2.22043 | 4(Loss) | true |
| simdjson (reflection) | 1071.96 | 0.305356 | 7595.83ms | 650573 | 160 | 4.99767e+08 | 578784 | 0.909122 | 2.30947 | 5(Loss) | true |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1638.1 | 0.371466 | 5358.02ms | 650573 | 30 | 5.93839e+07 | 378752 | 1.06911 | 1.51126 | 1(Win) | true |
| Jsonifier (two-stage) | 1338.66 | 0.144601 | 6472.03ms | 650573 | 40 | 1.79661e+07 | 463476 | 0.32921 | 1.84933 | 2(Loss) | true |
| Glaze | 1301.49 | 0.182017 | 6360.28ms | 650573 | 30 | 2.2587e+07 | 476712 | 0.0419015 | 1.90216 | 3(Loss) | true |
| simdjson (ondemand) | 1268.43 | 0.192861 | 6707.58ms | 650573 | 160 | 1.42385e+08 | 489134 | 0.989164 | 1.95173 | 4(Loss) | true |
| simdjson (reflection) | 1145.42 | 0.131483 | 7296.9ms | 650573 | 40 | 2.02891e+07 | 541668 | 0.030734 | 2.16135 | 5(Loss) | true |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1757.1 | 0.0679589 | 9210.16ms | 657773 | 320 | 1.88366e+07 | 357010 | 0.0683046 | 1.40894 | 1(Win) | true |
| simdjson (reflection) | 1519.05 | 0.146702 | 5325.86ms | 657773 | 160 | 5.87221e+07 | 412957 | 0.377274 | 1.63027 | 2(Loss) | true |
| Glaze | 1367.9 | 0.152206 | 5804.67ms | 642692 | 80 | 3.72091e+07 | 448073 | 1.24292 | 1.80978 | 3(Loss) | true |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1765.06 | 0.178247 | 9211.59ms | 657773 | 30 | 1.20393e+07 | 355400 | 0.370764 | 1.40256 | 1(Win) | true |
| simdjson (reflection) | 1520.64 | 0.119348 | 5308.67ms | 657773 | 40 | 9.69598e+06 | 412525 | 0.108453 | 1.62805 | 2(Loss) | true |
| Glaze | 1429.05 | 0.136257 | 5570.29ms | 642692 | 30 | 1.02458e+07 | 428899 | 1.9124 | 1.73239 | 3(Loss) | true |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2087.98 | 0.165539 | 6436.46ms | 1066167 | 80 | 5.19861e+07 | 486967 | 0.391721 | 1.18569 | 1(Win) | true |
| Jsonifier | 2017.35 | 0.200931 | 6458.59ms | 1066167 | 30 | 3.07681e+07 | 504015 | 0.0414631 | 1.2272 | 2(Loss) | true |
| simdjson (ondemand) | 1789.53 | 0.120058 | 7299.64ms | 1066167 | 320 | 1.48903e+08 | 568180 | 1.98404 | 1.38346 | 3(Loss) | true |
| simdjson (reflection) | 1703.27 | 0.0652331 | 7682.73ms | 1066167 | 640 | 9.70508e+07 | 596955 | 0.207236 | 1.45352 | 4(Loss) | true |
| Glaze | 1671.84 | 0.199496 | 7915.21ms | 1066167 | 80 | 1.17765e+08 | 608177 | 0.589857 | 1.48084 | 5(Loss) | true |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2176.61 | 0.151515 | 6410.71ms | 1066167 | 30 | 1.50286e+07 | 467136 | 0.173519 | 1.13741 | 1(Win) | true |
| Jsonifier | 2111.98 | 0.213003 | 6432.14ms | 1066167 | 80 | 8.41261e+07 | 481432 | 0.255415 | 1.17221 | 2(Loss) | true |
| simdjson (ondemand) | 2002.01 | 0.134082 | 6831.14ms | 1066167 | 320 | 1.48391e+08 | 507879 | 0.00613974 | 1.23661 | 3(Loss) | true |
| Glaze | 1811.41 | 0.240805 | 7598.2ms | 1066167 | 320 | 5.84653e+08 | 561318 | 0.939273 | 1.36677 | 4(Loss) | true |
| simdjson (reflection) | 1720.63 | 0.0828458 | 7686.14ms | 1066167 | 640 | 1.53391e+08 | 590934 | 0.103325 | 1.43884 | 5(Loss) | true |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2889.39 | 0.133741 | 5247.66ms | 1241040 | 320 | 9.60362e+07 | 409618 | 0.534089 | 0.856831 | 1(Win) | true |
| Glaze | 2234.26 | 0.245388 | 6696.93ms | 1225970 | 80 | 1.31913e+08 | 523294 | 0.552266 | 1.10805 | 2(Loss) | true |
| simdjson (reflection) | 295.124 | 0.280824 | 6104.57ms | 1241040 | 80 | 1.01466e+10 | 4.01034e+06 | 0.227422 | 8.38857 | 3(Loss) | true |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2936.65 | 0.103341 | 5127.57ms | 1241040 | 320 | 5.55084e+07 | 403026 | 0.353914 | 0.843031 | 1(Win) | true |
| Glaze | 2336.96 | 0.109539 | 6400.78ms | 1225970 | 320 | 9.61042e+07 | 500299 | 0.204994 | 1.05938 | 2(Loss) | true |
| simdjson (reflection) | 288.864 | 0.257052 | 6248.26ms | 1241040 | 80 | 8.87398e+09 | 4.09725e+06 | 0.435156 | 8.57043 | 3(Loss) | true |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 958.895 | 0.708665 | 5786.37ms | 8588350 | 40 | 1.46561e+11 | 8.54159e+06 | 10.1332 | 2.58191 | -(Tie) | false |
| Jsonifier (two-stage) STATISTICAL TIE | 952.94 | 0.747573 | 6191.31ms | 8588350 | 40 | 1.65141e+11 | 8.59497e+06 | 0.0421606 | 2.59805 | 1(Tie) | true |
| simdjson (reflection) DID NOT CONVERGE | 897.97 | 0.755644 | 6284.85ms | 8588350 | 40 | 1.90016e+11 | 9.12112e+06 | 7.66447 | 2.75707 | -(Loss) | false |
| simdjson (ondemand) DID NOT CONVERGE | 873.828 | 0.766992 | 6638.49ms | 8588350 | 30 | 1.5505e+11 | 9.37311e+06 | 4.2004 | 2.83332 | -(Loss) | false |
| Glaze | 846.645 | 0.549809 | 6742.13ms | 8588350 | 40 | 1.13162e+11 | 9.67406e+06 | 0.324866 | 2.92424 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1908.28 | 0.503934 | 5660.99ms | 8588350 | 40 | 1.87129e+10 | 4.29207e+06 | 0.101253 | 1.29734 | 1(Win) | true |
| Jsonifier (two-stage) | 1693.14 | 0.395233 | 6028.92ms | 8588350 | 30 | 1.09663e+10 | 4.83745e+06 | 0.686848 | 1.46218 | 2(Loss) | true |
| simdjson (reflection) | 1547.17 | 0.215452 | 6402.12ms | 8588350 | 40 | 5.20357e+09 | 5.29384e+06 | 0.984955 | 1.60016 | 3(Loss) | true |
| simdjson (ondemand) | 1508.61 | 0.328442 | 6463.56ms | 8588350 | 40 | 1.27188e+10 | 5.42917e+06 | 0.508771 | 1.64107 | 4(Loss) | true |
| Glaze | 1420.69 | 0.729125 | 6335.96ms | 8588350 | 30 | 5.30084e+10 | 5.76514e+06 | 0.152072 | 1.74263 | 5(Loss) | true |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5805.82 | 0.599665 | 8627.06ms | 8588566 | 160 | 1.14512e+10 | 1.41077e+06 | 0.152825 | 0.426406 | 1(Win) | true |
| Glaze | 2749.65 | 0.413987 | 9416.12ms | 8588562 | 30 | 4.56227e+09 | 2.97881e+06 | 0.777238 | 0.900304 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 1443.25 | 0.327515 | 8388.4ms | 8588566 | 30 | 1.03643e+10 | 5.67517e+06 | 8.89928 | 1.71536 | -(Loss) | false |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6874.97 | 0.886651 | 7723.97ms | 8588566 | 30 | 3.34755e+09 | 1.19138e+06 | 0.128801 | 0.360105 | 1(Win) | true |
| simdjson (reflection) | 5306.3 | 0.812172 | 9952.26ms | 8588566 | 80 | 1.25731e+10 | 1.54358e+06 | 1.43096 | 0.466498 | 2(Loss) | true |
| Glaze | 3570.77 | 1.17388 | 6880.53ms | 8588562 | 30 | 2.17514e+10 | 2.29382e+06 | 1.92299 | 0.693279 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| simdjson (ondemand) DID NOT CONVERGE | 1175.46 | 1.49345 | 6619.86ms | 10377903 | 30 | 4.7436e+11 | 8.41981e+06 | 10.6544 | 2.10623 | -(Win) | false |
| simdjson (reflection) DID NOT CONVERGE | 1125.48 | 0.528484 | 6130.83ms | 10377903 | 30 | 6.47925e+10 | 8.79367e+06 | 3.57791 | 2.19974 | -(Loss) | false |
| Jsonifier | 1103.81 | 0.608229 | 6472.34ms | 10377903 | 40 | 1.18967e+11 | 8.96638e+06 | 1.38366 | 2.24297 | 3(Loss) | true |
| Jsonifier (two-stage) DID NOT CONVERGE | 981.409 | 0.553743 | 7185.87ms | 10377903 | 30 | 9.35529e+10 | 1.00846e+07 | 3.73731 | 2.52271 | -(Loss) | false |
| Glaze DID NOT CONVERGE | 917.114 | 0.447586 | 7489.51ms | 10377903 | 40 | 9.33221e+10 | 1.07916e+07 | 14.5815 | 2.69957 | -(Loss) | false |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2088.76 | 0.401436 | 6115.03ms | 10377903 | 40 | 1.44722e+10 | 4.73829e+06 | 0.0957735 | 1.18526 | 1(Win) | true |
| simdjson (reflection) | 1902.83 | 0.715481 | 5563.48ms | 10377903 | 30 | 4.15466e+10 | 5.20127e+06 | 0.662246 | 1.30108 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE DID NOT CONVERGE | 1772.72 | 1.91985 | 6135.19ms | 10377903 | 30 | 3.44662e+11 | 5.58302e+06 | 7.22897 | 1.3966 | -(Tie) | false |
| Jsonifier (two-stage) STATISTICAL TIE DID NOT CONVERGE | 1689.53 | 3.93254 | 6815.8ms | 10377903 | 30 | 1.59204e+12 | 5.85791e+06 | 4.98161 | 1.4653 | -(Tie) | false |
| Glaze | 1548.33 | 0.274541 | 7192.57ms | 10377903 | 30 | 9.23902e+09 | 6.39212e+06 | 0.349345 | 1.59893 | 5(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier DID NOT CONVERGE | 3669.83 | 0.469668 | 10475.2ms | 11078530 | 80 | 1.46266e+10 | 2.87896e+06 | 19.2766 | 0.67461 | -(Win) | false |
| Glaze | 2949.46 | 0.524895 | 10668.5ms | 11078526 | 160 | 5.65644e+10 | 3.58211e+06 | 1.96628 | 0.839337 | 2(Loss) | true |
| simdjson (reflection) | 214.409 | 0.276228 | 14931.1ms | 11078530 | 30 | 5.5582e+11 | 4.92764e+07 | 0.206631 | 11.5472 | 3(Loss) | true |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5674.09 | 0.954563 | 5680.7ms | 11078530 | 160 | 5.05477e+10 | 1.86203e+06 | 1.98821 | 0.436276 | 1(Win) | true |
| Glaze | 3868.65 | 0.648382 | 8689.66ms | 11078526 | 80 | 2.50839e+10 | 2.731e+06 | 0.641956 | 0.63992 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 243.133 | 2.09929 | 13050.6ms | 11078530 | 30 | 2.49657e+13 | 4.34549e+07 | 4.08339 | 10.1831 | -(Loss) | false |

----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) STATISTICAL TIE | 11493.3 | 0.387597 | 4039.75ms | 466906 | 80 | 1.80394e+06 | 38742.3 | 0.240179 | 0.215268 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 11451.8 | 0.166432 | 3962.74ms | 466906 | 320 | 1.34009e+06 | 38882.7 | 0.0666389 | 0.216015 | 1(Tie) | true |
| simdjson (reflection) | 8148.47 | 0.114606 | 5347.57ms | 466906 | 640 | 2.51015e+06 | 54645.4 | 0.799146 | 0.303691 | 3(Loss) | true |
| simdjson (ondemand) | 7777.14 | 0.0725025 | 5712.04ms | 466906 | 2560 | 4.41128e+06 | 57254.5 | 0.224718 | 0.318187 | 4(Loss) | true |
| Glaze | 2917.35 | 0.0836021 | 7868.7ms | 466906 | 320 | 5.21033e+06 | 152630 | 0.0588822 | 0.84852 | 5(Loss) | true |

----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 11635.2 | 0.508112 | 4062.06ms | 466906 | 40 | 1.51247e+06 | 38269.6 | 0.57014 | 0.212641 | 1(Win) | true |
| Jsonifier | 11230.5 | 0.150705 | 4052.81ms | 466906 | 4890 | 1.74592e+07 | 39648.7 | 0.276887 | 0.220296 | 2(Loss) | true |
| simdjson (reflection) | 8261.12 | 0.376586 | 5344.64ms | 466906 | 40 | 1.64804e+06 | 53900.2 | 0.0156486 | 0.299549 | 3(Loss) | true |
| simdjson (ondemand) | 8107.41 | 0.297021 | 5506.35ms | 466906 | 80 | 2.12892e+06 | 54922.1 | 0.0797539 | 0.305233 | 4(Loss) | true |
| Glaze | 2881.72 | 0.179991 | 7961.1ms | 466906 | 80 | 6.18795e+06 | 154517 | 0.301715 | 0.859004 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12357.9 | 0.124809 | 4982.78ms | 631514 | 640 | 2.36782e+06 | 48734.6 | 0.0764575 | 0.200202 | 1(Win) | true |
| Jsonifier (two-stage) | 11950 | 0.243006 | 4977.76ms | 631514 | 160 | 2.39984e+06 | 50398.1 | 0.194951 | 0.207033 | 2(Loss) | true |
| simdjson (reflection) | 9742.03 | 0.0507447 | 6254.78ms | 631514 | 4890 | 4.81236e+06 | 61820.7 | 0.336902 | 0.254011 | 3(Loss) | true |
| simdjson (ondemand) | 9394.66 | 0.0474644 | 6466.29ms | 631514 | 4890 | 4.52741e+06 | 64106.5 | 0.37457 | 0.263373 | 4(Loss) | true |
| Glaze | 3360.83 | 0.304253 | 9223.19ms | 631514 | 30 | 8.9179e+06 | 179199 | 0.170193 | 0.736561 | 5(Loss) | true |

----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12560.1 | 0.114461 | 4994.21ms | 631514 | 1280 | 3.85567e+06 | 47950 | 0.193879 | 0.196998 | 1(Win) | true |
| Jsonifier (two-stage) | 12448.2 | 0.112632 | 5029.26ms | 631514 | 640 | 1.90044e+06 | 48381 | 0.0792296 | 0.198765 | 2(Loss) | true |
| simdjson (reflection) | 10027.6 | 0.153851 | 6209.39ms | 631514 | 320 | 2.73229e+06 | 60060.2 | 0.217324 | 0.246753 | 3(Loss) | true |
| simdjson (ondemand) | 9297.42 | 0.683832 | 6383.13ms | 631514 | 30 | 5.88656e+06 | 64777 | 0.280023 | 0.266153 | 4(Loss) | true |
| Glaze | 3463.36 | 0.155492 | 9222.38ms | 631514 | 80 | 5.84897e+06 | 173894 | 0.148716 | 0.714755 | 5(Loss) | true |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2099.46 | 0.178328 | 5594.19ms | 466906 | 1280 | 1.83103e+08 | 212091 | 2.19926 | 1.17903 | 1(Win) | true |
| Jsonifier (two-stage) | 1790.08 | 0.370967 | 6455.83ms | 466906 | 30 | 2.55451e+07 | 248747 | 0.239415 | 1.38284 | 2(Loss) | true |
| simdjson (reflection) | 1764.27 | 0.237767 | 6579.9ms | 466906 | 30 | 1.08032e+07 | 252385 | 0.104097 | 1.40311 | 3(Loss) | true |
| Glaze | 1606.06 | 0.559619 | 7301.4ms | 466906 | 30 | 7.2217e+07 | 277247 | 0.316857 | 1.54131 | 4(Loss) | true |
| simdjson (ondemand) | 1530.92 | 0.349923 | 7584.59ms | 466906 | 30 | 3.10758e+07 | 290856 | 0.0867504 | 1.61702 | 5(Loss) | true |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2597.79 | 0.137421 | 5041.76ms | 466906 | 1280 | 7.1018e+07 | 171405 | 0.0858228 | 0.952864 | 1(Win) | true |
| Jsonifier (two-stage) | 2183.9 | 0.231039 | 6051.45ms | 466906 | 80 | 1.77523e+07 | 203890 | 0.183005 | 1.13349 | 2(Loss) | true |
| simdjson (reflection) | 2050.64 | 0.276904 | 6402.55ms | 466906 | 30 | 1.08457e+07 | 217140 | 0.295248 | 1.20716 | 3(Loss) | true |
| Glaze | 1911.11 | 0.108019 | 6822.4ms | 466906 | 160 | 1.01347e+07 | 232994 | 0.0479342 | 1.29536 | 4(Loss) | true |
| simdjson (ondemand) | 1825.79 | 0.157847 | 7143.92ms | 466906 | 80 | 1.18555e+07 | 243882 | 0.0575306 | 1.35585 | 5(Loss) | true |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17545.8 | 0.249022 | 2733.06ms | 475954 | 320 | 1.32803e+06 | 25869.7 | 0.00608857 | 0.140954 | 1(Win) | true |
| simdjson (reflection) | 12611.9 | 0.0765207 | 3610.66ms | 475954 | 4890 | 3.70881e+06 | 35990.2 | 0.377184 | 0.19614 | 2(Loss) | true |
| Glaze | 6259.86 | 0.220096 | 7320.92ms | 475954 | 160 | 4.07517e+06 | 72510.4 | 0.0514846 | 0.395301 | 3(Loss) | true |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17107.6 | 0.701406 | 2659.24ms | 475954 | 40 | 1.38533e+06 | 26532.4 | 0.193007 | 0.144569 | 1(Win) | true |
| simdjson (reflection) | 12364.7 | 0.121171 | 3599.75ms | 475954 | 1280 | 2.53262e+06 | 36709.7 | 0.0358066 | 0.200052 | 2(Loss) | true |
| Glaze | 6856.47 | 0.381225 | 6389.3ms | 475954 | 160 | 1.01909e+07 | 66201 | 0.451159 | 0.360916 | 3(Loss) | true |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2403.84 | 0.383047 | 6317.99ms | 631514 | 40 | 3.684e+07 | 250540 | 0.0981811 | 1.02976 | 1(Win) | true |
| simdjson (reflection) | 2295.89 | 0.112127 | 6947.4ms | 631514 | 160 | 1.38422e+07 | 262321 | 0.689817 | 1.07822 | 2(Loss) | true |
| Jsonifier (two-stage) | 2247.15 | 0.270631 | 7220.52ms | 631514 | 30 | 1.57826e+07 | 268010 | 0.116624 | 1.10158 | 3(Loss) | true |
| simdjson (ondemand) | 1973.21 | 0.121436 | 8052.2ms | 631514 | 320 | 4.39609e+07 | 305218 | 0.203311 | 1.25457 | 4(Loss) | true |
| Glaze | 1855.65 | 0.193432 | 8424.23ms | 631514 | 160 | 6.30597e+07 | 324555 | 0.298189 | 1.33405 | 5(Loss) | true |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3052.83 | 0.139511 | 5797.86ms | 631514 | 320 | 2.42397e+07 | 197279 | 0.112066 | 0.810861 | 1(Win) | true |
| Jsonifier (two-stage) | 2595.84 | 0.0793868 | 6743.18ms | 631514 | 1280 | 4.34228e+07 | 232009 | 0.410472 | 0.953607 | 2(Loss) | true |
| simdjson (reflection) | 2537.92 | 0.157787 | 6588.06ms | 631514 | 1280 | 1.79457e+08 | 237304 | 0.0995512 | 0.975378 | 3(Loss) | true |
| simdjson (ondemand) | 2371.49 | 0.175318 | 7305.83ms | 631514 | 320 | 6.34345e+07 | 253958 | 0.0161492 | 1.04385 | 4(Loss) | true |
| Glaze | 2099.04 | 0.113696 | 8210.26ms | 631514 | 1280 | 1.36215e+08 | 286920 | 0.336841 | 1.17938 | 5(Loss) | true |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 7791.58 | 0.412558 | 8667.37ms | 716365 | 40 | 5.23416e+06 | 87681.6 | 0.273532 | 0.317634 | 1(Win) | true |
| Glaze | 4294.73 | 0.0613649 | 8191.77ms | 716365 | 1280 | 1.21968e+07 | 159074 | 0.0129223 | 0.576319 | 2(Loss) | true |
| simdjson (reflection) | 590.771 | 0.0838831 | 7398.55ms | 716365 | 160 | 1.50556e+08 | 1.15642e+06 | 0.610299 | 4.19068 | 3(Loss) | true |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8218.52 | 0.0679509 | 8495ms | 716365 | 2560 | 8.16794e+06 | 83126.8 | 0.16804 | 0.301147 | 1(Win) | true |
| Glaze | 4967.5 | 0.119392 | 7037.5ms | 716365 | 2560 | 6.90209e+07 | 137530 | 0.0329671 | 0.498295 | 2(Loss) | true |
| simdjson (reflection) | 572.286 | 0.103948 | 7488.67ms | 716365 | 160 | 2.46374e+08 | 1.19377e+06 | 0.731943 | 4.32607 | 3(Loss) | true |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1178.14 | 0.197087 | 5635.44ms | 532959 | 30 | 2.16884e+07 | 431415 | 1.26953 | 2.10125 | 1(Win) | true |
| simdjson (reflection) | 963.476 | 0.181024 | 6663.78ms | 532959 | 80 | 7.29574e+07 | 527537 | 0.427377 | 2.56947 | 2(Loss) | true |
| Jsonifier (two-stage) | 941.175 | 0.112625 | 6788.62ms | 532959 | 160 | 5.91886e+07 | 540037 | 0.952637 | 2.63037 | 3(Loss) | true |
| simdjson (ondemand) | 914.627 | 0.102736 | 7038.09ms | 532959 | 160 | 5.21512e+07 | 555712 | 0.0792247 | 2.70669 | 4(Loss) | true |
| Glaze | 836.716 | 0.110161 | 7725.16ms | 532959 | 320 | 1.43297e+08 | 607457 | 0.0529021 | 2.95878 | 5(Loss) | true |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1695.07 | 0.435211 | 5445.56ms | 532959 | 30 | 5.10896e+07 | 299851 | 0.148471 | 1.46039 | 1(Win) | true |
| simdjson (reflection) | 1430.67 | 0.0603018 | 5866.46ms | 532959 | 640 | 2.9373e+07 | 355266 | 0.200807 | 1.73037 | 2(Loss) | true |
| simdjson (ondemand) | 1309.82 | 0.286338 | 6368.47ms | 532959 | 40 | 4.93838e+07 | 388046 | 0.489496 | 1.89005 | 3(Loss) | true |
| Jsonifier (two-stage) | 1298.56 | 0.224287 | 6654.54ms | 532959 | 80 | 6.16544e+07 | 391411 | 2.04393 | 1.9064 | 4(Loss) | true |
| Glaze | 1086.85 | 0.190751 | 7477.62ms | 532959 | 80 | 6.36612e+07 | 467654 | 0.0529785 | 2.27778 | 5(Loss) | true |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13130.6 | 0.0782574 | 4095ms | 565748 | 4890 | 5.05631e+06 | 41090.1 | 0.40802 | 0.188389 | 1(Win) | true |
| simdjson (reflection) | 11047.9 | 0.06994 | 4931.49ms | 565748 | 4890 | 5.70485e+06 | 48836.2 | 0.514014 | 0.22393 | 2(Loss) | true |
| Glaze | 4198.86 | 0.0903934 | 6663.87ms | 565748 | 640 | 8.6345e+06 | 128497 | 0.213918 | 0.589402 | 3(Loss) | true |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13168.4 | 0.140953 | 4115.36ms | 565748 | 1280 | 4.26912e+06 | 40972.4 | 0.186716 | 0.187807 | 1(Win) | true |
| simdjson (reflection) | 11049.6 | 0.110308 | 4970.65ms | 565748 | 1280 | 3.71343e+06 | 48828.7 | 0.80975 | 0.223909 | 2(Loss) | true |
| Glaze | 5272.95 | 0.136615 | 5338.87ms | 565748 | 320 | 6.25294e+06 | 102322 | 0.162624 | 0.469333 | 3(Loss) | true |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1344.64 | 0.0786223 | 6408.33ms | 704785 | 160 | 2.47124e+07 | 499864 | 0.0414566 | 1.84109 | 1(Win) | true |
| simdjson (reflection) | 1249.89 | 0.235358 | 7048.24ms | 704785 | 80 | 1.28151e+08 | 537758 | 0.687798 | 1.98066 | 2(Loss) | true |
| simdjson (ondemand) | 1168.56 | 0.0949122 | 7503.88ms | 704785 | 640 | 1.90738e+08 | 575185 | 0.135102 | 2.11853 | 3(Loss) | true |
| Jsonifier (two-stage) | 1111.97 | 0.15294 | 7797.82ms | 704785 | 160 | 1.36737e+08 | 604452 | 0.104878 | 2.22635 | 4(Loss) | true |
| Glaze | 983.36 | 0.0974975 | 8716.1ms | 704785 | 640 | 2.8422e+08 | 683509 | 0.337272 | 2.51757 | 5(Loss) | true |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1905.35 | 0.220876 | 6256.16ms | 704785 | 40 | 2.42842e+07 | 352763 | 0.131257 | 1.29925 | 1(Win) | true |
| simdjson (reflection) | 1800.57 | 0.180469 | 6203.54ms | 704785 | 40 | 1.81533e+07 | 373290 | 0.584471 | 1.37489 | 2(Loss) | true |
| simdjson (ondemand) | 1693.71 | 0.129569 | 6646.21ms | 704785 | 160 | 4.23018e+07 | 396843 | 0.254064 | 1.46162 | 3(Loss) | true |
| Jsonifier (two-stage) | 1461.36 | 0.0721442 | 7458.27ms | 704785 | 640 | 7.04661e+07 | 459938 | 0.194078 | 1.69404 | 4(Loss) | true |
| Glaze | 1273.46 | 0.122695 | 8505.95ms | 704785 | 40 | 1.67747e+07 | 527804 | 0.287149 | 1.94403 | 5(Loss) | true |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5899.03 | 0.173324 | 6651.95ms | 824646 | 320 | 1.7086e+07 | 133317 | 0.0158455 | 0.419595 | 1(Win) | true |
| Glaze | 4066.82 | 0.173404 | 9638.33ms | 824646 | 80 | 8.99564e+06 | 193381 | 0.301112 | 0.608651 | 2(Loss) | true |
| simdjson (reflection) | 489.583 | 0.158382 | 5076.55ms | 824646 | 160 | 1.03566e+09 | 1.60636e+06 | 0.443373 | 5.05672 | 3(Loss) | true |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 6188.98 | 0.0877332 | 6669.67ms | 824646 | 2560 | 3.18174e+07 | 127072 | 0.746857 | 0.399937 | 1(Win) | true |
| Glaze | 4908.73 | 0.108298 | 8293.54ms | 824646 | 640 | 1.9267e+07 | 160213 | 0.0323257 | 0.504261 | 2(Loss) | true |
| simdjson (reflection) | 489.026 | 0.198635 | 5112.64ms | 824646 | 160 | 1.63269e+09 | 1.60818e+06 | 0.32434 | 5.06226 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2762.93 | 0.131598 | 92.2531ms | 2632 | 160 | 228.691 | 908.481 | 0.013073 | 0.869462 | 1(Win) | true |
| Jsonifier (two-stage) | 2500.38 | 0.159577 | 102.655ms | 2632 | 80 | 205.301 | 1003.88 | 0.13466 | 0.962381 | 2(Loss) | true |
| Glaze | 2089.87 | 0.0312055 | 125.197ms | 2632 | 320 | 44.9518 | 1201.07 | 0.299097 | 1.15809 | 3(Loss) | true |
| simdjson (ondemand) | 2076.26 | 0.191361 | 141.683ms | 2632 | 80 | 428.161 | 1208.94 | 0.403837 | 1.16634 | 4(Loss) | true |
| simdjson (reflection) | 1984.05 | 0.649604 | 125.274ms | 2632 | 640 | 43226 | 1265.13 | 0.485125 | 1.22093 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3078.39 | 0.0374695 | 91.7057ms | 2632 | 640 | 59.7393 | 815.384 | 0.113697 | 0.778286 | 1(Win) | true |
| Jsonifier (two-stage) | 2890.29 | 0.169941 | 100.324ms | 2632 | 80 | 174.251 | 868.45 | 0.0143955 | 0.829517 | 2(Loss) | true |
| simdjson (ondemand) | 2489.66 | 0.115049 | 114.154ms | 2632 | 160 | 215.268 | 1008.2 | 0.0968006 | 0.968292 | 3(Loss) | true |
| simdjson (reflection) | 2219.8 | 0.122197 | 122.902ms | 2632 | 80 | 152.74 | 1130.76 | 0.229353 | 1.08917 | 4(Loss) | true |
| Glaze | 2130.34 | 0.10096 | 114.186ms | 2632 | 40 | 56.6026 | 1178.25 | 0.0382068 | 1.13573 | 5(Loss) | true |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14659.1 | 0.0388249 | 20.0716ms | 2632 | 4890 | 21.6116 | 171.23 | 0.0282755 | 0.142341 | 1(Win) | true |
| simdjson (reflection) | 10692.1 | 0.0731788 | 25.9829ms | 2632 | 1280 | 37.7767 | 234.759 | 0.180378 | 0.204533 | 2(Loss) | true |
| Glaze | 4396.64 | 0.0755432 | 59.1376ms | 2632 | 320 | 59.521 | 570.906 | 0.097338 | 0.536517 | 3(Loss) | true |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15698.7 | 0.136061 | 18.6633ms | 2632 | 320 | 15.1447 | 159.891 | 0.095677 | 0.131438 | 1(Win) | true |
| simdjson (reflection) | 11505.1 | 0.0687507 | 24.4413ms | 2632 | 2560 | 57.5951 | 218.17 | 0.136247 | 0.188879 | 2(Loss) | true |
| Glaze | 4835.43 | 0.13041 | 55.3646ms | 2632 | 30 | 13.7483 | 519.1 | 0.122155 | 0.48403 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3135.57 | 0.0573743 | 106.916ms | 3370 | 160 | 55.3327 | 1024.97 | 0.386866 | 0.768978 | 1(Win) | true |
| Jsonifier (two-stage) | 2661.61 | 0.0987376 | 124.161ms | 3370 | 160 | 227.434 | 1207.49 | 0.119709 | 0.908769 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2527.63 | 0.189623 | 130.469ms | 3370 | 30 | 174.397 | 1271.5 | 0.389504 | 0.957428 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 2521.63 | 0.171621 | 130.863ms | 3370 | 80 | 382.759 | 1274.53 | 0.148853 | 0.961076 | 3(Tie) | true |
| Glaze | 2098.34 | 0.0761971 | 159.483ms | 3370 | 30 | 40.8609 | 1531.63 | 0.149941 | 1.15928 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3443.32 | 0.173555 | 102.828ms | 3370 | 30 | 78.723 | 933.367 | 0.250618 | 0.698694 | 1(Win) | true |
| Jsonifier (two-stage) | 2983.28 | 0.202204 | 118.324ms | 3370 | 30 | 142.355 | 1077.3 | 0.182222 | 0.809268 | 2(Loss) | true |
| simdjson (ondemand) | 2918.02 | 0.358528 | 119.252ms | 3370 | 2560 | 39918.1 | 1101.39 | 0.111807 | 0.827146 | 3(Loss) | true |
| simdjson (reflection) | 2756.94 | 0.304208 | 125.584ms | 3370 | 2560 | 32194.8 | 1165.74 | 0.00931454 | 0.875643 | 4(Loss) | true |
| Glaze | 2359.38 | 0.104555 | 140.519ms | 3370 | 160 | 324.548 | 1362.17 | 0.122197 | 1.02878 | 5(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9961.61 | 0.433684 | 38.0293ms | 3643 | 80 | 183.019 | 348.762 | 0.0107535 | 0.229334 | 1(Win) | true |
| Glaze | 4366.36 | 0.120633 | 83.1437ms | 3682 | 30 | 28.2345 | 804.2 | 0.0829669 | 0.548398 | 2(Loss) | true |
| simdjson (reflection) | 551.734 | 0.136139 | 630.97ms | 3643 | 2560 | 188132 | 6296.94 | 0.101026 | 4.46772 | 3(Loss) | true |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17125.5 | 0.172963 | 22.9187ms | 3643 | 160 | 19.6996 | 202.869 | 0.281142 | 0.124827 | 1(Win) | true |
| Glaze | 4757.17 | 0.131323 | 77.5054ms | 3682 | 30 | 28.1885 | 738.133 | 0.0496995 | 0.501313 | 2(Loss) | true |
| simdjson (reflection) | 527.693 | 0.126706 | 662.482ms | 3643 | 40 | 2783.64 | 6583.82 | 0.0241813 | 4.67218 | 3(Loss) | true |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 987.132 | 0.050152 | 489.947ms | 4953 | 40 | 230.369 | 4785.12 | 0.071177 | 2.4933 | 1(Win) | true |
| Jsonifier (two-stage) | 926.25 | 0.0432962 | 546.129ms | 4953 | 40 | 195.003 | 5099.65 | 0.0460604 | 2.65852 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 714.756 | 0.159721 | 673.788ms | 4953 | 2560 | 285223 | 6608.62 | 0.275 | 3.44968 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 713.08 | 0.081811 | 664.936ms | 4953 | 40 | 1174.75 | 6624.15 | 0.270703 | 3.45774 | 3(Tie) | true |
| simdjson (reflection) | 683.674 | 0.150708 | 690.637ms | 4953 | 30 | 3252.62 | 6909.07 | 0.219032 | 3.6068 | 5(Loss) | true |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1173.92 | 0.0566216 | 485.142ms | 4953 | 40 | 207.628 | 4023.75 | 0.0592668 | 2.0946 | 1(Win) | true |
| Jsonifier (two-stage) | 1116.33 | 0.0556079 | 507.871ms | 4953 | 30 | 166.092 | 4231.33 | 0.315685 | 2.20348 | 2(Loss) | true |
| Glaze | 830.341 | 0.0559427 | 652.808ms | 4953 | 80 | 810.218 | 5688.69 | 0.709723 | 2.9677 | 3(Loss) | true |
| simdjson (ondemand) | 810.492 | 0.178517 | 671.796ms | 4953 | 1280 | 138551 | 5828 | 0.00203762 | 3.04018 | 4(Loss) | true |
| simdjson (reflection) | 743.767 | 0.0984819 | 711.402ms | 4953 | 4890 | 191287 | 6350.84 | 0.0417431 | 3.31421 | 5(Loss) | true |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1644.11 | 0.0421645 | 273.771ms | 4630 | 80 | 102.585 | 2685.65 | 0.0130305 | 1.49062 | 1(Win) | true |
| Glaze | 1376.35 | 0.0764363 | 328.226ms | 4630 | 30 | 180.395 | 3208.13 | 0.00935036 | 1.7833 | 2(Loss) | true |
| simdjson (reflection) | 1267.48 | 0.0379342 | 354.629ms | 4630 | 80 | 139.711 | 3483.69 | 0.163528 | 1.93797 | 3(Loss) | true |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1624.96 | 0.0595622 | 274.704ms | 4630 | 40 | 104.779 | 2717.3 | 0.167111 | 1.50776 | 1(Win) | true |
| Glaze | 1456.93 | 0.148318 | 307.426ms | 4630 | 4890 | 98806.6 | 3030.7 | 0.0915927 | 1.68322 | 2(Loss) | true |
| simdjson (reflection) | 1263.66 | 0.0679831 | 349.412ms | 4630 | 30 | 169.289 | 3494.23 | 0.0676848 | 1.94353 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2066.97 | 0.124078 | 560.552ms | 11902 | 4890 | 227025 | 5491.45 | 0.0176752 | 1.1918 | 1(Win) | true |
| Jsonifier | 1997.64 | 0.032435 | 592.015ms | 11902 | 80 | 271.721 | 5682.02 | 0.0664818 | 1.2332 | 2(Loss) | true |
| simdjson (ondemand) | 1624.5 | 0.0865106 | 704.363ms | 11902 | 30 | 1096.12 | 6987.13 | 0.249651 | 1.51822 | 3(Loss) | true |
| simdjson (reflection) | 1601.67 | 0.325609 | 720.643ms | 11902 | 320 | 170387 | 7086.75 | 0.332699 | 1.53978 | 4(Loss) | true |
| Glaze | 1419.5 | 0.150003 | 806.29ms | 11902 | 2560 | 368306 | 7996.2 | 0.464378 | 1.73822 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2436.95 | 0.0305572 | 547.335ms | 11902 | 80 | 162.056 | 4657.71 | 0.18831 | 1.00984 | 1(Win) | true |
| Jsonifier | 2303.7 | 0.0344492 | 565.999ms | 11902 | 40 | 115.24 | 4927.12 | 0.162461 | 1.0686 | 2(Loss) | true |
| simdjson (ondemand) | 1826.62 | 0.057066 | 709.543ms | 11902 | 30 | 377.241 | 6214 | 0.156881 | 1.34965 | 3(Loss) | true |
| simdjson (reflection) | 1790.57 | 0.0938458 | 723.583ms | 11902 | 4890 | 173060 | 6339.12 | 0.317657 | 1.37682 | 4(Loss) | true |
| Glaze | 1593.48 | 0.048383 | 786.462ms | 11902 | 40 | 475.105 | 7123.15 | 0.204313 | 1.54783 | 5(Loss) | true |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4680.93 | 0.0554494 | 309.325ms | 14795 | 40 | 111.743 | 3014.28 | 0.274325 | 0.52425 | 1(Win) | true |
| Glaze | 3216.58 | 0.199038 | 445.38ms | 14795 | 2560 | 195143 | 4386.53 | 0.00792617 | 0.765014 | 2(Loss) | true |
| simdjson (reflection) | 465.792 | 0.204629 | 3024.69ms | 14795 | 320 | 1.22951e+06 | 30291.7 | 0.121215 | 5.31048 | 3(Loss) | true |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4773.96 | 0.0362235 | 306.25ms | 14795 | 80 | 91.6948 | 2955.54 | 0.0131127 | 0.513777 | 1(Win) | true |
| Glaze | 3626.65 | 0.0665229 | 401.958ms | 14795 | 30 | 200.947 | 3890.53 | 0.112364 | 0.677686 | 2(Loss) | true |
| simdjson (reflection) | 470.275 | 0.181685 | 3080.47ms | 14795 | 320 | 950852 | 30002.9 | 0.254845 | 5.25978 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2131.99 | 0.127903 | 146.044ms | 3223 | 40 | 136.01 | 1441.7 | 0.101628 | 1.13883 | 1(Win) | true |
| Jsonifier (two-stage) | 1753.36 | 0.106141 | 180.789ms | 3223 | 160 | 553.936 | 1753.03 | 0.135297 | 1.38948 | 2(Loss) | true |
| Glaze | 1373.72 | 0.0653155 | 228.457ms | 3223 | 320 | 683.455 | 2237.5 | 0.134874 | 1.7804 | 3(Loss) | true |
| simdjson (reflection) | 1331.68 | 0.181257 | 233.588ms | 3223 | 40 | 700.112 | 2308.12 | 0.203574 | 1.83625 | 4(Loss) | true |
| simdjson (ondemand) | 1263.33 | 0.0863503 | 243.582ms | 3223 | 30 | 132.414 | 2433 | 0.0274085 | 1.93688 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2553.32 | 0.213909 | 139.794ms | 3223 | 30 | 198.924 | 1203.8 | 0.27767 | 0.946509 | 1(Win) | true |
| Jsonifier (two-stage) | 2025.81 | 0.193717 | 172.115ms | 3223 | 30 | 259.168 | 1517.27 | 0.043958 | 1.1998 | 2(Loss) | true |
| Glaze | 1532.06 | 0.0342628 | 218.144ms | 3223 | 320 | 151.205 | 2006.25 | 0.243739 | 1.59342 | 3(Loss) | true |
| simdjson (ondemand) | 1509.82 | 0.0452712 | 229.615ms | 3223 | 160 | 135.906 | 2035.81 | 0.0242474 | 1.61786 | 4(Loss) | true |
| simdjson (reflection) | 1468.36 | 0.0597438 | 233.994ms | 3223 | 320 | 500.485 | 2093.28 | 0.0340259 | 1.6637 | 5(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier STATISTICAL TIE | 8681.52 | 0.0924524 | 38.0589ms | 3223 | 320 | 34.2859 | 354.05 | 0.0423849 | 0.263083 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8664.39 | 0.143579 | 38.2072ms | 3223 | 160 | 41.5094 | 354.75 | 0.0634652 | 0.263175 | 1(Tie) | true |
| Glaze | 2529.31 | 0.093604 | 125.056ms | 3223 | 320 | 414.051 | 1215.23 | 0.258285 | 0.956952 | 3(Loss) | true |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10089.9 | 0.0503941 | 33.1752ms | 3223 | 1280 | 30.1659 | 304.63 | 0.189675 | 0.223417 | 1(Win) | true |
| simdjson (reflection) | 9020.53 | 0.434097 | 36.5241ms | 3223 | 4890 | 10698.9 | 340.744 | 0.0930677 | 0.252522 | 2(Loss) | true |
| Glaze | 2725.45 | 0.14144 | 117.285ms | 3223 | 160 | 407.106 | 1127.78 | 0.465458 | 0.886742 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2833.96 | 0.055122 | 200.356ms | 5839 | 160 | 187.698 | 1964.92 | 0.18066 | 0.861145 | 1(Win) | true |
| Jsonifier (two-stage) | 2651.92 | 0.189787 | 217.074ms | 5839 | 30 | 476.441 | 2099.8 | 0.143075 | 0.920694 | 2(Loss) | true |
| simdjson (reflection) | 2274.16 | 0.212043 | 249.262ms | 5839 | 4890 | 131824 | 2448.6 | 0.165284 | 1.07521 | 3(Loss) | true |
| simdjson (ondemand) | 2250.81 | 0.0769123 | 255.286ms | 5839 | 30 | 108.621 | 2474 | 0.161943 | 1.08752 | 4(Loss) | true |
| Glaze | 1745.93 | 0.0495423 | 322.796ms | 5839 | 80 | 199.739 | 3189.41 | 0.041918 | 1.4058 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3392.93 | 0.056212 | 197.38ms | 5839 | 160 | 136.177 | 1641.21 | 0.112975 | 0.717932 | 1(Win) | true |
| Jsonifier (two-stage) | 3117.87 | 0.196589 | 217.036ms | 5839 | 4890 | 60282.3 | 1786 | 0.159848 | 0.781841 | 2(Loss) | true |
| simdjson (ondemand) | 2522.35 | 0.325776 | 247.483ms | 5839 | 1280 | 66208.6 | 2207.66 | 0.00152166 | 0.969465 | 3(Loss) | true |
| simdjson (reflection) | 2480.95 | 0.37613 | 247.707ms | 5839 | 1280 | 91228 | 2244.51 | 0.135723 | 0.985531 | 4(Loss) | true |
| Glaze | 1986.22 | 0.113321 | 302.453ms | 5839 | 30 | 302.806 | 2803.57 | 0.293343 | 1.23459 | 5(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9918.26 | 0.0764895 | 70.0441ms | 6938 | 160 | 41.6602 | 667.112 | 0.0580524 | 0.239217 | 1(Win) | true |
| Glaze | 3703.62 | 0.197014 | 183.967ms | 6960 | 4890 | 60963.6 | 1792.19 | 0.293916 | 0.658266 | 2(Loss) | true |
| simdjson (reflection) | 532.943 | 0.0954235 | 1246.22ms | 6938 | 4890 | 686321 | 12415.2 | 0.103242 | 4.63551 | 3(Loss) | true |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 11548.9 | 0.0879146 | 59.5952ms | 6938 | 160 | 40.5908 | 572.919 | 0.092813 | 0.204223 | 1(Win) | true |
| Glaze | 4175.29 | 0.189523 | 161.897ms | 6960 | 4890 | 44389.4 | 1589.73 | 0.0596963 | 0.582936 | 2(Loss) | true |
| simdjson (reflection) | 537.714 | 0.0715266 | 1246.31ms | 6938 | 4890 | 378800 | 12305 | 0.00198397 | 4.59426 | 3(Loss) | true |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2179.09 | 0.547773 | 214.537ms | 4857 | 640 | 86769.2 | 2125.65 | 0.117086 | 1.12146 | 1(Win) | true |
| Jsonifier (two-stage) | 1811.14 | 0.111365 | 261.651ms | 4857 | 30 | 243.362 | 2557.5 | 0.272958 | 1.35183 | 2(Loss) | true |
| Glaze | 1701.19 | 0.134893 | 280.213ms | 4857 | 40 | 539.6 | 2722.8 | 0.0514441 | 1.44129 | 3(Loss) | true |
| simdjson (reflection) | 1586.06 | 0.0833634 | 292.996ms | 4857 | 80 | 474.173 | 2920.44 | 0.00898757 | 1.54576 | 4(Loss) | true |
| simdjson (ondemand) | 1337.86 | 0.0895548 | 351.633ms | 4857 | 40 | 384.551 | 3462.25 | 0.0601366 | 1.83569 | 5(Loss) | true |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2851.4 | 0.137356 | 184.493ms | 4857 | 30 | 149.361 | 1624.47 | 0.143431 | 0.8536 | 1(Win) | true |
| Jsonifier (two-stage) | 2341.49 | 0.161936 | 226.652ms | 4857 | 40 | 410.487 | 1978.22 | 0.289403 | 1.04343 | 2(Loss) | true |
| Glaze | 2115.74 | 0.106146 | 239.928ms | 4857 | 30 | 162.01 | 2189.3 | 0.120137 | 1.15588 | 3(Loss) | true |
| simdjson (reflection) | 1811 | 0.178816 | 276.991ms | 4857 | 30 | 627.528 | 2557.7 | 0.0169452 | 1.35235 | 4(Loss) | true |
| simdjson (ondemand) | 1564.7 | 0.0979063 | 322.735ms | 4857 | 40 | 336.01 | 2960.3 | 0.0822665 | 1.5671 | 5(Loss) | true |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13436.8 | 0.228269 | 37.0559ms | 4857 | 40 | 24.7686 | 344.725 | 0.366363 | 0.169935 | 1(Win) | true |
| simdjson (reflection) | 8915.31 | 0.371617 | 54.6086ms | 4857 | 4890 | 18229 | 519.555 | 0.168893 | 0.263139 | 2(Loss) | true |
| Glaze | 3750.51 | 0.0991055 | 125.996ms | 4857 | 320 | 479.403 | 1235.03 | 0.130734 | 0.645701 | 3(Loss) | true |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 14214 | 0.173433 | 35.5898ms | 4857 | 80 | 25.5538 | 325.875 | 0.114943 | 0.159569 | 1(Win) | true |
| simdjson (reflection) | 10256.9 | 0.138389 | 47.8467ms | 4857 | 160 | 62.4931 | 451.6 | 0.0470771 | 0.226849 | 2(Loss) | true |
| Glaze | 4379.14 | 0.0670359 | 109.458ms | 4857 | 640 | 321.776 | 1057.74 | 0.317719 | 0.550853 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2514.66 | 0.0506159 | 257.2ms | 6701 | 160 | 264.736 | 2541.32 | 0.168996 | 0.973732 | 1(Win) | true |
| Jsonifier (two-stage) | 2243.31 | 0.288169 | 290.947ms | 6701 | 1280 | 86259.1 | 2848.73 | 0.0436682 | 1.09321 | 2(Loss) | true |
| simdjson (reflection) | 2194.61 | 0.0736068 | 300.515ms | 6701 | 80 | 367.528 | 2911.94 | 0.488257 | 1.1184 | 3(Loss) | true |
| Glaze | 1825.97 | 0.14726 | 355.676ms | 6701 | 4890 | 129888 | 3499.82 | 0.360966 | 1.34495 | 4(Loss) | true |
| simdjson (ondemand) | 1795.61 | 0.278133 | 360.81ms | 6701 | 1280 | 125420 | 3558.99 | 0.0365625 | 1.36817 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3065.59 | 0.0563248 | 232.114ms | 6701 | 80 | 110.291 | 2084.61 | 0.0185851 | 0.797187 | 1(Win) | true |
| Jsonifier (two-stage) | 2661.53 | 0.219856 | 266.983ms | 6701 | 2560 | 71340.3 | 2401.09 | 0.11812 | 0.919499 | 2(Loss) | true |
| simdjson (reflection) | 2418.91 | 0.066285 | 287.278ms | 6701 | 80 | 245.336 | 2641.93 | 0.197214 | 1.01282 | 3(Loss) | true |
| Glaze | 2333.18 | 0.156824 | 302.139ms | 6701 | 30 | 553.517 | 2739 | 0.13369 | 1.05095 | 4(Loss) | true |
| simdjson (ondemand) | 2158.24 | 0.0840482 | 320.414ms | 6701 | 80 | 495.481 | 2961.01 | 0.0434628 | 1.1375 | 5(Loss) | true |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10613.9 | 0.0980137 | 69.3746ms | 7376 | 160 | 67.5125 | 662.744 | 0.170401 | 0.223539 | 1(Win) | true |
| Glaze | 3917.88 | 0.121418 | 184.303ms | 7376 | 160 | 760.373 | 1795.44 | 0.270094 | 0.622099 | 2(Loss) | true |
| simdjson (reflection) | 524.927 | 0.109122 | 1399.91ms | 7376 | 40 | 8553.13 | 13400.5 | 0.0683898 | 4.7065 | 3(Loss) | true |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13626.4 | 0.111616 | 55.228ms | 7376 | 160 | 53.1189 | 516.225 | 0.162499 | 0.172091 | 1(Win) | true |
| Glaze | 4437.11 | 0.100231 | 165.28ms | 7376 | 30 | 75.7471 | 1585.33 | 0.0210217 | 0.548454 | 2(Loss) | true |
| simdjson (reflection) | 529.704 | 0.142372 | 1333.88ms | 7376 | 2560 | 915088 | 13279.7 | 0.101683 | 4.66445 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2372.44 | 0.191287 | 68.8445ms | 1691 | 40 | 67.6282 | 679.75 | 0.0564251 | 1.00201 | 1(Win) | true |
| Glaze | 1956.05 | 0.287439 | 86.0522ms | 1691 | 4890 | 27461.7 | 824.448 | 0.0618165 | 1.22249 | 2(Loss) | true |
| Jsonifier (two-stage) | 1825.24 | 0.280707 | 91.0358ms | 1691 | 30 | 184.533 | 883.533 | 0.124345 | 1.31658 | 3(Loss) | true |
| simdjson (reflection) | 1792.79 | 0.105026 | 90.6969ms | 1691 | 160 | 142.804 | 899.525 | 0.00416904 | 1.33794 | 4(Loss) | true |
| simdjson (ondemand) | 1679.6 | 0.0905217 | 99.1573ms | 1691 | 80 | 60.4329 | 960.15 | 0.257109 | 1.43351 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3297.88 | 0.183787 | 56.4588ms | 1691 | 40 | 32.3077 | 489 | 0.0409165 | 0.708797 | 1(Win) | true |
| Jsonifier (two-stage) | 2339.57 | 0.391763 | 78.6042ms | 1691 | 30 | 218.769 | 689.3 | 0.0822766 | 1.01727 | 2(Loss) | true |
| Glaze | 2286.88 | 0.0412277 | 77.9709ms | 1691 | 640 | 54.0954 | 705.181 | 0.0389819 | 1.04104 | 3(Loss) | true |
| simdjson (ondemand) | 2195.63 | 0.0746208 | 81.7502ms | 1691 | 160 | 48.0627 | 734.487 | 0.132922 | 1.08538 | 4(Loss) | true |
| simdjson (reflection) | 2112.97 | 0.305498 | 89.622ms | 1691 | 4890 | 26584.5 | 763.222 | 0.200752 | 1.12813 | 5(Loss) | true |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13985.1 | 0.117425 | 16.1727ms | 1996 | 1280 | 32.6982 | 136.112 | 0.135067 | 0.141137 | 1(Win) | true |
| simdjson (reflection) | 12167.3 | 0.185239 | 18.2408ms | 1996 | 320 | 26.8749 | 156.447 | 0.262357 | 0.168149 | 2(Loss) | true |
| Glaze | 5863.02 | 0.081564 | 37.8788ms | 1996 | 1280 | 89.7607 | 324.668 | 0.773848 | 0.387323 | 3(Loss) | true |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16206.3 | 0.151623 | 14.3185ms | 1996 | 640 | 20.2986 | 117.456 | 0.233583 | 0.117713 | 1(Win) | true |
| simdjson (reflection) | 14050.7 | 0.0547604 | 16.1757ms | 1996 | 4890 | 26.9134 | 135.476 | 0.0166672 | 0.140872 | 2(Loss) | true |
| Glaze | 6574.61 | 0.0858571 | 31.9175ms | 1996 | 320 | 19.7735 | 289.528 | 0.0334708 | 0.341513 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2402.48 | 0.090259 | 87.693ms | 2158 | 320 | 191.3 | 856.628 | 0.445944 | 0.997576 | 1(Win) | true |
| simdjson (ondemand) | 2244.26 | 0.080988 | 97.7926ms | 2158 | 320 | 176.501 | 917.019 | 0.471808 | 1.07162 | 2(Loss) | true |
| simdjson (reflection) | 2187.69 | 0.286275 | 93.0266ms | 2158 | 30 | 217.582 | 940.733 | 0.070917 | 1.09756 | 3(Loss) | true |
| Jsonifier (two-stage) | 2124.43 | 0.0833207 | 101.135ms | 2158 | 160 | 104.242 | 968.744 | 0.663317 | 1.13396 | 4(Loss) | true |
| Glaze | 2072.19 | 0.209158 | 103.006ms | 2158 | 30 | 129.454 | 993.167 | 0.438227 | 1.15982 | 5(Loss) | true |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3252.72 | 0.0576213 | 71.6761ms | 2158 | 320 | 42.5328 | 632.709 | 0.0538649 | 0.728784 | 1(Win) | true |
| simdjson (ondemand) | 2760.32 | 0.159488 | 82.1695ms | 2158 | 40 | 56.5583 | 745.575 | 0.0346369 | 0.863241 | 2(Loss) | true |
| simdjson (reflection) | 2570.82 | 0.254086 | 132.119ms | 2158 | 30 | 124.12 | 800.533 | 0.166834 | 0.931248 | 3(Loss) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2543.21 | 0.242814 | 91.1078ms | 2158 | 40 | 154.435 | 809.225 | 0.578987 | 0.942389 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2537.8 | 0.20681 | 88.1472ms | 2158 | 40 | 112.51 | 810.95 | 0.170873 | 0.943316 | 4(Tie) | true |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15177.6 | 0.0548234 | 20.6001ms | 2866 | 1280 | 12.4763 | 180.083 | 0.239765 | 0.138481 | 1(Win) | true |
| Glaze | 4286.41 | 0.163476 | 66.9305ms | 2866 | 40 | 43.4641 | 637.65 | 0.117758 | 0.552922 | 2(Loss) | true |
| simdjson (reflection) | 597.945 | 0.0571586 | 462.452ms | 2866 | 80 | 546.113 | 4571.04 | 0.0144955 | 4.11554 | 3(Loss) | true |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17444.2 | 0.121258 | 18.3301ms | 2866 | 640 | 23.1021 | 156.684 | 0.103604 | 0.117178 | 1(Win) | true |
| Glaze | 5311.16 | 0.0373858 | 54.4254ms | 2866 | 1280 | 47.3804 | 514.62 | 0.205433 | 0.441512 | 2(Loss) | true |
| simdjson (reflection) | 588.355 | 0.0753092 | 462.736ms | 2866 | 40 | 489.587 | 4645.55 | 0.0226074 | 4.1837 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2356.15 | 0.0668178 | 180.384ms | 4390 | 160 | 225.542 | 1776.89 | 0.221027 | 1.03446 | 1(Win) | true |
| Jsonifier (two-stage) | 1969.11 | 0.169953 | 219.711ms | 4390 | 40 | 522.285 | 2126.15 | 0.171378 | 1.24149 | 2(Loss) | true |
| Glaze | 1602.99 | 0.3022 | 261.276ms | 4390 | 30 | 1868.87 | 2611.77 | 0.193618 | 1.52742 | 3(Loss) | true |
| simdjson (reflection) | 1457.22 | 0.168343 | 289.796ms | 4390 | 4890 | 114388 | 2873.03 | 0.168233 | 1.68309 | 4(Loss) | true |
| simdjson (ondemand) | 1323.68 | 0.0991263 | 317.654ms | 4390 | 40 | 393.189 | 3162.88 | 0.199848 | 1.85404 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2569.43 | 0.10122 | 180.3ms | 4390 | 80 | 217.61 | 1629.4 | 0.201399 | 0.947437 | 1(Win) | true |
| Jsonifier (two-stage) | 2092.93 | 0.665121 | 218.71ms | 4390 | 640 | 113292 | 2000.37 | 0.0380544 | 1.16738 | 2(Loss) | true |
| Glaze | 1843.52 | 0.248584 | 243.864ms | 4390 | 320 | 10198.3 | 2271 | 0.27897 | 1.3266 | 3(Loss) | true |
| simdjson (reflection) | 1540.49 | 0.167039 | 286.017ms | 4390 | 4890 | 100776 | 2717.72 | 0.230494 | 1.59035 | 4(Loss) | true |
| simdjson (ondemand) | 1433.66 | 0.135697 | 309.958ms | 4390 | 30 | 471.082 | 2920.23 | 0.119997 | 1.71081 | 5(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12993.4 | 0.105698 | 35.3618ms | 4390 | 160 | 18.5583 | 322.212 | 0.034927 | 0.17422 | 1(Win) | true |
| simdjson (reflection) | 11429.6 | 0.100946 | 39.6437ms | 4390 | 320 | 43.7517 | 366.297 | 0.041821 | 0.200532 | 2(Loss) | true |
| Glaze | 3440.74 | 0.112885 | 135.042ms | 4390 | 160 | 301.87 | 1216.78 | 0.132859 | 0.703618 | 3(Loss) | true |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13884.3 | 0.0722537 | 32.8358ms | 4390 | 320 | 15.1898 | 301.538 | 0.0931851 | 0.162097 | 1(Win) | true |
| simdjson (reflection) | 12190.6 | 0.11423 | 37.074ms | 4390 | 160 | 24.6242 | 343.431 | 0.0127375 | 0.187127 | 2(Loss) | true |
| Glaze | 3671.3 | 0.235768 | 117.353ms | 4390 | 30 | 216.861 | 1140.37 | 0.0876143 | 0.657601 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3704.61 | 0.0837225 | 246.403ms | 9378 | 30 | 122.557 | 2414.17 | 0.291862 | 0.661033 | 1(Win) | true |
| Jsonifier (two-stage) | 3285.44 | 0.261082 | 276.247ms | 9378 | 2560 | 129308 | 2722.18 | 0.135127 | 0.746136 | 2(Loss) | true |
| simdjson (reflection) | 2864.83 | 0.0911767 | 326.853ms | 9378 | 40 | 324.079 | 3121.85 | 0.201675 | 0.856542 | 3(Loss) | true |
| simdjson (ondemand) | 2612.99 | 0.108543 | 345.194ms | 9378 | 30 | 414.064 | 3422.73 | 0.0379669 | 0.940211 | 4(Loss) | true |
| Glaze | 2563.07 | 0.238322 | 355.919ms | 9378 | 1280 | 88519.4 | 3489.39 | 0.0302347 | 0.95852 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4008.36 | 0.0592247 | 238.538ms | 9378 | 80 | 139.696 | 2231.22 | 0.101858 | 0.610171 | 1(Win) | true |
| Jsonifier (two-stage) | 3491.94 | 0.249439 | 272.472ms | 9378 | 30 | 1224.44 | 2561.2 | 0.353948 | 0.701329 | 2(Loss) | true |
| simdjson (reflection) | 3060.88 | 0.061735 | 314.127ms | 9378 | 80 | 260.304 | 2921.89 | 0.0577871 | 0.801538 | 3(Loss) | true |
| simdjson (ondemand) | 2861.44 | 0.227218 | 327.192ms | 9378 | 2560 | 129116 | 3125.55 | 0.0951926 | 0.857765 | 4(Loss) | true |
| Glaze | 2696.96 | 0.215158 | 354.981ms | 9378 | 2560 | 130324 | 3316.16 | 0.144466 | 0.91046 | 5(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20996.1 | 0.161658 | 60.0485ms | 11521 | 40 | 28.6256 | 523.3 | 0.031839 | 0.11193 | 1(Win) | true |
| Glaze | 5072.15 | 0.0905226 | 224.092ms | 11521 | 40 | 153.805 | 2166.2 | 0.0323251 | 0.481644 | 2(Loss) | true |
| simdjson (reflection) | 559.481 | 0.216211 | 2001.46ms | 11521 | 320 | 576918 | 19638.4 | 0.147681 | 4.41914 | 3(Loss) | true |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 22792.3 | 0.0390393 | 52.0251ms | 11521 | 1280 | 45.3333 | 482.061 | 0.0827213 | 0.102545 | 1(Win) | true |
| Glaze | 6042.24 | 0.0462665 | 186.418ms | 11521 | 160 | 113.25 | 1818.41 | 0.0391979 | 0.403711 | 2(Loss) | true |
| simdjson (reflection) | 569.006 | 0.0679623 | 1957.15ms | 11521 | 30 | 5166.59 | 19309.6 | 0.0777936 | 4.34521 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2843.68 | 0.0538629 | 154.254ms | 4669 | 80 | 56.9057 | 1565.83 | 0.0511174 | 0.855263 | 1(Win) | true |
| Jsonifier (two-stage) | 2465.59 | 0.662019 | 182.588ms | 4669 | 1280 | 182961 | 1805.94 | 0.00510442 | 0.988843 | 2(Loss) | true |
| simdjson (reflection) | 1672.36 | 0.0695531 | 278.913ms | 4669 | 80 | 274.354 | 2662.53 | 0.268321 | 1.46598 | 3(Loss) | true |
| Glaze | 1630.08 | 0.235031 | 278.002ms | 4669 | 2560 | 105517 | 2731.59 | 0.0662398 | 1.50363 | 4(Loss) | true |
| simdjson (ondemand) | 1335.55 | 0.246144 | 339.303ms | 4669 | 1280 | 86201.7 | 3333.99 | 0.0421849 | 1.83868 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3063.09 | 0.0259047 | 150.464ms | 4669 | 320 | 45.3769 | 1453.67 | 0.0109649 | 0.792763 | 1(Win) | true |
| Jsonifier (two-stage) | 2644.91 | 0.148909 | 173.767ms | 4669 | 30 | 188.534 | 1683.5 | 0.0791374 | 0.921054 | 2(Loss) | true |
| Glaze | 1777.65 | 0.0740609 | 261.863ms | 4669 | 80 | 275.311 | 2504.82 | 0.102696 | 1.37766 | 3(Loss) | true |
| simdjson (reflection) | 1552.05 | 0.0761046 | 311.763ms | 4669 | 40 | 190.687 | 2868.93 | 0.265652 | 1.57913 | 4(Loss) | true |
| simdjson (ondemand) | 1447.58 | 0.1738 | 311.961ms | 4669 | 4890 | 139757 | 3075.97 | 0.0499515 | 1.69551 | 5(Loss) | true |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16095.9 | 0.0762879 | 30.302ms | 4669 | 640 | 28.5042 | 276.636 | 0.0853609 | 0.13893 | 1(Win) | true |
| simdjson (reflection) | 10806.2 | 0.205074 | 43.7041ms | 4669 | 40 | 28.5615 | 412.05 | 0.0283217 | 0.214216 | 2(Loss) | true |
| Glaze | 1950.72 | 0.173218 | 231.636ms | 4669 | 40 | 625.323 | 2282.6 | 0.17115 | 1.25457 | 3(Loss) | true |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 17182 | 0.290986 | 28.497ms | 4669 | 40 | 22.7462 | 259.15 | 0.0321668 | 0.1293 | 1(Win) | true |
| simdjson (reflection) | 13052.3 | 0.120426 | 36.5361ms | 4669 | 160 | 27.0044 | 341.144 | 0.159645 | 0.174108 | 2(Loss) | true |
| Glaze | 2120.61 | 0.236653 | 214.421ms | 4669 | 30 | 740.754 | 2099.73 | 0.0826184 | 1.15232 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3738.61 | 0.0369799 | 201.839ms | 7932 | 160 | 89.5767 | 2023.36 | 0.253625 | 0.653163 | 1(Win) | true |
| Jsonifier (two-stage) | 3677.46 | 0.117935 | 217.629ms | 7932 | 30 | 176.552 | 2057 | 0.586797 | 0.66462 | 2(Loss) | true |
| simdjson (reflection) | 2552.14 | 0.110366 | 304.867ms | 7932 | 30 | 321.034 | 2964 | 0.0561987 | 0.961498 | 3(Loss) | true |
| Glaze | 2156.63 | 0.0594257 | 390.746ms | 7932 | 40 | 173.789 | 3507.57 | 0.0144945 | 1.13911 | 4(Loss) | true |
| simdjson (ondemand) | 2096.8 | 0.0782689 | 385.316ms | 7932 | 30 | 239.195 | 3607.67 | 0.0184758 | 1.17181 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3893.5 | 0.0784956 | 196.833ms | 7932 | 30 | 69.7747 | 1942.87 | 0.0137235 | 0.62661 | 1(Win) | true |
| Jsonifier (two-stage) | 3855.92 | 0.10713 | 204.79ms | 7932 | 30 | 132.51 | 1961.8 | 0.210248 | 0.633056 | 2(Loss) | true |
| simdjson (reflection) | 2616.92 | 0.228071 | 299.432ms | 7932 | 2560 | 111267 | 2890.63 | 0.0607936 | 0.936331 | 3(Loss) | true |
| simdjson (ondemand) | 2279.23 | 0.087365 | 336.781ms | 7932 | 40 | 336.297 | 3318.9 | 0.0723654 | 1.0775 | 4(Loss) | true |
| Glaze | 2266.41 | 0.189151 | 344.954ms | 7932 | 2560 | 102034 | 3337.68 | 0.12214 | 1.08288 | 5(Loss) | true |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 13362.4 | 0.0865105 | 68.3866ms | 9249 | 320 | 104.354 | 660.1 | 0.0529942 | 0.177659 | 1(Win) | true |
| Glaze | 3454.43 | 0.199064 | 262.769ms | 9249 | 30 | 775.076 | 2553.4 | 0.0130562 | 0.708945 | 2(Loss) | true |
| simdjson (reflection) | 518.484 | 0.0625015 | 1721.44ms | 9249 | 4890 | 552852 | 17012.2 | 0.227919 | 4.76759 | 3(Loss) | true |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15443.9 | 0.285025 | 60.386ms | 9249 | 30 | 79.4989 | 571.133 | 0.0524996 | 0.152539 | 1(Win) | true |
| Glaze | 3575.21 | 0.289982 | 248.586ms | 9249 | 1280 | 65514.5 | 2467.14 | 0.363356 | 0.684965 | 2(Loss) | true |
| simdjson (reflection) | 517.676 | 0.219571 | 1731.04ms | 9249 | 320 | 447890 | 17038.7 | 0.269451 | 4.7753 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 979.881 | 0.0415909 | 447.349ms | 4604 | 160 | 555.7 | 4480.87 | 0.757927 | 2.51087 | 1(Win) | true |
| Jsonifier (two-stage) | 859.879 | 0.100976 | 538.63ms | 4604 | 40 | 1063.39 | 5106.2 | 0.164122 | 2.86357 | 2(Loss) | true |
| simdjson (reflection) | 665.163 | 0.162039 | 668.277ms | 4604 | 2560 | 292882 | 6600.97 | 0.0162888 | 3.70681 | 3(Loss) | true |
| Glaze | 658.428 | 0.171344 | 673.827ms | 4604 | 2560 | 334222 | 6668.49 | 0.091064 | 3.74498 | 4(Loss) | true |
| simdjson (ondemand) | 600.916 | 0.0818766 | 761.869ms | 4604 | 40 | 1431.6 | 7306.7 | 0.0460977 | 4.104 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1201.64 | 0.303038 | 441.138ms | 4604 | 1280 | 156937 | 3653.93 | 0.0134505 | 2.04502 | 1(Win) | true |
| Jsonifier (two-stage) | 1036.47 | 0.135378 | 499.016ms | 4604 | 40 | 1315.56 | 4236.23 | 0.0242019 | 2.37284 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 744.614 | 0.162463 | 673.079ms | 4604 | 30 | 2753.21 | 5896.63 | 0.14209 | 3.31001 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 743.549 | 0.135439 | 674.798ms | 4604 | 4890 | 312786 | 5905.08 | 0.190177 | 3.31451 | 3(Tie) | true |
| simdjson (ondemand) | 638.445 | 0.100519 | 773.296ms | 4604 | 4890 | 233685 | 6877.2 | 0.114769 | 3.86262 | 5(Loss) | true |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2731.17 | 0.0795048 | 178.117ms | 4918 | 40 | 74.5635 | 1717.28 | 0.0538354 | 0.891856 | 1(Win) | true |
| simdjson (reflection) | 1495.05 | 0.0435691 | 319.063ms | 4918 | 40 | 74.7276 | 3137.12 | 0.0459339 | 1.64189 | 2(Loss) | true |
| Glaze | 1038.18 | 0.0563912 | 429.661ms | 4604 | 40 | 227.512 | 4229.23 | 0.182992 | 2.36928 | 3(Loss) | true |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2758.34 | 0.0619139 | 174.026ms | 4918 | 80 | 88.6644 | 1700.36 | 0.0947429 | 0.883055 | 1(Win) | true |
| simdjson (reflection) | 1507.8 | 0.0674627 | 313.842ms | 4918 | 30 | 132.11 | 3110.6 | 0.0343031 | 1.62792 | 2(Loss) | true |
| Glaze | 1089.13 | 0.0528629 | 410.028ms | 4604 | 80 | 363.334 | 4031.41 | 0.0747816 | 2.25833 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3010.92 | 0.413118 | 578.95ms | 18245 | 320 | 182385 | 5778.9 | 0.117693 | 0.81844 | 1(Win) | true |
| Jsonifier | 2954.74 | 0.0886046 | 625.067ms | 18245 | 30 | 816.737 | 5888.77 | 0.193396 | 0.834406 | 2(Loss) | true |
| simdjson (reflection) | 2365.8 | 0.453031 | 747.723ms | 18245 | 160 | 177627 | 7354.72 | 0.16266 | 1.04272 | 3(Loss) | true |
| simdjson (ondemand) | 2142.97 | 0.124132 | 822.415ms | 18245 | 4890 | 496740 | 8119.47 | 0.283841 | 1.1515 | 4(Loss) | true |
| Glaze | 1817.97 | 0.0424755 | 977.089ms | 18245 | 40 | 661.077 | 9571 | 0.118968 | 1.35796 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 3518.15 | 0.162214 | 581.013ms | 18245 | 2560 | 164769 | 4945.72 | 0.325985 | 0.69977 | 1(Win) | true |
| Jsonifier | 3188.38 | 0.0689348 | 619.968ms | 18245 | 40 | 566.09 | 5457.25 | 0.144053 | 0.77255 | 2(Loss) | true |
| simdjson (reflection) | 2681.4 | 0.222809 | 752.582ms | 18245 | 40 | 8361.61 | 6489.07 | 0.353763 | 0.919577 | 3(Loss) | true |
| simdjson (ondemand) | 2348.64 | 0.14294 | 844.976ms | 18245 | 2560 | 287081 | 7408.47 | 0.0607729 | 1.05043 | 4(Loss) | true |
| Glaze | 1995.46 | 0.225018 | 943.745ms | 18245 | 1280 | 492773 | 8719.71 | 0.294542 | 1.23578 | 5(Loss) | true |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8779.94 | 0.0373012 | 272.828ms | 24893 | 160 | 162.756 | 2703.87 | 0.211056 | 0.279233 | 1(Win) | true |
| Glaze | 3582.7 | 0.0714525 | 672.437ms | 24579 | 40 | 874.182 | 6542.65 | 0.152356 | 0.688155 | 2(Loss) | true |
| simdjson (reflection) | 549.266 | 0.37424 | 4319.11ms | 24893 | 80 | 2.09305e+06 | 43221 | 0.140929 | 4.50474 | 3(Loss) | true |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8775.54 | 0.0763841 | 277.707ms | 24893 | 40 | 170.794 | 2705.22 | 0.495641 | 0.279288 | 1(Win) | true |
| Glaze | 3983.61 | 0.0467213 | 596.535ms | 24579 | 40 | 302.318 | 5884.2 | 0.0771019 | 0.618736 | 2(Loss) | true |
| simdjson (reflection) | 544.001 | 0.180984 | 4340.63ms | 24893 | 320 | 1.99612e+06 | 43639.3 | 0.185656 | 4.54841 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1299.32 | 0.0357341 | 93.5968ms | 1219 | 320 | 32.7106 | 894.719 | 0.395898 | 1.84802 | 1(Win) | true |
| Jsonifier (two-stage) | 1272.84 | 0.122366 | 100.511ms | 1219 | 30 | 37.4713 | 913.333 | 0.0729395 | 1.88121 | 2(Loss) | true |
| Glaze | 849.057 | 0.0833179 | 140.632ms | 1219 | 160 | 208.224 | 1369.2 | 0.0401856 | 2.85878 | 3(Loss) | true |
| simdjson (ondemand) | 843.287 | 0.0624197 | 147.586ms | 1219 | 160 | 118.473 | 1378.57 | 0.231298 | 2.88286 | 4(Loss) | true |
| simdjson (reflection) | 809.892 | 0.0793607 | 146.71ms | 1219 | 160 | 207.628 | 1435.41 | 0.0400421 | 3.00299 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1499.11 | 0.059205 | 86.354ms | 1219 | 320 | 67.4542 | 775.481 | 0.0136993 | 1.59611 | 1(Win) | true |
| Jsonifier (two-stage) | 1375.82 | 0.0497788 | 91.2541ms | 1219 | 320 | 56.6134 | 844.969 | 0.166704 | 1.74396 | 2(Loss) | true |
| Glaze | 1128.49 | 0.17334 | 120.311ms | 1219 | 30 | 95.6609 | 1030.17 | 0.129262 | 2.13711 | 3(Loss) | true |
| simdjson (ondemand) | 1071.43 | 0.0613171 | 121.592ms | 1219 | 320 | 141.642 | 1085.03 | 0.0253386 | 2.25635 | 4(Loss) | true |
| simdjson (reflection) | 902.926 | 0.256364 | 140.424ms | 1219 | 4890 | 53275.4 | 1287.51 | 0.182946 | 2.686 | 5(Loss) | true |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1838.64 | 0.0808349 | 67.7768ms | 1251 | 80 | 22.0095 | 648.875 | 0.0423631 | 1.29568 | 1(Win) | true |
| simdjson (reflection) | 1382.1 | 0.32091 | 90.577ms | 1251 | 2560 | 19644.6 | 863.213 | 0.146945 | 1.73776 | 2(Loss) | true |
| Glaze | 1159.66 | 0.0678272 | 100.464ms | 1181 | 40 | 17.3583 | 971.225 | 0.124259 | 2.07593 | 3(Loss) | true |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1879.45 | 0.0317885 | 67.379ms | 1251 | 640 | 26.0598 | 634.784 | 0.0152634 | 1.26466 | 1(Win) | true |
| simdjson (reflection) | 1375.79 | 0.0682463 | 88.5525ms | 1251 | 80 | 28.0196 | 867.175 | 0.0201845 | 1.74517 | 2(Loss) | true |
| Glaze | 1176.47 | 0.0423719 | 98.7206ms | 1181 | 160 | 26.3276 | 957.344 | 0.0568301 | 2.04639 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2074.68 | 0.0364045 | 101.873ms | 2157 | 320 | 41.6925 | 991.516 | 0.0324524 | 1.16 | 1(Win) | true |
| Jsonifier | 1812.43 | 0.0316769 | 117.224ms | 2157 | 320 | 41.3634 | 1134.98 | 0.136105 | 1.33478 | 2(Loss) | true |
| simdjson (ondemand) | 1390.07 | 0.190914 | 150.529ms | 2157 | 30 | 239.454 | 1479.83 | 0.0721322 | 1.7474 | 3(Loss) | true |
| simdjson (reflection) | 1346.3 | 0.0524803 | 153.857ms | 2157 | 320 | 205.759 | 1527.94 | 0.127786 | 1.80666 | 4(Loss) | true |
| Glaze | 1306.23 | 0.322401 | 160.828ms | 2157 | 2560 | 65992.4 | 1574.82 | 0.0554815 | 1.86354 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 2294.31 | 0.0901683 | 98.7434ms | 2157 | 40 | 26.1436 | 896.6 | 0.22997 | 1.04504 | 1(Win) | true |
| Jsonifier | 2020.97 | 0.09889 | 114.351ms | 2157 | 30 | 30.3954 | 1017.87 | 0.00982543 | 1.19323 | 2(Loss) | true |
| simdjson (ondemand) | 1829.53 | 0.0472495 | 132.378ms | 2157 | 320 | 90.3158 | 1124.37 | 0.0314163 | 1.32251 | 3(Loss) | true |
| Glaze | 1619.35 | 0.0476023 | 145.809ms | 2157 | 320 | 117.011 | 1270.31 | 0.0593219 | 1.49713 | 4(Loss) | true |
| simdjson (reflection) | 1607.2 | 0.0621485 | 141.927ms | 2157 | 160 | 101.238 | 1279.91 | 0.208563 | 1.509 | 5(Loss) | true |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3185.74 | 0.107367 | 78.159ms | 2566 | 40 | 27.2077 | 768.15 | 0.176056 | 0.749269 | 1(Win) | true |
| Glaze | 1918.14 | 0.0464276 | 126.815ms | 2507 | 160 | 53.5824 | 1246.45 | 0.0692444 | 1.26351 | 2(Loss) | true |
| simdjson (reflection) | 315.333 | 0.0729123 | 767.791ms | 2566 | 40 | 1280.66 | 7760.45 | 0.0860463 | 7.82428 | 3(Loss) | true |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3448.51 | 0.0677709 | 77.0393ms | 2566 | 160 | 37.0047 | 709.619 | 0.220582 | 0.692557 | 1(Win) | true |
| Glaze | 2040.58 | 0.0469741 | 118.236ms | 2507 | 160 | 48.466 | 1171.66 | 0.0346852 | 1.18587 | 2(Loss) | true |
| simdjson (reflection) | 325.569 | 0.0894716 | 775.015ms | 2566 | 30 | 1356.81 | 7516.47 | 0.075776 | 7.57872 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3341.02 | 0.0934975 | 101.866ms | 3450 | 160 | 135.644 | 984.781 | 0.166637 | 0.720904 | 1(Win) | true |
| Jsonifier (two-stage) | 2696.2 | 0.210284 | 126.551ms | 3450 | 40 | 263.395 | 1220.3 | 0.0109251 | 0.898471 | 2(Loss) | true |
| simdjson (reflection) | 2480.03 | 0.306093 | 140.71ms | 3450 | 30 | 494.713 | 1326.67 | 0.00753712 | 0.977691 | 3(Loss) | true |
| simdjson (ondemand) | 2227.88 | 0.302156 | 149.825ms | 3450 | 2560 | 50974.7 | 1476.82 | 0.0641835 | 1.09195 | 4(Loss) | true |
| Glaze | 1952.51 | 0.153287 | 175.318ms | 3450 | 30 | 200.162 | 1685.1 | 0.517554 | 1.24944 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3743.37 | 0.299777 | 99.8078ms | 3450 | 30 | 208.271 | 878.933 | 0.0303306 | 0.642048 | 1(Win) | true |
| Jsonifier (two-stage) | 2979 | 0.210706 | 121.737ms | 3450 | 4890 | 26482.7 | 1104.46 | 0.179569 | 0.811235 | 2(Loss) | true |
| simdjson (reflection) | 2761.82 | 0.104469 | 131.145ms | 3450 | 160 | 247.824 | 1191.31 | 0.109528 | 0.877312 | 3(Loss) | true |
| simdjson (ondemand) | 2715.56 | 0.203193 | 138.217ms | 3450 | 160 | 969.738 | 1211.6 | 0.363441 | 0.892357 | 4(Loss) | true |
| Glaze | 2184.95 | 0.0740532 | 163.099ms | 3450 | 80 | 99.4796 | 1505.84 | 0.0091303 | 1.11382 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19062.1 | 0.168306 | 19.6927ms | 3450 | 320 | 27.005 | 172.603 | 0.164486 | 0.110344 | 1(Win) | true |
| simdjson (reflection) | 15947.3 | 0.152212 | 22.9765ms | 3450 | 320 | 31.5584 | 206.316 | 0.321587 | 0.136148 | 2(Loss) | true |
| Glaze | 6204.66 | 0.162681 | 56.3732ms | 3450 | 160 | 119.069 | 530.275 | 0.117725 | 0.380292 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20404.2 | 0.434988 | 18.8744ms | 3450 | 40 | 19.6795 | 161.25 | 0.0310174 | 0.102428 | 1(Win) | true |
| simdjson (reflection) | 19080.4 | 0.20209 | 20.5401ms | 3450 | 160 | 19.43 | 172.438 | 0.0217517 | 0.110462 | 2(Loss) | true |
| Glaze | 7620.34 | 0.116626 | 46.9862ms | 3450 | 80 | 20.2847 | 431.762 | 0.0260492 | 0.305373 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3550.19 | 0.220903 | 121.925ms | 4321 | 30 | 197.237 | 1160.73 | 0.0487959 | 0.682481 | 1(Win) | true |
| simdjson (reflection) | 3017.92 | 0.229162 | 139.07ms | 4321 | 4890 | 47879.2 | 1365.45 | 0.0177459 | 0.80473 | 2(Loss) | true |
| Jsonifier (two-stage) | 2861.81 | 0.438666 | 145.497ms | 4321 | 1280 | 51069.9 | 1439.94 | 0.357888 | 0.849004 | 3(Loss) | true |
| simdjson (ondemand) | 2754.39 | 0.0993858 | 154.704ms | 4321 | 320 | 707.483 | 1496.09 | 0.0183846 | 0.883393 | 4(Loss) | true |
| Glaze | 2085.49 | 0.142763 | 198.482ms | 4321 | 40 | 318.305 | 1975.95 | 0.268347 | 1.17137 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3923.38 | 0.119938 | 114.994ms | 4321 | 80 | 126.956 | 1050.33 | 0.00476066 | 0.614247 | 1(Win) | true |
| simdjson (reflection) | 3373.92 | 0.181302 | 139.088ms | 4321 | 40 | 196.138 | 1221.38 | 0.119259 | 0.717814 | 2(Loss) | true |
| simdjson (ondemand) | 3335.35 | 0.275775 | 136.372ms | 4321 | 40 | 464.359 | 1235.5 | 0.274437 | 0.725943 | 3(Loss) | true |
| Jsonifier (two-stage) | 3253.11 | 0.227667 | 138.878ms | 4321 | 30 | 249.513 | 1266.73 | 0.279713 | 0.74411 | 4(Loss) | true |
| Glaze | 2358.83 | 0.21054 | 186.78ms | 4321 | 4890 | 66153.5 | 1746.98 | 0.0028564 | 1.03417 | 5(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 16087 | 0.362868 | 30.306ms | 4654 | 40 | 40.0923 | 275.9 | 0.433057 | 0.139079 | 1(Win) | true |
| Glaze | 5354.51 | 0.243838 | 85.3922ms | 4654 | 4890 | 19976.7 | 828.909 | 0.00796411 | 0.4479 | 2(Loss) | true |
| simdjson (reflection) | 628.166 | 0.0729442 | 710.345ms | 4654 | 40 | 1062.54 | 7065.65 | 0.0158017 | 3.92735 | 3(Loss) | true |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 19076.6 | 0.159007 | 26.1443ms | 4654 | 160 | 21.898 | 232.662 | 0.0751597 | 0.115812 | 1(Win) | true |
| Glaze | 6060.39 | 0.0536718 | 76.209ms | 4654 | 320 | 49.4418 | 732.362 | 0.00426683 | 0.394081 | 2(Loss) | true |
| simdjson (reflection) | 629.034 | 0.180853 | 717.236ms | 4654 | 1280 | 208433 | 7055.9 | 0.000586828 | 3.9217 | 3(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8241.31 | 0.0357651 | 36.2175ms | 2889 | 2560 | 36.5984 | 334.312 | 0.00490723 | 0.276978 | 1(Win) | true |
| Jsonifier (two-stage) | 8212.86 | 0.0461492 | 36.3689ms | 2889 | 1280 | 30.6793 | 335.47 | 0.0738783 | 0.278128 | 2(Loss) | true |
| simdjson (reflection) | 7076.83 | 0.0721567 | 41.516ms | 2889 | 320 | 25.2534 | 389.322 | 0.079402 | 0.326227 | 3(Loss) | true |
| simdjson (ondemand) | 6790.15 | 0.0701837 | 42.6942ms | 2889 | 320 | 25.9513 | 405.759 | 0.100993 | 0.340315 | 4(Loss) | true |
| Glaze | 2688.15 | 0.042159 | 105.718ms | 2889 | 320 | 59.7472 | 1024.93 | 0.0929079 | 0.897933 | 5(Loss) | true |

----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 8363 | 0.0726961 | 35.8516ms | 2889 | 320 | 18.3545 | 329.447 | 0.367633 | 0.272983 | 1(Win) | true |
| Jsonifier (two-stage) | 8320.85 | 0.0598437 | 35.9236ms | 2889 | 640 | 25.129 | 331.116 | 0.159245 | 0.273871 | 2(Loss) | true |
| simdjson (ondemand) | 7083.71 | 0.107803 | 41.8752ms | 2889 | 160 | 28.1289 | 388.944 | 0.0337339 | 0.326144 | 3(Loss) | true |
| simdjson (reflection) | 7055.23 | 0.0440467 | 41.1281ms | 2889 | 640 | 18.9356 | 390.514 | 0.0740759 | 0.326999 | 4(Loss) | true |
| Glaze | 2710.44 | 0.154145 | 105.398ms | 2889 | 40 | 98.2051 | 1016.5 | 0.072091 | 0.890256 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9047.31 | 0.113285 | 42.5374ms | 3808 | 160 | 33.0843 | 401.4 | 0.0436164 | 0.255208 | 1(Win) | true |
| Jsonifier (two-stage) | 8892.24 | 0.129031 | 44.6754ms | 3808 | 160 | 44.4302 | 408.4 | 0.0795156 | 0.259903 | 2(Loss) | true |
| simdjson (ondemand) | 8166.7 | 0.045799 | 47.0201ms | 3808 | 640 | 26.5456 | 444.683 | 0.0789967 | 0.285487 | 3(Loss) | true |
| simdjson (reflection) | 8087.11 | 0.0300915 | 48.8421ms | 3808 | 1280 | 23.3725 | 449.059 | 0.0818351 | 0.287951 | 4(Loss) | true |
| Glaze | 3127.85 | 0.0852647 | 119.385ms | 3808 | 80 | 78.4025 | 1161.05 | 0.0365914 | 0.773969 | 5(Loss) | true |

----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 9354.15 | 0.317678 | 42.8088ms | 3808 | 30 | 45.6333 | 388.233 | 0.172013 | 0.245098 | 1(Win) | true |
| Jsonifier (two-stage) | 8998.28 | 0.165435 | 43.6447ms | 3808 | 80 | 35.6631 | 403.587 | 0.00929253 | 0.255932 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 8329.34 | 0.219937 | 45.5242ms | 3808 | 30 | 27.5862 | 436 | 0.00764584 | 0.278782 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 8316.7 | 0.0499109 | 46.4267ms | 3808 | 640 | 30.3992 | 436.663 | 0.219471 | 0.27984 | 3(Tie) | true |
| Glaze | 3175.33 | 0.0432742 | 118.585ms | 3808 | 320 | 78.3836 | 1143.69 | 0.130165 | 0.762274 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 2942.06 | 0.0540258 | 99.7313ms | 2889 | 320 | 81.9116 | 936.475 | 0.0513631 | 0.818084 | 1(Win) | true |
| Jsonifier (two-stage) | 2227.62 | 0.208223 | 127.227ms | 2889 | 4890 | 32432.3 | 1236.82 | 0.122792 | 1.08816 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1941.03 | 0.0829249 | 143.867ms | 2889 | 30 | 41.5644 | 1419.43 | 0.166456 | 1.25031 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1934.64 | 0.265512 | 149.13ms | 2889 | 40 | 571.907 | 1424.12 | 0.466522 | 1.25521 | 3(Tie) | true |
| simdjson (ondemand) | 1728.54 | 0.0483112 | 162.353ms | 2889 | 160 | 94.8748 | 1593.92 | 0.0345179 | 1.40886 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3109.55 | 0.130937 | 95.6871ms | 2889 | 30 | 40.3782 | 886.033 | 0.0601572 | 0.772136 | 1(Win) | true |
| Jsonifier (two-stage) | 2371.62 | 0.231767 | 123.615ms | 2889 | 4890 | 35450 | 1161.72 | 0.0819652 | 1.02009 | 2(Loss) | true |
| Glaze | 2222.02 | 0.0772248 | 132.909ms | 2889 | 80 | 73.3505 | 1239.94 | 0.0936669 | 1.09104 | 3(Loss) | true |
| simdjson (reflection) | 2026.6 | 0.139594 | 144.754ms | 2889 | 160 | 576.252 | 1359.5 | 0.439399 | 1.19737 | 4(Loss) | true |
| simdjson (ondemand) | 1861.81 | 0.116463 | 156.283ms | 2889 | 30 | 89.1092 | 1479.83 | 0.0202767 | 1.30613 | 5(Loss) | true |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12687.8 | 0.326336 | 24.5119ms | 2963 | 80 | 42.2581 | 222.713 | 0.140119 | 0.172182 | 1(Win) | true |
| simdjson (reflection) | 10521.5 | 0.0980166 | 29.2267ms | 2963 | 640 | 44.3492 | 268.567 | 0.155097 | 0.212833 | 2(Loss) | true |
| Glaze | 5612.48 | 0.419341 | 52.73ms | 2963 | 2560 | 11411.1 | 503.473 | 0.815093 | 0.418277 | 3(Loss) | true |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 15751 | 0.244222 | 20.285ms | 2963 | 80 | 15.357 | 179.4 | 0.0557103 | 0.133994 | 1(Win) | true |
| simdjson (reflection) | 13153.3 | 0.188648 | 24.0966ms | 2963 | 160 | 26.2795 | 214.831 | 0.165553 | 0.165784 | 2(Loss) | true |
| Glaze | 6894.93 | 0.130202 | 43.8111ms | 2963 | 320 | 91.1146 | 409.828 | 0.608353 | 0.33632 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3179.84 | 0.128984 | 118.36ms | 3808 | 30 | 65.0989 | 1142.07 | 0.116611 | 0.760994 | 1(Win) | true |
| Jsonifier (two-stage) | 2554.03 | 0.293557 | 144.137ms | 3808 | 2560 | 44603.1 | 1421.9 | 0.498454 | 0.95093 | 2(Loss) | true |
| simdjson (reflection) | 2472.7 | 0.142776 | 153.727ms | 3808 | 80 | 351.766 | 1468.67 | 0.307154 | 0.983233 | 3(Loss) | true |
| simdjson (ondemand) | 2166.53 | 0.0530281 | 169.353ms | 3808 | 160 | 126.414 | 1676.22 | 0.0141708 | 1.1239 | 4(Loss) | true |
| Glaze | 2131.7 | 0.0860154 | 167.603ms | 3808 | 80 | 171.785 | 1703.61 | 0.167743 | 1.1426 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3377.91 | 0.076035 | 113.887ms | 3808 | 80 | 53.4582 | 1075.1 | 0.167707 | 0.715152 | 1(Win) | true |
| Jsonifier (two-stage) | 2784.22 | 0.237107 | 139.748ms | 3808 | 4890 | 46771.8 | 1304.35 | 0.145131 | 0.870915 | 2(Loss) | true |
| simdjson (reflection) | 2597.12 | 0.196052 | 145.496ms | 3808 | 80 | 601.23 | 1398.31 | 0.237455 | 0.935636 | 3(Loss) | true |
| simdjson (ondemand) | 2370.66 | 0.0485986 | 161.42ms | 3808 | 160 | 88.6791 | 1531.89 | 0.010609 | 1.02585 | 4(Loss) | true |
| Glaze | 2357.72 | 0.155364 | 161.783ms | 3808 | 30 | 171.803 | 1540.3 | 0.666394 | 1.0319 | 5(Loss) | true |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 10072.3 | 0.0642654 | 42.9952ms | 4300 | 640 | 43.814 | 407.136 | 0.0687436 | 0.229813 | 1(Win) | true |
| Glaze | 3922.12 | 0.103978 | 108.09ms | 4300 | 160 | 189.104 | 1045.56 | 0.302787 | 0.615423 | 2(Loss) | true |
| simdjson (reflection) | 615.091 | 0.281031 | 671.406ms | 4300 | 1280 | 449342 | 6666.98 | 0.200494 | 4.00923 | 3(Loss) | true |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 12206.8 | 0.169497 | 36.1081ms | 4300 | 160 | 51.8773 | 335.944 | 0.281716 | 0.187065 | 1(Win) | true |
| Glaze | 4880.35 | 0.130859 | 88.4413ms | 4300 | 30 | 36.2713 | 840.267 | 0.0396857 | 0.491744 | 2(Loss) | true |
| simdjson (reflection) | 610.651 | 0.497924 | 685.951ms | 4300 | 320 | 357789 | 6715.46 | 0.610642 | 4.03816 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4248.45 | 0.269192 | 105.27ms | 4557 | 4890 | 37079.3 | 1022.94 | 0.101405 | 0.567703 | 1(Win) | true |
| simdjson (reflection) | 2813.54 | 0.311034 | 157.156ms | 4557 | 30 | 692.447 | 1544.63 | 0.0885567 | 0.865145 | 2(Loss) | true |
| simdjson (ondemand) | 2725.38 | 0.068621 | 158.541ms | 4557 | 80 | 95.7873 | 1594.6 | 0.00156782 | 0.892056 | 3(Loss) | true |
| Jsonifier (two-stage) | 2682.91 | 0.495468 | 164.002ms | 4557 | 640 | 41224.5 | 1619.84 | 0.193125 | 0.907793 | 4(Loss) | true |
| Glaze | 2339.73 | 0.112478 | 185.763ms | 4557 | 30 | 130.944 | 1857.43 | 0.177349 | 1.04334 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5473.94 | 0.187714 | 91.8426ms | 4557 | 40 | 88.8404 | 793.925 | 0.414977 | 0.437025 | 1(Win) | true |
| Jsonifier (two-stage) | 3388.51 | 0.31807 | 144.025ms | 4557 | 1280 | 21300.8 | 1282.54 | 0.324689 | 0.715726 | 2(Loss) | true |
| simdjson (reflection) | 3323.14 | 0.123817 | 152.939ms | 4557 | 160 | 419.512 | 1307.77 | 0.168988 | 0.729745 | 3(Loss) | true |
| simdjson (ondemand) | 3061.35 | 0.11299 | 154.766ms | 4557 | 40 | 102.913 | 1419.6 | 0.0375834 | 0.793197 | 4(Loss) | true |
| Glaze | 2800.04 | 0.030956 | 168.227ms | 4557 | 320 | 73.8706 | 1552.08 | 0.0380392 | 0.869508 | 5(Loss) | true |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 20889.1 | 0.407626 | 24.259ms | 4743 | 80 | 62.3277 | 216.537 | 0.214046 | 0.104467 | 1(Win) | true |
| simdjson (reflection) | 18268 | 0.174332 | 27.4401ms | 4743 | 160 | 29.8125 | 247.606 | 0.163802 | 0.121557 | 2(Loss) | true |
| Glaze | 6664.07 | 0.099921 | 69.433ms | 4743 | 320 | 147.194 | 678.756 | 0.0644977 | 0.356025 | 3(Loss) | true |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 26223.5 | 0.0516207 | 19.6302ms | 4743 | 2560 | 20.2961 | 172.489 | 0.0219621 | 0.0801042 | 1(Win) | true |
| simdjson (reflection) | 21605.8 | 0.0862361 | 23.3605ms | 4743 | 1280 | 41.7209 | 209.355 | 0.0410656 | 0.100542 | 2(Loss) | true |
| Glaze | 9132.56 | 0.106518 | 51.7696ms | 4743 | 1280 | 356.266 | 495.291 | 0.0805379 | 0.256664 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 3860.43 | 0.12969 | 130.781ms | 5312 | 30 | 86.892 | 1312.27 | 0.0228664 | 0.628627 | 1(Win) | true |
| simdjson (ondemand) | 3254.01 | 0.0712837 | 167.59ms | 5312 | 80 | 98.5259 | 1556.83 | 0 | 0.747202 | 2(Loss) | true |
| simdjson (reflection) | 3189.99 | 0.0744874 | 161.948ms | 5312 | 320 | 447.767 | 1588.07 | 0.243609 | 0.763144 | 3(Loss) | true |
| Jsonifier (two-stage) | 2929.72 | 0.123651 | 176.571ms | 5312 | 80 | 365.724 | 1729.15 | 0.0101196 | 0.832182 | 4(Loss) | true |
| Glaze | 2386.09 | 0.0388013 | 219.204ms | 5312 | 160 | 108.581 | 2123.1 | 0.0670738 | 1.02466 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5056.18 | 0.0752501 | 114.617ms | 5312 | 160 | 90.9503 | 1001.92 | 0.083659 | 0.47671 | 1(Win) | true |
| simdjson (reflection) | 3685.37 | 0.46571 | 156.273ms | 5312 | 1280 | 52456.2 | 1374.6 | 0.139108 | 0.65903 | 2(Loss) | true |
| Jsonifier (two-stage) | 3513.06 | 0.193681 | 160.637ms | 5312 | 160 | 1248.07 | 1442.03 | 0.0649705 | 0.691672 | 3(Loss) | true |
| simdjson (ondemand) | 3368.36 | 0.378568 | 164.945ms | 5312 | 2560 | 82986.3 | 1503.97 | 1.25136 | 0.721641 | 4(Loss) | true |
| Glaze | 2749.55 | 0.0314828 | 194.556ms | 5312 | 160 | 53.8346 | 1842.46 | 0.0749117 | 0.887066 | 5(Loss) | true |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 21656.9 | 0.17137 | 28.3934ms | 5865 | 160 | 31.3424 | 258.269 | 0.104167 | 0.102743 | 1(Win) | true |
| Glaze | 3318.34 | 2.68404 | 116.768ms | 5865 | 320 | 654970 | 1685.57 | 0.365559 | 0.732644 | 2(Loss) | true |
| simdjson (reflection) | 754.602 | 0.080788 | 740.722ms | 5865 | 40 | 1434.35 | 7412.25 | 0.255861 | 3.26937 | 3(Loss) | true |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 24772.4 | 0.184123 | 24.9241ms | 5865 | 160 | 27.6527 | 225.787 | 0.0166058 | 0.0883035 | 1(Win) | true |
| Glaze | 7591.53 | 0.0760508 | 76.6997ms | 5865 | 160 | 50.2349 | 736.781 | 0.16176 | 0.314808 | 2(Loss) | true |
| simdjson (reflection) | 731.408 | 0.15256 | 748.211ms | 5865 | 30 | 4083.39 | 7647.3 | 0.160226 | 3.37325 | 3(Loss) | true |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 27510.5 | 0.095501 | 1677.59ms | 466906 | 4890 | 1.16838e+06 | 16185.7 | 0.0649832 | 0.0898394 | 1(Win) | true |
| simdjson (ondemand) | 17728.1 | 0.0890253 | 2577.17ms | 466906 | 2560 | 1.27998e+06 | 25117 | 0.258504 | 0.139503 | 2(Loss) | true |
| Glaze | 2669.8 | 0.058828 | 8796ms | 466906 | 1280 | 1.23219e+07 | 166782 | 0.691697 | 0.927219 | 3(Loss) | true |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 27577.7 | 0.115752 | 1663.35ms | 466906 | 2560 | 894209 | 16146.3 | 0.694999 | 0.0896314 | 1(Win) | true |
| simdjson (ondemand) | 15453.7 | 0.381851 | 2793.14ms | 466906 | 80 | 968434 | 28813.5 | 0.0854771 | 0.160045 | 2(Loss) | true |
| Glaze | 2661.02 | 0.119541 | 8826.07ms | 466906 | 320 | 1.2804e+07 | 167333 | 1.50348 | 0.93025 | 3(Loss) | true |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 4983.52 | 0.120531 | 6838.06ms | 699405 | 1280 | 3.33112e+07 | 133842 | 0.145979 | 0.496701 | 1(Win) | true |
| Glaze | 3373.62 | 0.11364 | 9990.39ms | 699405 | 2560 | 1.29232e+08 | 197712 | 0.166589 | 0.733785 | 2(Loss) | true |
| simdjson (ondemand) | 2970.18 | 0.163174 | 6429.94ms | 767297 | 160 | 2.58573e+07 | 246366 | 0.184785 | 0.833435 | 3(Loss) | true |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5226.29 | 0.340766 | 6747.58ms | 699405 | 30 | 5.67419e+06 | 127625 | 1.00621 | 0.473639 | 1(Win) | true |
| Glaze | 3570.4 | 0.457169 | 5050.59ms | 699405 | 40 | 2.91769e+07 | 186815 | 0.557223 | 0.693344 | 2(Loss) | true |
| simdjson (ondemand) | 2995.99 | 0.242333 | 6466.73ms | 767297 | 30 | 1.05097e+07 | 244243 | 0.18049 | 0.826281 | 3(Loss) | true |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/e4eb316cfbcc175e25f6c59a8b68836d597aff19/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 5719.01 | 0.27982 | 5435.85ms | 631514 | 30 | 2.60498e+06 | 105308 | 0.46854 | 0.432814 | 1(Win) | true |
| Glaze | 2467.67 | 0.0778447 | 6381.29ms | 631514 | 160 | 5.77523e+06 | 244059 | 0.0880504 | 1.00321 | 2(Loss) | true |
