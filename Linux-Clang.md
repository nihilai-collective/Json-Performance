# Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson
Just a bit of performance profiling of some JSON libraries (compiled and run on Linux 7.0.0-56-generic using the Clang 24.0.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| Glaze: [5f35c55c](https://github.com/stephenberry/glaze/commit/5f35c55c)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### How We Benchmarked & What We Tested

| Library | Active Implementation / Backends |
| :--- | :--- |
| **Jsonifier** | `AVX2` |
| **simdjson (ondemand)** | `haswell` |
| **Glaze** | utf8: `AVX2`, escape: `AVX2`, float: `SSE4.1`, struct-skip: `AVX2` |

> **How the sampling/convergence works (Intel(R) Core(TM) i9-14900KF-AVX2):**  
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

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2806.97 | 162308 | 0.516248 | 0.144937 | 2.2467e+08 | 1.80807 | 7.53624 | 1.04673 | 7.25447e-06 | 0.37084 | 0.000999958 | 320 | 8789.19ms | 477723 |
| Glaze | 2(Loss) | true | 1348.11 | 337948 | 0.247687 | 0.1083 | 4.48423e+08 | 3.76339 | 9.88447 | 1.32549 | 0.0469392 | 0.370759 | 0.00262857 | 640 | 8830.59ms | 477723 |
| simdjson (ondemand) | 3(Loss) | true | 582.877 | 781626 | 0.0818663 | 0.253124 | 1.31026e+08 | 8.68336 | 39.1663 | 8.34932 | 0.0570601 | 0.371374 | 0.00586688 | 320 | 10034.8ms | 477723 |

----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2625.42 | 173531 | 0.255499 | 0.136972 | 1.2581e+08 | 1.95423 | 6.01933 | 0.680573 | 1.46038e-05 | 0.286821 | 2.05859e-05 | 640 | 9291.49ms | 477723 |
| Glaze | 2(Loss) | true | 33.9726 | 1.34106e+07 | 0.247126 | 0.565081 | 3.29498e+10 | 43.9255 | 105.386 | 21.5488 | 0.103831 | 1.08899 | 0.630346 | 30 | 9429.77ms | 477723 |

----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5873.65 | 77565.5 | 0.277075 | 0.0687595 | 2.95604e+07 | 0.867984 | 3.76836 | 0.209423 | 8.3338e-06 | 0.0992487 | 1.63111e-05 | 640 | 7346.61ms | 477723 |
| Glaze | 2(Loss) | true | 568.194 | 801826 | 0.287798 | 0.000997713 | 4.26015e+08 | 9.06646 | 20.7238 | 2.9773 | 0.0464624 | 0.970394 | 0.239542 | 80 | 7476.06ms | 477723 |

----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 883.675 | 1.54013e+06 | 0.207014 | 0.0389804 | 4.06607e+08 | 5.79116 | 14.9187 | 2.67866 | 0.0954769 | 0.14909 | 0.00390296 | 40 | 9793.79ms | 1427089 |
| Glaze | 2(Loss) | true | 780.962 | 1.74269e+06 | 0.109669 | 0.325063 | 5.84426e+08 | 6.51703 | 21.7005 | 3.11019 | 0.0907476 | 0.149213 | 0.0046507 | 160 | 5429.43ms | 1427089 |
| simdjson (ondemand) | 3(Loss) | true | 505.863 | 2.69041e+06 | 0.224832 | 0.0852242 | 1.09768e+09 | 10.0746 | 38.8044 | 7.43084 | 0.0942912 | 0.14936 | 0.00652024 | 30 | 8385.82ms | 1427089 |

----
### Double Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 477.541 | 2.69774e+06 | 0.145436 | 0.0406317 | 6.1575e+08 | 10.5952 | 43.7339 | 8.37446 | 0.0499872 | 0.23351 | 0.00105555 | 40 | 8357.52ms | 1350860 |
| Glaze | 2(Loss) | true | 90.7906 | 1.41888e+07 | 0.217972 | 0.111317 | 3.82607e+10 | 19.2468 | 47.8019 | 7.98492 | 0.0197536 | 0.411135 | 0.242953 | 40 | 9928.22ms | 1350784 |

----
### Double Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 984.228 | 1.30893e+06 | 0.149876 | 0.0112618 | 1.5394e+08 | 5.2002 | 12.5638 | 1.10782 | 0.0475811 | 0.103378 | 0.000568823 | 40 | 9528.14ms | 1350860 |
| Glaze | 2(Loss) | true | 793.194 | 1.62408e+06 | 0.928509 | 1.32154 | 3.63836e+10 | 6.49569 | 17.8414 | 1.40663 | 5.92526e-05 | 0.446142 | 0.170928 | 160 | 6264.4ms | 1350784 |

----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 762.725 | 627236 | 0.175525 | 0.0258827 | 1.93936e+08 | 6.69521 | 17.8094 | 3.26709 | 0.0865298 | 0.384097 | 0.00436596 | 160 | 8077.63ms | 501648 |
| Glaze | 2(Loss) | true | 593.278 | 806382 | 0.11887 | 0.0135047 | 2.9402e+08 | 8.54034 | 29.4928 | 3.75913 | 0.104614 | 0.383304 | 0.00590055 | 320 | 5134.81ms | 501648 |
| simdjson (ondemand) | 3(Loss) | true | 298.135 | 1.60467e+06 | 0.0649253 | 0.218284 | 3.47337e+08 | 17.0425 | 64.6695 | 12.679 | 0.109648 | 0.38414 | 0.0123447 | 320 | 10133.4ms | 501648 |

----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 894.882 | 534605 | 0.240939 | 0.0621101 | 1.3273e+08 | 5.67034 | 19.8213 | 2.37866 | 0.044031 | 0.321887 | 0.000576001 | 80 | 6896.54ms | 501648 |
| Glaze | 2(Loss) | true | 43.894 | 1.08992e+07 | 0.27283 | 0.0964174 | 3.53696e+10 | 39.6401 | 108.751 | 21.3942 | 0.121736 | 1.27785 | 0.701272 | 40 | 7629.12ms | 501648 |

----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1228.27 | 389499 | 0.0582007 | 0.316103 | 3.28889e+07 | 4.13795 | 16.0896 | 1.59123 | 0.0391251 | 0.127234 | 0.0003935 | 640 | 5807.8ms | 501648 |
| Glaze | 2(Loss) | true | 503.997 | 949229 | 0.182231 | 0.101977 | 4.7875e+08 | 10.2477 | 27.6989 | 3.46906 | 0.0876276 | 0.986677 | 0.269456 | 160 | 8455.68ms | 501648 |

----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1841.55 | 3.17302e+06 | 0.152972 | 0.267674 | 3.76957e+09 | 2.76511 | 9.53274 | 1.75443 | 0.0291619 | 0.114648 | 0.0154063 | 160 | 9896.35ms | 6127099 |
| simdjson (ondemand) | 2(Loss) | true | 1554.89 | 3.75799e+06 | 0.209203 | 0.437731 | 2.47233e+09 | 3.24698 | 11.2774 | 2.00774 | 0.0258893 | 0.113227 | 0.0166096 | 40 | 5671.11ms | 6127099 |
| Glaze | 3(Loss) | true | 1418.69 | 4.11876e+06 | 0.255277 | 0.130033 | 3.31648e+09 | 3.58673 | 12.7493 | 2.49595 | 0.0392985 | 0.114459 | 0.0232523 | 30 | 6189.48ms | 6127099 |

----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3326.6 | 1.75653e+06 | 0.437907 | 0.0244471 | 4.73328e+09 | 1.53291 | 4.63441 | 0.612191 | 0.0194145 | 0.0765288 | 0.0106788 | 80 | 5510.05ms | 6127099 |
| Glaze | 2(Loss) | true | 2400.1 | 2.43459e+06 | 0.186723 | 0.395176 | 1.65325e+09 | 2.1162 | 7.77801 | 1.35246 | 0.0259131 | 0.0765981 | 0.0136732 | 80 | 7563.18ms | 6127099 |
| simdjson (ondemand) | 3(Loss) | true | 2163.39 | 2.70098e+06 | 0.168211 | 0.164138 | 3.30272e+09 | 2.33324 | 7.8212 | 1.2623 | 0.0170423 | 0.109469 | 0.0148151 | 160 | 8416.13ms | 6127099 |

----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2042.56 | 2.86075e+06 | 0.43573 | 0.281227 | 2.48608e+10 | 2.507 | 6.72309 | 1.40101 | 0.0218589 | 0.192268 | 0.0590281 | 160 | 8957.71ms | 6127099 |
| Glaze | 2(Loss) | true | 1645.85 | 3.5503e+06 | 0.347758 | 0.0167116 | 1.21948e+10 | 3.08473 | 10.7384 | 2.11141 | 0.0285954 | 0.224935 | 0.106726 | 80 | 5358.07ms | 6127095 |

----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5430.31 | 1.07604e+06 | 0.825156 | 0.636191 | 6.30699e+09 | 0.93688 | 1.58351 | 0.209223 | 0.0161213 | 0.105417 | 0.0290955 | 80 | 9428.31ms | 6127099 |
| Glaze | 2(Loss) | true | 2861.74 | 2.04186e+06 | 0.589086 | 0.125775 | 1.15744e+10 | 1.79225 | 3.77033 | 0.521082 | 0.0274594 | 0.136405 | 0.0693255 | 80 | 7722.04ms | 6127095 |

----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 802.357 | 596641 | 0.117887 | 0.134674 | 3.16619e+08 | 6.33693 | 16.993 | 2.66778 | 0.080964 | 0.41469 | 0.00470844 | 640 | 7684.28ms | 501973 |
| Glaze | 2(Loss) | true | 643.252 | 744216 | 0.0804258 | 0.0411308 | 2.29281e+08 | 7.90194 | 26.9289 | 3.5896 | 0.102789 | 0.412111 | 0.00670825 | 640 | 9561.5ms | 501973 |
| simdjson (ondemand) | 3(Loss) | true | 305.32 | 1.56793e+06 | 0.11011 | 0.0679573 | 9.53792e+08 | 16.7085 | 62.6885 | 12.8912 | 0.109226 | 0.416862 | 0.0134802 | 320 | 9988.4ms | 501973 |

----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 941.977 | 508206 | 0.163359 | 0.108869 | 2.20555e+08 | 5.43226 | 18.3683 | 2.37301 | 0.0460759 | 0.334907 | 0.000509315 | 320 | 6603.5ms | 501973 |
| Glaze | 2(Loss) | true | 230.722 | 2.07487e+06 | 0.519454 | 0.134603 | 4.6466e+09 | 21.8927 | 108.394 | 22.025 | 0.08197 | 2.04613 | 0.495481 | 40 | 6481.57ms | 501973 |

----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1326.98 | 360758 | 0.241355 | 0.0662483 | 6.06505e+07 | 3.83251 | 14.7015 | 1.60584 | 0.040229 | 0.129676 | 0.000492108 | 80 | 5492.67ms | 501973 |
| Glaze | 2(Loss) | true | 509.219 | 940103 | 0.178662 | 0.0707599 | 4.51372e+08 | 10.0665 | 26.2865 | 3.46691 | 0.088443 | 0.982562 | 0.263294 | 160 | 8409.91ms | 501973 |

----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1608.83 | 56107.8 | 0.0448016 | 0.0290638 | 808807 | 3.16295 | 12.1252 | 2.49443 | 0.0173543 | 5.22715e-05 | 3.04484e-05 | 1280 | 6102.52ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 1386.01 | 65128 | 0.032652 | 0.0345582 | 578850 | 3.66838 | 14.8845 | 2.79272 | 0.0126861 | 6.60802e-05 | 4.55529e-05 | 1280 | 7305.62ms | 94653 |
| Glaze | 3(Loss) | true | 1375.36 | 65632.5 | 0.103516 | 0.0712855 | 1.47707e+06 | 3.71502 | 15.9617 | 3.146 | 0.0208049 | 3.04401e-05 | 1.78283e-05 | 320 | 7328.87ms | 94653 |
| Jsonifier (two-stage) | 4(Loss) | true | 1321.76 | 68293.7 | 0.0242686 | 0.0538464 | 703221 | 3.82841 | 17.3094 | 3.04313 | 0.0133999 | 7.27121e-05 | 4.46161e-05 | 2560 | 7663.7ms | 94653 |

----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2973.1 | 30361.6 | 0.0551013 | 0.125872 | 179124 | 1.69192 | 8.00384 | 1.5923 | 0.0056238 | 2.48275e-05 | 1.85711e-05 | 640 | 5051.15ms | 94653 |
| simdjson (ondemand) | 2(Loss) | true | 2064.67 | 43720.5 | 0.0186735 | 0.00551888 | 325933 | 2.47325 | 10.9574 | 1.92536 | 0.00670436 | 2.26703e-05 | 1.67613e-05 | 4890 | 6370.56ms | 94653 |
| Glaze | 3(Loss) | true | 2003.18 | 45062.4 | 0.0679136 | 0.160869 | 1.19882e+06 | 2.53048 | 12.0881 | 2.29323 | 0.0134669 | 3.01595e-05 | 2.00321e-05 | 1280 | 6611.07ms | 94653 |
| Jsonifier (two-stage) | 4(Loss) | true | 1968.91 | 45846.7 | 0.106036 | 0.311698 | 189065 | 2.61229 | 13.1938 | 2.14324 | 0.00927612 | 1.57153e-05 | 8.58399e-06 | 80 | 6743.47ms | 94653 |

----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18685.6 | 4830.89 | 0.0648562 | 0.123042 | 12565.1 | 0.276396 | 1.40697 | 0.192535 | 0.000101134 | 7.79162e-06 | 4.64691e-06 | 1280 | 1212.67ms | 94653 |
| Glaze | 2(Loss) | true | 5396.9 | 16725.9 | 0.0554271 | 0.124982 | 220021 | 0.942127 | 4.38354 | 0.66654 | 8.59802e-05 | 1.71927e-05 | 1.08125e-05 | 2560 | 2403.71ms | 94653 |

----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18676.9 | 4833.13 | 0.0673469 | 0.0640995 | 317.844 | 0.27329 | 1.40129 | 0.191246 | 5.8107e-05 | 3.02861e-05 | 1.86647e-05 | 30 | 1206.87ms | 94653 |
| Glaze | 2(Loss) | true | 6186.32 | 14591.6 | 0.043314 | 0.20724 | 195330 | 0.823671 | 4.33564 | 0.65532 | 8.53013e-05 | 2.26897e-05 | 1.32288e-05 | 4890 | 2192.95ms | 94653 |

----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1957.77 | 60694 | 0.0812639 | 0.0504577 | 778462 | 2.61083 | 10.5228 | 2.11255 | 0.0132832 | 2.81156e-05 | 1.47726e-05 | 320 | 6471.45ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 1796.61 | 66138.6 | 0.0172888 | 0.00473274 | 639361 | 2.83777 | 11.6083 | 2.13757 | 0.00936854 | 3.43406e-05 | 2.31503e-05 | 4890 | 7370.14ms | 124597 |
| Glaze | 3(Loss) | true | 1602 | 74172.9 | 0.0268327 | 0.195898 | 1.01405e+06 | 3.16382 | 13.9938 | 2.79607 | 0.0148807 | 5.43973e-05 | 3.48655e-05 | 2560 | 8167.79ms | 124597 |
| Jsonifier (two-stage) | 4(Loss) | true | 1562.95 | 76026.2 | 0.0719395 | 0.14563 | 1.46275e+07 | 3.23386 | 14.413 | 2.44068 | 0.012042 | 9.19069e-05 | 6.15908e-05 | 4890 | 8560.89ms | 124597 |

----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3144.07 | 37793.3 | 0.0287172 | 0.00682168 | 576002 | 1.61685 | 7.40342 | 1.43036 | 0.00720254 | 1.48733e-05 | 1.04107e-05 | 4890 | 5916.42ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2641.89 | 44977.2 | 0.0338266 | 0.156376 | 296286 | 1.92598 | 8.61338 | 1.4747 | 0.00489948 | 1.69609e-05 | 1.22332e-05 | 1280 | 6473.19ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 2177.25 | 54575.8 | 0.12095 | 0.0112014 | 2.13068e+07 | 2.33069 | 11.3064 | 1.76203 | 0.00882839 | 8.38269e-05 | 5.08831e-05 | 4890 | 7554.25ms | 124597 |
| Glaze | 4(Loss) | true | 2122.35 | 55987.6 | 0.047326 | 0.049823 | 1.79731e+06 | 2.40139 | 11.0545 | 2.14922 | 0.0136764 | 2.62847e-05 | 1.75096e-05 | 2560 | 7724.11ms | 124597 |

----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18933.1 | 6852.3 | 0.0518402 | 0.536255 | 61704.2 | 0.270772 | 1.31755 | 0.215008 | 0.000334403 | 1.13631e-05 | 6.40539e-06 | 4890 | 1415.93ms | 136037 |
| Glaze | 2(Loss) | true | 5483.36 | 23666.5 | 0.0839626 | 0.441259 | 252710 | 0.932826 | 4.09494 | 0.69035 | 0.00171467 | 1.00587e-05 | 6.24651e-06 | 640 | 3105.42ms | 136076 |

----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 19299.3 | 6722.25 | 0.0544659 | 0.0584629 | 65552.3 | 0.265322 | 1.3136 | 0.214111 | 0.000312716 | 8.85871e-06 | 4.9322e-06 | 4890 | 1404.42ms | 136037 |
| Glaze | 2(Loss) | true | 6027.41 | 21530.4 | 0.0412342 | 0.0201649 | 385414 | 0.843147 | 4.06233 | 0.68267 | 0.00145692 | 1.66048e-05 | 1.0885e-05 | 4890 | 2892.63ms | 136076 |

----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3001.32 | 30076.1 | 0.0262222 | 0.0227849 | 304151 | 1.69644 | 7.16506 | 1.47646 | 0.00465937 | 1.89347e-05 | 1.13578e-05 | 4890 | 3747.22ms | 94653 |
| Jsonifier (two-stage) | 2(Loss) | true | 2244.53 | 40217 | 0.0552518 | 0.0903534 | 316004 | 2.26979 | 10.598 | 1.80946 | 0.00784289 | 3.78521e-05 | 2.50421e-05 | 640 | 4740.29ms | 94653 |
| Glaze | 3(Loss) | true | 2161.34 | 41764.9 | 0.0838376 | 0.00927898 | 392330 | 2.37173 | 10.3602 | 2.00666 | 0.0130361 | 1.62766e-05 | 9.80555e-06 | 320 | 4924.91ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2082.27 | 43350.9 | 0.0348834 | 0.114597 | 1.11826e+06 | 2.44157 | 9.46009 | 1.67743 | 0.00970551 | 3.03487e-05 | 1.93668e-05 | 4890 | 5063.43ms | 94653 |

----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4278.53 | 21097.9 | 0.0456499 | 0.122713 | 237464 | 1.18464 | 5.33651 | 1.05477 | 0.00339726 | 1.17576e-05 | 7.36242e-06 | 2560 | 3359.32ms | 94653 |
| Glaze STATISTICAL TIE | 2(Tie) | true | 2982 | 30271 | 0.0295766 | 0.0790065 | 391973 | 1.71106 | 8.46999 | 1.57044 | 0.00761776 | 9.28156e-06 | 5.40992e-06 | 4890 | 4287.94ms | 94653 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2981.15 | 30279.7 | 0.0190456 | 0.181227 | 162630 | 1.71493 | 8.77025 | 1.38795 | 0.00524715 | 1.101e-05 | 7.0908e-06 | 4890 | 4279.73ms | 94653 |
| simdjson (ondemand) | 4(Loss) | true | 2924.86 | 30862.3 | 0.049386 | 0.0790387 | 297355 | 1.74068 | 7.5354 | 1.23402 | 0.00461927 | 8.65002e-06 | 4.63865e-06 | 1280 | 4310.78ms | 94653 |

----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3338.06 | 35597 | 0.0517013 | 0.159949 | 216775 | 1.524 | 6.78782 | 1.33199 | 0.00372878 | 7.17313e-06 | 3.58656e-06 | 640 | 4301.16ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 2648.68 | 44861.9 | 0.0415673 | 0.153827 | 1.70047e+06 | 1.93181 | 7.48086 | 1.28839 | 0.00824817 | 2.17421e-05 | 1.3278e-05 | 4890 | 5231.02ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 2557.01 | 46470.3 | 0.416782 | 0.0191215 | 3.00095e+06 | 1.96272 | 9.15091 | 1.4921 | 0.00681768 | 7.92555e-06 | 4.21358e-06 | 80 | 5320.74ms | 124597 |
| Glaze | 4(Loss) | true | 2271.57 | 52309.6 | 0.0196652 | 0.296343 | 517449 | 2.24024 | 9.81303 | 1.92226 | 0.0114274 | 2.00007e-05 | 1.28348e-05 | 4890 | 5962.14ms | 124597 |

----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4465.46 | 26609.8 | 0.0404095 | 0.108518 | 147999 | 1.13778 | 5.39821 | 1.01162 | 0.00294775 | 4.72147e-06 | 2.24474e-06 | 1280 | 3905.81ms | 124597 |
| simdjson (ondemand) | 2(Loss) | true | 3726.16 | 31889.4 | 0.0450701 | 0.0208773 | 132206 | 1.37983 | 6.02088 | 0.950898 | 0.00343581 | 3.17273e-06 | 1.59263e-06 | 640 | 4416.62ms | 124597 |
| Jsonifier (two-stage) | 3(Loss) | true | 3246.06 | 36605.9 | 0.0292936 | 0.02825 | 562285 | 1.56359 | 7.76285 | 1.1719 | 0.00537545 | 1.00676e-05 | 6.6472e-06 | 4890 | 4925.26ms | 124597 |
| Glaze | 4(Loss) | true | 2896.13 | 41028.8 | 0.0198983 | 0.014134 | 325925 | 1.75838 | 8.37895 | 1.59137 | 0.00798048 | 5.98248e-06 | 3.14962e-06 | 4890 | 5383.23ms | 124597 |

----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1056.77 | 2.03143e+06 | 0.0837873 | 0.0846388 | 4.63531e+08 | 4.80826 | 26.0771 | 4.85689 | 0.00807895 | 0.0750294 | 0.000941509 | 160 | 6329.24ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 970.215 | 2.21265e+06 | 0.123408 | 0.119856 | 5.96491e+08 | 5.23391 | 28.0926 | 5.38076 | 0.0106057 | 0.111289 | 0.00119094 | 80 | 6892.28ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 833.701 | 2.57496e+06 | 0.16766 | 0.0596128 | 7.45525e+08 | 6.06882 | 29.2578 | 5.2893 | 0.0149686 | 0.116689 | 0.00144716 | 40 | 7978.5ms | 2251027 |
| Glaze | 4(Loss) | true | 796.053 | 2.69674e+06 | 0.112463 | 0.10754 | 1.4717e+09 | 6.3899 | 31.0727 | 5.83921 | 0.0135321 | 0.0788425 | 0.00156198 | 160 | 8390.49ms | 2251027 |

----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1295.18 | 1.65749e+06 | 0.0793292 | 0.259195 | 2.76623e+08 | 3.92809 | 21.1902 | 3.68305 | 0.00735417 | 0.0469536 | 0.000803503 | 160 | 6323.66ms | 2251027 |
| Jsonifier (two-stage) | 2(Loss) | true | 1170.65 | 1.8338e+06 | 0.0815791 | 0.284142 | 3.58083e+08 | 4.33661 | 23.2033 | 4.20816 | 0.00970204 | 0.0839471 | 0.00107311 | 160 | 6890.79ms | 2251027 |
| simdjson (ondemand) | 3(Loss) | true | 1013.86 | 2.11741e+06 | 0.0898765 | 0.108169 | 2.89728e+08 | 5.00404 | 24.2924 | 4.09637 | 0.0109689 | 0.0801737 | 0.00118239 | 80 | 7786.14ms | 2251027 |
| Glaze | 4(Loss) | true | 927.121 | 2.3155e+06 | 0.209218 | 0.0975224 | 7.04059e+08 | 5.46873 | 26.1665 | 4.66312 | 0.0121911 | 0.0499189 | 0.00105516 | 30 | 8369.3ms | 2251027 |

----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1766.47 | 1.12851e+06 | 0.156303 | 0.0939538 | 4.97813e+08 | 2.89241 | 9.4998 | 0.751158 | 0.00552025 | 0.0457873 | 0.000833082 | 160 | 7147.39ms | 2090326 |
| Glaze | 2(Loss) | true | 974.831 | 2.04487e+06 | 0.144037 | 0.180946 | 3.47007e+08 | 5.24911 | 9.28965 | 0.534071 | 0.000241289 | 0.0731228 | 0.00144627 | 40 | 6367.49ms | 2090234 |

----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1781.41 | 1.11905e+06 | 0.0600019 | 0.100909 | 7.21356e+07 | 2.88874 | 9.49949 | 0.751087 | 0.0054353 | 0.0456675 | 0.00108494 | 160 | 7127.18ms | 2090326 |
| Glaze | 2(Loss) | true | 1022.8 | 1.94896e+06 | 0.165527 | 0.139788 | 3.12223e+08 | 5.06868 | 9.28562 | 0.533135 | 0.000234392 | 0.0461294 | 0.00156598 | 30 | 6095.91ms | 2090234 |

----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2195.91 | 2.33356e+06 | 0.196753 | 0.0575227 | 8.43221e+08 | 2.32067 | 12.4358 | 2.26449 | 0.00317516 | 0.0412177 | 0.000894823 | 40 | 7275.62ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 2082.43 | 2.46073e+06 | 0.0958648 | 0.0416846 | 8.90361e+08 | 2.41084 | 12.6807 | 2.23661 | 0.00468605 | 0.0658561 | 0.00108439 | 160 | 7646.72ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 1892.69 | 2.70742e+06 | 0.0886583 | 0.119805 | 9.21871e+08 | 2.68153 | 12.9438 | 2.24915 | 0.00641192 | 0.0682276 | 0.00134016 | 160 | 8463.83ms | 5373214 |
| Glaze | 4(Loss) | true | 1619.78 | 3.16358e+06 | 0.0800725 | 0.0559442 | 1.0267e+09 | 3.14157 | 15.7947 | 2.9758 | 0.00535375 | 0.0437622 | 0.00135635 | 160 | 9838.44ms | 5373214 |

----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2598.51 | 1.97202e+06 | 0.0996919 | 0.04511 | 3.09194e+08 | 1.95232 | 10.3879 | 1.77344 | 0.00288009 | 0.0296518 | 0.000622635 | 80 | 7313.95ms | 5373214 |
| Jsonifier (two-stage) | 2(Loss) | true | 2456.36 | 2.08614e+06 | 0.104953 | 0.122871 | 7.66994e+08 | 2.04306 | 10.6326 | 1.74552 | 0.00432577 | 0.0543729 | 0.00108798 | 160 | 7656.5ms | 5373214 |
| simdjson (ondemand) | 3(Loss) | true | 2271.56 | 2.25585e+06 | 0.187844 | 0.0502182 | 7.18247e+08 | 2.22859 | 10.8631 | 1.7492 | 0.00474216 | 0.0524168 | 0.00135038 | 40 | 8217.43ms | 5373214 |
| Glaze | 4(Loss) | true | 1841.68 | 2.78241e+06 | 0.172412 | 0.0975851 | 9.20526e+08 | 2.75361 | 13.74 | 2.48357 | 0.00498826 | 0.0316613 | 0.0014702 | 40 | 9885.15ms | 5373214 |

----
### Canada Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4524.01 | 1.40437e+06 | 0.184525 | 0.0286386 | 5.37233e+08 | 1.11973 | 3.50499 | 0.365114 | 0.00183597 | 0.0296266 | 0.000487148 | 80 | 8880.31ms | 6661989 |
| Glaze | 2(Loss) | true | 3299.33 | 1.92563e+06 | 0.370515 | 0.166755 | 1.52714e+09 | 1.53494 | 4.22229 | 0.469323 | 8.04826e-05 | 0.0639299 | 0.00259265 | 30 | 6022.54ms | 6661897 |

----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4628.46 | 1.37268e+06 | 0.0820724 | 0.0679341 | 4.06143e+08 | 1.09715 | 3.44483 | 0.363153 | 0.001835 | 0.0290858 | 0.000456575 | 320 | 8730.9ms | 6661989 |
| Glaze | 2(Loss) | true | 3902.21 | 1.62813e+06 | 0.464604 | 0.0673159 | 2.28876e+09 | 1.30516 | 4.22085 | 0.468988 | 7.53727e-05 | 0.0251469 | 0.000599495 | 40 | 5047.48ms | 6661897 |

----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 32127.6 | 66819.3 | 0.147375 | 0.0537066 | 4.74197e+07 | 0.159537 | 0.750545 | 0.0626101 | 9.64976e-07 | 0.00848997 | 5.7234e-05 | 4890 | 7446.75ms | 2251027 |
| Glaze | 2(Loss) | true | 16969.7 | 126504 | 0.203219 | 0.303224 | 4.2298e+07 | 0.302096 | 1.25644 | 0.0807614 | 7.64866e-05 | 0.00871657 | 0.000106946 | 640 | 6869.44ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9375.73 | 228968 | 0.119966 | 0.574813 | 9.65782e+07 | 0.539245 | 2.62972 | 0.151102 | 0.0015399 | 0.0497368 | 0.000213092 | 1280 | 6018.51ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7704.96 | 278619 | 0.0896985 | 0.0252908 | 7.99469e+07 | 0.65953 | 3.34289 | 0.393423 | 0.00179603 | 0.048376 | 0.000194147 | 1280 | 7341.66ms | 2251027 |

----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 32456.6 | 66142.1 | 0.205004 | 0.115787 | 4.70674e+07 | 0.157471 | 0.750472 | 0.0625932 | 9.63623e-07 | 0.00839943 | 5.25444e-05 | 2560 | 7388.94ms | 2251027 |
| Glaze | 2(Loss) | true | 16974.4 | 126470 | 0.190863 | 0.110937 | 3.72902e+07 | 0.302196 | 1.25637 | 0.0807454 | 7.90459e-05 | 0.00858251 | 0.000109754 | 640 | 6865.22ms | 2251027 |
| Jsonifier (two-stage) | 3(Loss) | true | 9490.81 | 226192 | 0.105266 | 0.0970083 | 7.25677e+07 | 0.535175 | 2.62965 | 0.151085 | 0.00150396 | 0.0496889 | 0.000143066 | 1280 | 6010.74ms | 2251027 |
| simdjson (ondemand) | 4(Loss) | true | 7705.9 | 278585 | 0.127365 | 0.181129 | 1.61149e+08 | 0.661465 | 3.34281 | 0.393407 | 0.00180956 | 0.0483174 | 0.000224934 | 1280 | 7328.9ms | 2251027 |

----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 32517.4 | 157586 | 0.207977 | 1.13358 | 2.74984e+08 | 0.157025 | 0.750351 | 0.0625702 | 4.67234e-07 | 0.0157102 | 9.10701e-05 | 2560 | 8478.54ms | 5373214 |
| Glaze | 2(Loss) | true | 17736.8 | 288908 | 0.166553 | 0.0664224 | 2.9637e+08 | 0.289226 | 1.2504 | 0.0782067 | 6.54869e-07 | 0.0156907 | 0.000163228 | 1280 | 7584.18ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 12732.2 | 402466 | 0.431041 | 0.232844 | 4.81523e+08 | 0.397256 | 1.79592 | 0.0850613 | 0.000821457 | 0.0391719 | 0.000153123 | 160 | 5210.44ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 10905.8 | 469867 | 0.159674 | 0.105093 | 3.60245e+08 | 0.46786 | 2.08657 | 0.197924 | 0.000954004 | 0.0392341 | 0.000203644 | 640 | 6102.51ms | 5373214 |

----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 32924.1 | 155639 | 0.206689 | 0.760424 | 2.6492e+08 | 0.156007 | 0.750319 | 0.0625631 | 4.65925e-07 | 0.0157087 | 7.83905e-05 | 2560 | 8410.47ms | 5373214 |
| Glaze | 2(Loss) | true | 17838 | 287268 | 0.248913 | 0.172937 | 3.27228e+08 | 0.287806 | 1.25037 | 0.0782 | 6.40329e-07 | 0.0156774 | 0.000137925 | 640 | 7558.11ms | 5373214 |
| Jsonifier (two-stage) | 3(Loss) | true | 12781.7 | 400909 | 0.167127 | 0.163594 | 2.8732e+08 | 0.394393 | 1.79589 | 0.0850542 | 0.000770058 | 0.0391502 | 0.000139905 | 640 | 5198.82ms | 5373214 |
| simdjson (ondemand) | 4(Loss) | true | 10920.6 | 469233 | 0.153943 | 0.0675497 | 3.33949e+08 | 0.466792 | 2.08654 | 0.197917 | 0.000947529 | 0.0391454 | 0.000193491 | 640 | 6088.48ms | 5373214 |

----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2087.15 | 228600 | 0.126034 | 0.0571305 | 1.32815e+07 | 2.43514 | 10.0948 | 1.96484 | 0.0145366 | 0.00563108 | 0.000365019 | 160 | 6036.91ms | 500299 |
| Glaze | 2(Loss) | true | 1765.84 | 270196 | 0.0419231 | 0.178316 | 1.64239e+07 | 2.86183 | 12.5984 | 2.37799 | 0.0145027 | 0.00506494 | 0.000253181 | 1280 | 7083.07ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 1601.03 | 298009 | 0.0505022 | 0.0519608 | 1.44963e+07 | 3.16347 | 13.5754 | 2.40272 | 0.0191608 | 0.0360692 | 0.00039744 | 640 | 7821.28ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1339.2 | 356273 | 0.250446 | 0.0248834 | 6.36921e+07 | 3.80153 | 15.8055 | 2.49779 | 0.0178267 | 0.0410305 | 0.000603239 | 80 | 9322.82ms | 500299 |

----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2598.85 | 183590 | 0.0901489 | 0.334621 | 4.38265e+06 | 1.95913 | 8.94324 | 1.68748 | 0.00976286 | 0.00195808 | 8.9509e-05 | 160 | 5766.43ms | 500299 |
| Glaze | 2(Loss) | true | 2107.7 | 226371 | 0.0366449 | 0.0799774 | 8.80804e+06 | 2.40255 | 11.462 | 2.1039 | 0.00997354 | 0.00191852 | 0.00012357 | 1280 | 6876.48ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 1912.17 | 249518 | 0.0975173 | 0.135558 | 1.8946e+07 | 2.66058 | 12.426 | 2.12583 | 0.0135851 | 0.0239251 | 0.000270376 | 320 | 7523.45ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 1591.33 | 299826 | 0.0372074 | 0.267962 | 1.59297e+07 | 3.1839 | 14.5609 | 2.19377 | 0.0110009 | 0.0176039 | 0.000285988 | 1280 | 8763.79ms | 500299 |

----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10742.4 | 44414.9 | 0.130576 | 0.00390509 | 2.15259e+06 | 0.472908 | 2.36337 | 0.246964 | 0.00132522 | 0.00296869 | 4.65628e-05 | 640 | 5190.7ms | 500299 |
| Glaze | 2(Loss) | true | 4979.57 | 95816 | 0.231688 | 0.0124099 | 6.30803e+07 | 1.01468 | 4.21381 | 0.58513 | 0.00116731 | 0.0300302 | 0.000182883 | 1280 | 5314.78ms | 500299 |

----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10787.4 | 44229.5 | 0.0627956 | 0.0394918 | 987400 | 0.470557 | 2.36208 | 0.246663 | 0.00132205 | 0.00283296 | 3.76291e-05 | 1280 | 5178.95ms | 500299 |
| Glaze | 2(Loss) | true | 5812.53 | 82085.2 | 0.193025 | 0.00526919 | 8.03354e+06 | 0.869565 | 4.20077 | 0.582034 | 0.00116218 | 0.00315098 | 6.36869e-05 | 320 | 8959.96ms | 500299 |

----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3624.17 | 303119 | 0.0960435 | 0.23319 | 2.71215e+07 | 1.4007 | 6.08248 | 1.1648 | 0.00633368 | 0.0175121 | 0.000410318 | 320 | 7958.25ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 3263.14 | 336657 | 0.12376 | 0.019725 | 5.55501e+07 | 1.54333 | 6.75418 | 1.08682 | 0.00788242 | 0.0573354 | 0.000460497 | 320 | 8801.81ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 2811.04 | 390800 | 0.0604406 | 0.281168 | 3.57065e+07 | 1.80928 | 7.54307 | 1.11741 | 0.00793824 | 0.0540779 | 0.00019358 | 640 | 5088.49ms | 1151920 |
| Glaze | 4(Loss) | true | 2546.15 | 431458 | 0.128122 | 0.144426 | 9.77855e+07 | 1.99257 | 8.58393 | 1.68053 | 0.00742531 | 0.0155109 | 0.000493581 | 320 | 5572.71ms | 1151920 |

----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4256.92 | 258063 | 0.0531018 | 0.317471 | 1.20185e+07 | 1.19015 | 5.58343 | 1.04451 | 0.00430598 | 0.0110273 | 0.000262022 | 640 | 7692.83ms | 1151920 |
| Jsonifier (two-stage) | 2(Loss) | true | 3782.96 | 290396 | 0.246834 | 0.00658196 | 8.22078e+07 | 1.33095 | 6.25676 | 0.966944 | 0.00576626 | 0.0477283 | 0.000526409 | 160 | 8604.32ms | 1151920 |
| simdjson (ondemand) | 3(Loss) | true | 3299.11 | 332986 | 0.125245 | 0.0995204 | 2.78288e+07 | 1.54502 | 7.00518 | 0.986003 | 0.00512052 | 0.0370539 | 0.000395373 | 160 | 9684.07ms | 1151920 |
| Glaze | 4(Loss) | true | 2869.46 | 382845 | 0.178427 | 0.0697527 | 1.86649e+07 | 1.77617 | 8.09092 | 1.56164 | 0.00556853 | 0.00919617 | 0.000343123 | 40 | 5440.07ms | 1151920 |

----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12934.2 | 106143 | 0.140955 | 0.190088 | 1.43261e+07 | 0.395407 | 1.59231 | 0.243899 | 0.000757956 | 0.0190463 | 7.29323e-05 | 640 | 5870.83ms | 1439562 |
| Glaze | 2(Loss) | true | 5291.9 | 259433 | 0.239707 | 0.0785669 | 6.18777e+07 | 0.950343 | 3.0763 | 0.529462 | 0.0010041 | 0.0650512 | 0.000119049 | 160 | 6824.69ms | 1439584 |

----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14446.3 | 95033.1 | 0.102127 | 0.100952 | 1.2057e+07 | 0.354509 | 1.42783 | 0.222313 | 0.000671979 | 0.0182934 | 5.7162e-05 | 1280 | 5294.3ms | 1439562 |
| Glaze | 2(Loss) | true | 7085.41 | 193764 | 0.0862598 | 0.248917 | 3.57578e+07 | 0.716021 | 3.07045 | 0.528067 | 0.00101558 | 0.0200617 | 0.000126219 | 1280 | 5156.57ms | 1439584 |

----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8655.12 | 55126 | 0.0237719 | 0.0593705 | 439622 | 0.588417 | 2.25685 | 0.416915 | 0.000741535 | 2.87953e-06 | 2.30331e-06 | 2560 | 6239.24ms | 500299 |
| Glaze | 2(Loss) | true | 7359.75 | 64828.6 | 0.0721132 | 0.0473476 | 1.39876e+06 | 0.698185 | 2.68365 | 0.423027 | 0.000832383 | 7.07389e-06 | 5.45299e-06 | 640 | 7202.56ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5784.31 | 82485.5 | 0.0327796 | 0.125864 | 935780 | 0.880796 | 4.59415 | 0.350589 | 0.000568498 | 1.79705e-05 | 1.57812e-05 | 1280 | 8979.25ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4851.36 | 98348.1 | 0.152133 | 0.278091 | 1.43271e+07 | 1.05015 | 5.41719 | 0.711123 | 0.000860514 | 1.57781e-05 | 1.25081e-05 | 640 | 5404.63ms | 500299 |

----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8875.99 | 53754.3 | 0.103062 | 0.0209329 | 245535 | 0.580133 | 2.2303 | 0.410621 | 0.000721344 | 5.94644e-06 | 4.92206e-06 | 80 | 6143.52ms | 500299 |
| Glaze | 2(Loss) | true | 7448.48 | 64056.3 | 0.0218866 | 0.0238174 | 961147 | 0.685546 | 2.65449 | 0.416155 | 0.000787906 | 2.45865e-06 | 1.90397e-06 | 4890 | 7125.3ms | 500299 |
| Jsonifier (two-stage) | 3(Loss) | true | 5819.35 | 81988.9 | 0.0168197 | 0.0535791 | 929938 | 0.870487 | 4.56759 | 0.344294 | 0.00056286 | 5.90649e-06 | 4.57886e-06 | 4890 | 8917.86ms | 500299 |
| simdjson (ondemand) | 4(Loss) | true | 4963.04 | 96135 | 0.0841552 | 0.302469 | 1.67558e+07 | 1.0305 | 5.38802 | 0.704233 | 0.000805647 | 1.82344e-05 | 8.17636e-06 | 2560 | 5305.07ms | 500299 |

----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18731.9 | 58646.2 | 0.102527 | 0.243478 | 578462 | 0.272183 | 1.19584 | 0.160756 | 0.000441697 | 0.000123327 | 3.19033e-06 | 160 | 6635.21ms | 1151920 |
| Glaze | 2(Loss) | true | 11093.1 | 99030.8 | 0.0751094 | 0.0543018 | 3.54086e+06 | 0.462868 | 1.93671 | 0.22779 | 0.000617708 | 0.000177617 | 9.26849e-06 | 640 | 5439ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 9558.01 | 114936 | 0.0453436 | 0.0872519 | 6.95314e+06 | 0.530098 | 2.7706 | 0.184305 | 0.000921293 | 0.00255889 | 3.08792e-05 | 2560 | 6279.04ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 8290.17 | 132513 | 0.405016 | 0.0611829 | 2.30438e+07 | 0.614966 | 3.03347 | 0.34194 | 0.00105665 | 0.00665282 | 3.39325e-05 | 80 | 7138.21ms | 1151920 |

----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18970.9 | 57907.5 | 0.0606601 | 0.380117 | 789689 | 0.268197 | 1.1843 | 0.158022 | 0.00043625 | 0.000107336 | 4.16967e-06 | 640 | 6535.86ms | 1151920 |
| Glaze | 2(Loss) | true | 11155.1 | 98480.1 | 0.0417096 | 0.112228 | 4.31926e+06 | 0.458731 | 1.92404 | 0.224806 | 0.000614853 | 0.000150793 | 8.25829e-06 | 2560 | 5414.45ms | 1151920 |
| Jsonifier (two-stage) | 3(Loss) | true | 9605.57 | 114367 | 0.0595311 | 0.102843 | 5.9333e+06 | 0.525867 | 2.75907 | 0.181572 | 0.000905749 | 0.00225272 | 2.62734e-05 | 1280 | 6236.61ms | 1151920 |
| simdjson (ondemand) | 4(Loss) | true | 8448.69 | 130027 | 0.250614 | 0.02919 | 1.69902e+07 | 0.604374 | 3.0208 | 0.338947 | 0.000905087 | 0.00556177 | 4.12681e-05 | 160 | 7071.86ms | 1151920 |

----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2441.49 | 22018.4 | 0.0251784 | 0.104125 | 150292 | 2.09674 | 9.07475 | 1.86721 | 0.00322135 | 2.58159e-05 | 1.3989e-05 | 4890 | 2933.96ms | 56369 |
| Glaze | 2(Loss) | true | 1984.47 | 27089.1 | 0.0400201 | 0.164847 | 300875 | 2.57269 | 11.6599 | 2.3224 | 0.00541262 | 5.95961e-05 | 3.63814e-05 | 2560 | 3448.48ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 1775.16 | 30283.3 | 0.0504202 | 0.191406 | 149209 | 2.89366 | 13.3405 | 2.32994 | 0.00519171 | 1.36655e-05 | 9.53538e-06 | 640 | 3783.72ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1496.65 | 35918.8 | 0.0290489 | 0.11131 | 532366 | 3.40267 | 14.8766 | 2.36697 | 0.00526137 | 8.0183e-05 | 5.54918e-05 | 4890 | 4327.41ms | 56369 |

----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3545.84 | 15160.8 | 0.0746647 | 0.0479626 | 41003.8 | 1.42911 | 6.92059 | 1.37512 | 0.00200437 | 1.34715e-05 | 6.65259e-06 | 320 | 2588.08ms | 56369 |
| Glaze | 2(Loss) | true | 3015.89 | 17824.8 | 0.163983 | 0.169385 | 273399 | 1.70302 | 9.25287 | 1.76959 | 0.00195115 | 7.70592e-06 | 1.27508e-06 | 320 | 2868.61ms | 56369 |
| Jsonifier (two-stage) | 3(Loss) | true | 2367.51 | 22706.5 | 0.0251252 | 0.0105558 | 159157 | 2.15672 | 11.187 | 1.83702 | 0.0023192 | 2.14951e-05 | 1.21787e-05 | 4890 | 3370.12ms | 56369 |
| simdjson (ondemand) | 4(Loss) | true | 1979.27 | 27160.3 | 0.0285486 | 0.173597 | 294001 | 2.5829 | 12.4967 | 1.83008 | 0.00329906 | 1.80958e-05 | 1.14786e-05 | 4890 | 3814.06ms | 56369 |

----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15292 | 3515.42 | 0.114286 | 0.118089 | 41322.2 | 0.339557 | 1.49015 | 0.217957 | 0.000236028 | 1.23766e-05 | 6.28531e-06 | 2560 | 1080.02ms | 56369 |
| Glaze | 2(Loss) | true | 5074.45 | 10593.8 | 0.0569813 | 0.227825 | 178188 | 1.0088 | 3.49561 | 0.485302 | 0.000115859 | 1.59154e-05 | 8.48557e-06 | 4890 | 1791.29ms | 56369 |

----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15683 | 3427.76 | 0.0555874 | 0.00970838 | 2323.57 | 0.332644 | 1.48032 | 0.215686 | 0.000225495 | 4.68453e-06 | 1.77402e-06 | 640 | 1075.97ms | 56369 |
| Glaze | 2(Loss) | true | 5684.84 | 9456.32 | 0.0545293 | 0.0239652 | 130021 | 0.903257 | 3.4161 | 0.467012 | 0.000103568 | 1.0187e-05 | 5.03547e-06 | 4890 | 1678.52ms | 56369 |

----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3029.3 | 26431.4 | 0.0670318 | 0.00451325 | 401802 | 1.68508 | 7.50631 | 1.49894 | 0.00287571 | 2.16347e-05 | 1.35391e-05 | 1280 | 3379.9ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 2372.57 | 33747.7 | 0.0348435 | 0.14914 | 176987 | 2.14239 | 9.80048 | 1.63606 | 0.00398252 | 2.06483e-05 | 1.3139e-05 | 1280 | 4104.27ms | 83958 |
| Glaze | 3(Loss) | true | 2223.96 | 36002.8 | 0.0809782 | 0.131056 | 271993 | 2.30359 | 10.5568 | 2.1639 | 0.00598458 | 3.21589e-05 | 1.98016e-05 | 320 | 4353.88ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 2160.16 | 37066.1 | 0.0605977 | 0.186088 | 645767 | 2.36199 | 10.3988 | 1.60768 | 0.00350552 | 4.13339e-05 | 2.61943e-05 | 1280 | 4444.17ms | 83958 |

----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4295.52 | 18640 | 0.0852228 | 0.134163 | 10094 | 1.20261 | 6.06677 | 1.16978 | 0.0012673 | 1.10174e-05 | 8.03973e-06 | 40 | 2970.33ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3103.75 | 25797.4 | 0.0246428 | 0.17777 | 197624 | 1.63635 | 8.35914 | 1.30664 | 0.00167189 | 1.1141e-05 | 5.73614e-06 | 4890 | 3650.85ms | 83958 |
| Glaze | 3(Loss) | true | 2984.2 | 26830.8 | 0.0603994 | 0.0910873 | 336157 | 1.705 | 8.94086 | 1.79281 | 0.00316031 | 1.27947e-05 | 7.10921e-06 | 1280 | 3765.7ms | 83958 |
| simdjson (ondemand) | 4(Loss) | true | 2843.17 | 28161.7 | 0.0256381 | 0.0254321 | 254918 | 1.79209 | 8.79263 | 1.24633 | 0.00216593 | 1.10801e-05 | 6.56916e-06 | 4890 | 3913.1ms | 83958 |

----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16153.4 | 5571.48 | 0.0316729 | 0.0886703 | 15227.4 | 0.319308 | 1.38957 | 0.234683 | 0.000329736 | 7.43928e-06 | 4.27981e-06 | 4890 | 1285.63ms | 94370 |
| Glaze | 2(Loss) | true | 4203.45 | 21410.5 | 0.0645582 | 0.392577 | 489101 | 1.20683 | 4.177 | 0.678097 | 0.0015601 | 1.91815e-05 | 1.19377e-05 | 2560 | 2871.95ms | 94370 |

----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16103.2 | 5588.85 | 0.0479566 | 0.113349 | 18390 | 0.320619 | 1.38388 | 0.23339 | 0.000350453 | 8.17924e-06 | 4.12687e-06 | 2560 | 1286.78ms | 94370 |
| Glaze | 2(Loss) | true | 4489.08 | 20048.2 | 0.210558 | 0.14325 | 570226 | 1.12433 | 4.12568 | 0.66607 | 0.0015368 | 1.84116e-05 | 1.02654e-05 | 320 | 2746.36ms | 94370 |

----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3272.72 | 16426 | 0.125713 | 0.0629733 | 34112.5 | 1.57653 | 6.79981 | 1.39056 | 0.00281715 | 5.10032e-06 | 1.77402e-06 | 80 | 2375.8ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 2458.47 | 21866.3 | 0.215764 | 0.264728 | 89036.7 | 2.09011 | 10.0306 | 1.54353 | 0.00296661 | 0.000122851 | 9.75714e-05 | 40 | 2915.03ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2242.22 | 23975.2 | 0.16107 | 0.047937 | 119301 | 2.29767 | 9.5437 | 1.56679 | 0.00602703 | 5.54383e-05 | 4.36854e-05 | 80 | 3143.07ms | 56369 |
| Glaze | 4(Loss) | true | 1664.06 | 32305.2 | 0.0399308 | 0.0171081 | 425991 | 3.08152 | 13.9276 | 2.78646 | 0.00961851 | 4.12669e-05 | 2.51759e-05 | 2560 | 3952.22ms | 56369 |

----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4395.96 | 12228.9 | 0.143945 | 0.0422334 | 24788.8 | 1.17535 | 5.34487 | 1.07194 | 0.00186472 | 9.75714e-06 | 4.43506e-06 | 80 | 2254.3ms | 56369 |
| Jsonifier (two-stage) | 2(Loss) | true | 3045.32 | 17652.5 | 0.0286668 | 0.0640035 | 65555.8 | 1.68796 | 8.57855 | 1.22553 | 0.00224163 | 1.51624e-05 | 9.26512e-06 | 2560 | 2804.97ms | 56369 |
| simdjson (ondemand) | 3(Loss) | true | 2827.74 | 19010.9 | 0.0431531 | 0.119357 | 172292 | 1.80781 | 7.91539 | 1.22503 | 0.00527474 | 8.71074e-06 | 4.31033e-06 | 2560 | 2935.93ms | 56369 |
| Glaze | 4(Loss) | true | 2016.53 | 26658.5 | 0.0332744 | 0.00610306 | 384770 | 2.52922 | 12.3184 | 2.43767 | 0.00660225 | 1.66229e-05 | 8.44929e-06 | 4890 | 3682.95ms | 56369 |

----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4098.7 | 19535.1 | 0.0436412 | 0.329915 | 46516.3 | 1.23544 | 5.50593 | 1.07325 | 0.00192371 | 8.65388e-06 | 5.17372e-06 | 640 | 2668.56ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 3337.35 | 23991.6 | 0.021993 | 0.18906 | 136144 | 1.52782 | 7.5527 | 1.10429 | 0.00229013 | 3.32087e-05 | 2.11056e-05 | 4890 | 3136.45ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 3131.04 | 25572.5 | 0.0273063 | 0.131714 | 238441 | 1.63733 | 6.82785 | 1.07304 | 0.00446918 | 2.68028e-05 | 1.62609e-05 | 4890 | 3293.91ms | 83958 |
| Glaze | 4(Loss) | true | 2037.6 | 39295.6 | 0.0589161 | 0.0142371 | 343033 | 2.49572 | 12.0769 | 2.51364 | 0.00745397 | 8.47894e-05 | 5.3226e-05 | 640 | 4657.61ms | 83958 |

----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5360.83 | 14935.9 | 0.0339228 | 0.0305776 | 65717.8 | 0.954784 | 4.52663 | 0.858834 | 0.00124645 | 6.58812e-06 | 3.57322e-06 | 2560 | 2532.73ms | 83958 |
| Jsonifier (two-stage) | 2(Loss) | true | 4084.96 | 19600.8 | 0.0471162 | 0.171223 | 109169 | 1.24607 | 6.57375 | 0.889636 | 0.00142145 | 9.71468e-06 | 5.81578e-06 | 1280 | 2999.07ms | 83958 |
| simdjson (ondemand) | 3(Loss) | true | 4004.42 | 19995 | 0.0487296 | 0.0641583 | 121518 | 1.28012 | 5.73202 | 0.843148 | 0.00326506 | 7.56517e-06 | 4.14084e-06 | 1280 | 3026.79ms | 83958 |
| Glaze | 4(Loss) | true | 2357.27 | 33966.6 | 0.0305669 | 0.0527733 | 275961 | 2.16769 | 10.995 | 2.2791 | 0.0064171 | 6.27174e-06 | 2.8288e-06 | 2560 | 4435.57ms | 83958 |

----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1858.46 | 27366.9 | 0.0685246 | 0.232117 | 900295 | 2.76098 | 8.80464 | 1.73756 | 0.0101202 | 0.000246661 | 0.00017688 | 2560 | 3461.21ms | 53331 |
| simdjson (ondemand) | 2(Loss) | true | 1778.94 | 28590.3 | 0.0629165 | 0.194933 | 207083 | 2.87862 | 10.5514 | 1.77978 | 0.000851785 | 0.000117193 | 6.79717e-05 | 640 | 3608.33ms | 53331 |
| Jsonifier (two-stage) | 3(Loss) | true | 1729.3 | 29411 | 0.0468989 | 0.0821583 | 243532 | 2.96116 | 11.8086 | 1.99655 | 0.00119031 | 6.32694e-05 | 4.1955e-05 | 1280 | 3696.42ms | 53331 |
| Glaze | 4(Loss) | true | 1495.23 | 34015.1 | 0.0474769 | 0.0439275 | 1.27531e+06 | 3.41814 | 11.5535 | 2.22358 | 0.0190347 | 0.000119852 | 7.04287e-05 | 4890 | 4124.49ms | 53331 |

----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2597.72 | 19578.9 | 0.0559758 | 0.123368 | 587334 | 1.96217 | 6.54526 | 1.22394 | 0.00738877 | 4.36369e-05 | 1.90691e-05 | 4890 | 3233.84ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 2262.92 | 22475.6 | 0.0236336 | 0.121542 | 137971 | 2.26302 | 9.5491 | 1.4829 | 0.000978839 | 3.17077e-05 | 2.26505e-05 | 4890 | 3430.96ms | 53331 |
| simdjson (ondemand) | 3(Loss) | true | 1988.26 | 25580.4 | 0.0954986 | 0.0737692 | 381934 | 2.57786 | 8.41082 | 1.29731 | 0.00933135 | 4.27753e-05 | 2.10068e-05 | 640 | 3873.56ms | 53331 |
| Glaze | 4(Loss) | true | 1970.24 | 25814.3 | 0.0516255 | 0.0740465 | 868476 | 2.60092 | 9.30148 | 1.7129 | 0.0165705 | 4.57305e-05 | 2.25278e-05 | 4890 | 3905.27ms | 53331 |

----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16914.6 | 3302.9 | 0.0523839 | 0.136822 | 14638.5 | 0.306393 | 1.10896 | 0.16379 | 2.66947e-05 | 2.45967e-05 | 1.48956e-05 | 4890 | 1060.5ms | 58581 |
| Glaze | 2(Loss) | true | 4993.26 | 11188.5 | 0.109723 | 0.267956 | 736974 | 1.02599 | 2.62703 | 0.382838 | 6.13242e-05 | 2.47119e-05 | 1.36389e-05 | 4890 | 1854.45ms | 58581 |

----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17195.4 | 3248.96 | 0.0833996 | 0.025891 | 18795.6 | 0.300823 | 1.09969 | 0.161708 | 2.60523e-05 | 1.39164e-05 | 7.16156e-06 | 2560 | 1059.46ms | 58581 |
| Glaze | 2(Loss) | true | 6158.17 | 9072.05 | 0.263048 | 0.328347 | 728936 | 0.830789 | 2.55474 | 0.365835 | 2.97131e-05 | 1.78439e-05 | 9.72212e-06 | 1280 | 1652.01ms | 58581 |

----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2426.28 | 25589.4 | 0.113555 | 0.00385916 | 135099 | 2.08972 | 7.89964 | 1.52921 | 0.000851823 | 6.30731e-05 | 4.18568e-05 | 160 | 3285.7ms | 65103 |
| simdjson (ondemand) | 2(Loss) | true | 2104.64 | 29500.1 | 0.0257928 | 0.408756 | 283108 | 2.43656 | 8.90565 | 1.47171 | 0.00109343 | 7.57491e-05 | 5.34563e-05 | 4890 | 3691.26ms | 65103 |
| Jsonifier (two-stage) | 3(Loss) | true | 1997.84 | 31077.1 | 0.069425 | 0.0432692 | 1.19166e+06 | 2.54277 | 10.4669 | 1.70269 | 0.000876706 | 6.49152e-05 | 4.36868e-05 | 2560 | 3856.85ms | 65103 |
| Glaze | 4(Loss) | true | 1598.57 | 38839.1 | 0.0641318 | 0.0523661 | 1.58827e+06 | 3.20658 | 10.8006 | 2.09249 | 0.0180315 | 6.54612e-05 | 4.33568e-05 | 2560 | 4624.89ms | 65103 |

----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3307.97 | 18769 | 0.0655071 | 0.0825681 | 96746.8 | 1.53136 | 6.0531 | 1.10988 | 0.000680556 | 1.86483e-05 | 1.04402e-05 | 640 | 3056.72ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 2572.38 | 24136 | 0.0364829 | 0.120663 | 379156 | 1.9738 | 8.62555 | 1.28479 | 0.00082338 | 1.84449e-05 | 1.2216e-05 | 4890 | 3604.62ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 2347.23 | 26451.2 | 0.0617295 | 0.0371891 | 341261 | 2.1857 | 7.14111 | 1.07655 | 0.00831917 | 2.82125e-05 | 1.46043e-05 | 1280 | 3971.71ms | 65103 |
| Glaze | 4(Loss) | true | 2066.62 | 30042.9 | 0.0906966 | 0.193559 | 950329 | 2.48868 | 8.95599 | 1.67386 | 0.0145567 | 3.34086e-05 | 2.11324e-05 | 1280 | 4364.02ms | 65103 |

----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16641.3 | 4514.57 | 0.109386 | 0.152517 | 975.481 | 0.318323 | 1.15949 | 0.186905 | 2.53878e-05 | 3.49082e-06 | 6.34695e-07 | 40 | 1191.95ms | 78778 |
| Glaze | 2(Loss) | true | 4594.38 | 16352.3 | 0.17945 | 0.277757 | 1.10218e+06 | 1.11784 | 3.02139 | 0.489248 | 0.000355062 | 2.09846e-05 | 1.13749e-05 | 1280 | 2383.52ms | 78778 |

----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16390.7 | 4583.6 | 0.0712969 | 0.0431976 | 27339.7 | 0.315531 | 1.15281 | 0.185394 | 2.57845e-05 | 9.15349e-06 | 4.88913e-06 | 2560 | 1191.45ms | 78778 |
| Glaze | 2(Loss) | true | 5399.3 | 13914.5 | 0.105501 | 0.552757 | 1.05379e+06 | 0.950791 | 2.95796 | 0.47432 | 0.000347403 | 2.74541e-05 | 1.65073e-05 | 4890 | 2128.88ms | 78778 |

----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12439.5 | 4088.62 | 0.0446473 | 0.0505245 | 8530.68 | 0.415966 | 1.64953 | 0.259324 | 0.000266584 | 3.69157e-06 | 1.18658e-06 | 2560 | 1131.42ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 8701.11 | 5845.28 | 0.115957 | 0.0228602 | 29402.6 | 0.584963 | 2.88495 | 0.291707 | 0.000299603 | 4.42402e-06 | 1.20122e-06 | 640 | 1313.54ms | 53331 |
| Glaze | 3(Loss) | true | 7832.43 | 6493.57 | 0.166975 | 0.187717 | 3526.87 | 0.662188 | 3.02329 | 0.455157 | 0.000811285 | 3.12514e-06 | 0 | 30 | 1370.01ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 7366.54 | 6904.24 | 0.0644784 | 0.0376042 | 12683.5 | 0.705124 | 3.11907 | 0.376779 | 0.00068086 | 3.33999e-06 | 9.66839e-07 | 640 | 1420.1ms | 53331 |

----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13139.1 | 3870.93 | 0.0297966 | 0.0135909 | 6505.4 | 0.396213 | 1.57839 | 0.242804 | 0.000253707 | 4.11828e-06 | 1.52614e-06 | 4890 | 1136.05ms | 53331 |
| Jsonifier (two-stage) | 2(Loss) | true | 9182.48 | 5538.85 | 0.0893213 | 0.0572895 | 31330 | 0.56219 | 2.80704 | 0.273893 | 0.000287796 | 3.31069e-06 | 4.68771e-07 | 1280 | 1316.42ms | 53331 |
| Glaze | 3(Loss) | true | 8452.42 | 6017.26 | 0.104131 | 0.016206 | 12563.3 | 0.613432 | 2.85511 | 0.418068 | 0.000807692 | 3.51578e-06 | 1.11333e-06 | 320 | 1352.09ms | 53331 |
| simdjson (ondemand) | 4(Loss) | true | 7822.75 | 6501.6 | 0.0492304 | 0.0360739 | 13113.4 | 0.659633 | 2.97945 | 0.345315 | 0.00070257 | 2.88587e-06 | 4.98069e-07 | 1280 | 1397.93ms | 53331 |

----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12573.1 | 4938.07 | 0.0911065 | 0.0864026 | 12953.7 | 0.412697 | 1.74186 | 0.272676 | 0.00021118 | 3.07206e-06 | 1.05602e-06 | 640 | 1216.05ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 9015.94 | 6886.37 | 0.266572 | 0.11758 | 107835 | 0.564231 | 2.86153 | 0.263229 | 0.000246676 | 8.97616e-06 | 6.72012e-06 | 320 | 1414.06ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 8196.14 | 7575.16 | 0.0799429 | 0.0294462 | 23470.5 | 0.624219 | 2.79399 | 0.319878 | 0.00056521 | 3.74407e-06 | 1.29602e-06 | 640 | 1488.02ms | 65103 |
| Glaze | 4(Loss) | true | 7490.18 | 8289.12 | 0.108702 | 0.157381 | 3247.5 | 0.691459 | 3.14147 | 0.494509 | 0.00105218 | 1.53603e-06 | 0 | 40 | 1551.1ms | 65103 |

----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13210.4 | 4699.86 | 0.0509205 | 0.00494505 | 14662 | 0.392021 | 1.67803 | 0.258083 | 0.00012704 | 2.38804e-06 | 3.72007e-07 | 2560 | 1218.22ms | 65103 |
| Jsonifier (two-stage) | 2(Loss) | true | 9353.01 | 6638.19 | 0.0406529 | 0.104926 | 35611.6 | 0.545906 | 2.79771 | 0.248637 | 0.000190728 | 3.60291e-06 | 9.80042e-07 | 4890 | 1422.33ms | 65103 |
| simdjson (ondemand) | 3(Loss) | true | 8762.64 | 7085.43 | 0.0759745 | 0.121823 | 37091.8 | 0.589108 | 2.68387 | 0.294948 | 0.000593327 | 4.95609e-06 | 2.29204e-06 | 1280 | 1462.68ms | 65103 |
| Glaze | 4(Loss) | true | 8050.49 | 7712.21 | 0.0894715 | 0.0834019 | 3809.06 | 0.643666 | 3.0073 | 0.464833 | 0.000998994 | 2.88005e-06 | 1.34402e-06 | 80 | 1519.7ms | 65103 |

----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2728.98 | 4127.85 | 0.17835 | 0.0448376 | 2167.98 | 1.90734 | 9.02874 | 1.69125 | 0.00362978 | 1.48154e-05 | 1.05825e-05 | 40 | 1138.91ms | 11812 |
| Glaze | 2(Loss) | true | 1841.25 | 6118.02 | 0.035705 | 0.0992628 | 23334.1 | 2.79265 | 13.7922 | 2.65531 | 0.00198066 | 2.04464e-05 | 7.72152e-06 | 4890 | 1339.2ms | 11812 |
| Jsonifier (two-stage) | 3(Loss) | true | 1698.17 | 6633.5 | 0.0994982 | 0.0813388 | 1742.51 | 3.05394 | 15.3282 | 2.45843 | 0.00601507 | 5.92618e-05 | 5.07958e-05 | 40 | 1396.76ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1340.31 | 8404.61 | 0.0348234 | 0.00685857 | 41887.7 | 3.82934 | 17.0704 | 2.82827 | 0.00438869 | 3.63915e-05 | 1.58066e-05 | 4890 | 1576.34ms | 11812 |

----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3162.49 | 3562 | 0.0578068 | 0.487103 | 10853.9 | 1.63851 | 8.12834 | 1.48205 | 0.00274063 | 1.24675e-05 | 6.3164e-06 | 2560 | 1129.73ms | 11812 |
| Glaze | 2(Loss) | true | 2094.56 | 5378.12 | 0.104718 | 0.00325382 | 2537.43 | 2.47664 | 12.7166 | 2.41348 | 0.00106565 | 3.17474e-05 | 1.90484e-05 | 80 | 1321.08ms | 11812 |
| Jsonifier (two-stage) | 3(Loss) | true | 1829.41 | 6157.6 | 0.0761852 | 0.0398738 | 28169.2 | 2.80559 | 14.4153 | 2.24678 | 0.00553006 | 4.46447e-05 | 1.7924e-05 | 1280 | 1395.83ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 1438.12 | 7832.98 | 0.0513295 | 0.0666175 | 79049.1 | 3.56302 | 16.2084 | 2.63249 | 0.0038087 | 4.0789e-05 | 1.91133e-05 | 4890 | 1564.85ms | 11812 |

----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11461.5 | 982.841 | 0.0827748 | 0.204233 | 3236.47 | 0.465443 | 2.23468 | 0.299865 | 8.52137e-05 | 2.56749e-05 | 9.92024e-06 | 4890 | 822.063ms | 11812 |
| Glaze | 2(Loss) | true | 3668.21 | 3070.92 | 0.105807 | 0.41396 | 27027.3 | 1.42229 | 5.6667 | 0.828734 | 0.000350213 | 2.90356e-05 | 1.27651e-05 | 2560 | 1030.94ms | 11812 |

----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12873.5 | 875.037 | 0.0713597 | 0.180756 | 1906.64 | 0.416911 | 2.18295 | 0.288266 | 8.53002e-05 | 1.36771e-05 | 4.36283e-06 | 4890 | 809.299ms | 11812 |
| Glaze | 2(Loss) | true | 4307.92 | 2614.91 | 0.105074 | 0.148208 | 19325.9 | 1.21351 | 5.38554 | 0.765154 | 0.000663189 | 1.97429e-05 | 5.45658e-06 | 2560 | 981.914ms | 11812 |

----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4005.89 | 6044.08 | 0.0371557 | 0.332747 | 24661.4 | 1.28266 | 5.94541 | 1.08134 | 0.00162072 | 1.46842e-05 | 7.22529e-06 | 4890 | 1330.31ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 2918.59 | 8295.75 | 0.0777529 | 0.0522001 | 13313.6 | 1.74023 | 8.62994 | 1.31027 | 0.00347691 | 1.6494e-05 | 9.72408e-06 | 320 | 1555.12ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2696.53 | 8978.91 | 0.0315711 | 0.0596554 | 39294.8 | 1.90723 | 8.59123 | 1.35032 | 0.00209272 | 1.9501e-05 | 8.81211e-06 | 4890 | 1630.45ms | 25388 |
| Glaze | 4(Loss) | true | 2452.36 | 9872.9 | 0.0557707 | 0.102064 | 38807.2 | 2.09759 | 9.61791 | 1.89332 | 0.00528492 | 2.191e-05 | 1.01549e-05 | 1280 | 1714.71ms | 25388 |

----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4425.3 | 5471.24 | 0.0872111 | 0.0423129 | 14571.2 | 1.17063 | 5.53896 | 0.98649 | 0.00127915 | 7.63156e-06 | 2.21561e-06 | 640 | 1328.45ms | 25388 |
| Jsonifier (two-stage) | 2(Loss) | true | 3185.38 | 7600.94 | 0.0332229 | 0.0172852 | 4081.21 | 1.62686 | 8.22396 | 1.21542 | 0.00339641 | 6.33912e-06 | 1.47708e-06 | 640 | 1545.31ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 2869.44 | 8437.84 | 0.0375016 | 0.0564103 | 25633.1 | 1.78607 | 8.16984 | 1.25516 | 0.00194929 | 1.63555e-05 | 8.50857e-06 | 2560 | 1622.49ms | 25388 |
| Glaze | 4(Loss) | true | 2641.22 | 9166.92 | 0.0430553 | 0.1541 | 39878.7 | 1.94487 | 9.12179 | 1.78206 | 0.00474694 | 1.1155e-05 | 3.61576e-06 | 2560 | 1696.36ms | 25388 |

----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16154.7 | 1843.92 | 0.100373 | 0.124452 | 8769.27 | 0.324743 | 1.51119 | 0.246999 | 0.000114505 | 7.62866e-06 | 2.01347e-06 | 2560 | 909.28ms | 31235 |
| Glaze | 2(Loss) | true | 5184.74 | 5745.33 | 0.0517871 | 0.325 | 43289.3 | 0.998942 | 3.70767 | 0.655611 | 0.00222521 | 1.72254e-05 | 9.66353e-06 | 4890 | 1300.36ms | 31235 |

----
### Google Maps Response Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16953.4 | 1757.05 | 0.123822 | 0.0388758 | 189.331 | 0.311681 | 1.49147 | 0.24242 | 0.00010405 | 4.80231e-06 | 8.00384e-07 | 40 | 907.77ms | 31235 |
| Glaze | 2(Loss) | true | 5808.86 | 5128.03 | 0.210846 | 0.0459273 | 37409.4 | 0.893242 | 3.58611 | 0.627822 | 0.00225408 | 6.20298e-06 | 0 | 320 | 1239.6ms | 31235 |

----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3473.04 | 3243.5 | 0.0976208 | 0.00822225 | 401.026 | 1.47564 | 6.03971 | 1.07924 | 0.0025927 | 1.48154e-05 | 0 | 40 | 1042.99ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 2971.72 | 3790.67 | 0.0809139 | 0.0427508 | 46003 | 1.73847 | 8.96097 | 1.32526 | 0.00264884 | 2.77871e-05 | 9.34892e-06 | 4890 | 1104.48ms | 11812 |
| Glaze | 3(Loss) | true | 2731.35 | 4124.26 | 0.0868979 | 0.00208375 | 16440.7 | 1.89341 | 9.04631 | 1.61768 | 0.0042439 | 8.00298e-06 | 9.92105e-07 | 1280 | 1133.41ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 2592.01 | 4345.97 | 0.137414 | 0.0592854 | 91301.2 | 1.98856 | 9.66788 | 1.55029 | 0.00145234 | 1.84862e-05 | 4.4314e-06 | 2560 | 1155.05ms | 11812 |

----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3574.14 | 3151.75 | 0.107066 | 0.0523793 | 455.474 | 1.46075 | 5.90916 | 1.04436 | 0.00252074 | 1.69319e-05 | 2.11649e-06 | 40 | 1061.2ms | 11812 |
| Jsonifier (two-stage) | 2(Loss) | true | 3025.85 | 3722.86 | 0.0762571 | 0.319614 | 39411.4 | 1.72514 | 8.8306 | 1.29038 | 0.00315531 | 2.44803e-05 | 7.79077e-06 | 4890 | 1153.88ms | 11812 |
| Glaze | 3(Loss) | true | 2805.3 | 4015.54 | 0.0715931 | 0.0986207 | 21157.7 | 1.84774 | 8.86107 | 1.57213 | 0.00424161 | 1.84532e-05 | 7.93684e-06 | 2560 | 1125.25ms | 11812 |
| simdjson (ondemand) | 4(Loss) | true | 2662.08 | 4231.57 | 0.0515522 | 0.00886117 | 3045.63 | 1.95538 | 9.50322 | 1.50889 | 0.00101578 | 8.46597e-06 | 7.93684e-07 | 640 | 1158.59ms | 11812 |

----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5095.56 | 4751.56 | 0.046145 | 0.11507 | 12307.3 | 1.01508 | 5.22381 | 0.704427 | 0.00184521 | 8.12392e-06 | 2.1233e-06 | 2560 | 1204.99ms | 25388 |
| Jsonifier | 2(Loss) | true | 5083.49 | 4762.85 | 0.0530158 | 0.0415579 | 16322.4 | 1.01956 | 4.27864 | 0.719671 | 0.00162389 | 7.09304e-06 | 1.84634e-06 | 2560 | 1210.47ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 4869.64 | 4972.01 | 0.0927386 | 0.211882 | 13607.1 | 1.05268 | 5.12872 | 0.752048 | 0.000726414 | 8.55473e-06 | 2.64643e-06 | 640 | 1219.38ms | 25388 |
| Glaze | 4(Loss) | true | 3518.98 | 6880.38 | 0.148598 | 0.0579816 | 4181.27 | 1.47347 | 6.74035 | 1.21644 | 0.00418603 | 7.87774e-06 | 1.96943e-06 | 40 | 1413.97ms | 25388 |

----
### Google Maps Response Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 5177.38 | 4676.47 | 0.0445712 | 0.170422 | 21244.9 | 0.997589 | 5.16315 | 0.688199 | 0.0017337 | 1.34437e-05 | 4.49466e-06 | 4890 | 1217.65ms | 25388 |
| Jsonifier | 2(Loss) | true | 5077.01 | 4768.93 | 0.0570116 | 0.034611 | 1182.74 | 1.00538 | 4.21782 | 0.703443 | 0.00158022 | 1.20628e-05 | 3.20033e-06 | 160 | 1214.41ms | 25388 |
| simdjson (ondemand) | 3(Loss) | true | 4996.76 | 4845.52 | 0.160596 | 0.1629 | 9688.85 | 1.03892 | 5.05211 | 0.732787 | 0.000585168 | 3.93887e-06 | 0 | 160 | 1218.45ms | 25388 |
| Glaze | 4(Loss) | true | 3558.42 | 6804.11 | 0.0628872 | 0.070149 | 89531.5 | 1.44511 | 6.65381 | 1.19525 | 0.00387529 | 8.1355e-06 | 2.199e-06 | 4890 | 1412.15ms | 25388 |

----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2498.76 | 41338.6 | 0.0264681 | 0.0597587 | 306476 | 2.04516 | 8.74127 | 1.68786 | 0.00287953 | 2.84909e-05 | 1.88076e-05 | 2560 | 4879.21ms | 108313 |
| Glaze | 2(Loss) | true | 2313.85 | 44642.2 | 0.0935422 | 0.182425 | 1.11606e+06 | 2.19735 | 10.5781 | 1.87898 | 0.0028275 | 4.44314e-05 | 3.15492e-05 | 640 | 5184.85ms | 108313 |
| Jsonifier (two-stage) | 3(Loss) | true | 2074.89 | 49783.5 | 0.0247813 | 0.145005 | 389637 | 2.44821 | 11.8101 | 2.03788 | 0.00264477 | 2.22301e-05 | 1.54176e-05 | 2560 | 5731.05ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 1784.49 | 57885.1 | 0.0265959 | 0.0702455 | 606742 | 2.85819 | 13.9766 | 1.91961 | 0.00221151 | 3.8964e-05 | 2.83755e-05 | 2560 | 6539.34ms | 108313 |

----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2908.53 | 35514.7 | 0.0258094 | 0.0118968 | 215086 | 1.74971 | 7.99224 | 1.51392 | 0.00255828 | 1.13783e-05 | 8.13975e-06 | 2560 | 4474.56ms | 108313 |
| Glaze | 2(Loss) | true | 2627.85 | 39307.9 | 0.0371004 | 0.0748493 | 544448 | 1.93217 | 9.89135 | 1.71914 | 0.00240796 | 1.1739e-05 | 8.36335e-06 | 2560 | 4851.6ms | 108313 |
| Jsonifier (two-stage) | 3(Loss) | true | 2357.26 | 43820.1 | 0.0295133 | 0.0111833 | 214088 | 2.14994 | 11.0616 | 1.86414 | 0.00219926 | 1.44114e-05 | 1.05741e-05 | 1280 | 5277.84ms | 108313 |
| simdjson (ondemand) | 4(Loss) | true | 1953.41 | 52879.4 | 0.10893 | 0.078301 | 265432 | 2.59086 | 13.3304 | 1.77138 | 0.00181384 | 4.39698e-05 | 3.64684e-05 | 80 | 6182.58ms | 108313 |

----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16296.6 | 6338.45 | 0.0323707 | 0.0404679 | 20586.4 | 0.31525 | 1.4271 | 0.211517 | 0.000305588 | 8.39233e-06 | 4.32549e-06 | 4890 | 1359.13ms | 108313 |
| Glaze | 2(Loss) | true | 4620.89 | 22354 | 0.0743743 | 0.200055 | 1.35165e+06 | 1.10711 | 3.26704 | 0.411585 | 0.000269835 | 1.96903e-05 | 1.1653e-05 | 4890 | 2966.5ms | 108313 |

----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16571.1 | 6233.46 | 0.0821016 | 0.00797173 | 16762.6 | 0.312814 | 1.4221 | 0.210372 | 0.00030486 | 5.15001e-06 | 2.30813e-06 | 640 | 1354.56ms | 108313 |
| Glaze | 2(Loss) | true | 5062.61 | 20403.6 | 0.145153 | 0.170405 | 1.12272e+06 | 1.01378 | 3.22143 | 0.400848 | 0.000267411 | 2.1141e-05 | 1.39353e-05 | 1280 | 2780.5ms | 108313 |

----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3676.31 | 47647.8 | 0.0347311 | 0.274757 | 350536 | 1.38319 | 6.43187 | 1.21024 | 0.00168134 | 1.61161e-05 | 1.20328e-05 | 1280 | 5508.27ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3105.48 | 56406 | 0.0647017 | 0.0464622 | 1.70487e+06 | 1.62854 | 7.87517 | 1.27656 | 0.00167528 | 2.97397e-05 | 2.05184e-05 | 1280 | 6381.07ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 2845.72 | 61555 | 0.0250716 | 0.0977857 | 609719 | 1.78012 | 8.76186 | 1.15602 | 0.00124081 | 3.64707e-05 | 2.84679e-05 | 2560 | 6883.31ms | 183677 |
| Glaze | 4(Loss) | true | 2599.44 | 67386.8 | 0.0650922 | 0.0211653 | 615685 | 1.94525 | 9.21605 | 1.72525 | 0.00301145 | 2.89911e-05 | 2.09777e-05 | 320 | 7451.07ms | 183677 |

----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4216 | 41548.4 | 0.0351765 | 0.346019 | 546832 | 1.20538 | 5.99249 | 1.10823 | 0.00133535 | 1.02868e-05 | 6.79054e-06 | 2560 | 5079.29ms | 183677 |
| Jsonifier (two-stage) | 2(Loss) | true | 3471.16 | 50463.8 | 0.0545684 | 0.0470351 | 1.94126e+06 | 1.45671 | 7.43352 | 1.174 | 0.00139441 | 1.59949e-05 | 1.08589e-05 | 2560 | 5969.56ms | 183677 |
| simdjson (ondemand) | 3(Loss) | true | 3117.25 | 56193.1 | 0.0407147 | 0.0283283 | 335003 | 1.62243 | 8.37987 | 1.0684 | 0.00100343 | 8.42171e-06 | 5.03601e-06 | 640 | 6512.28ms | 183677 |
| Glaze | 4(Loss) | true | 2838.87 | 61703.4 | 0.0343121 | 0.0538179 | 1.1475e+06 | 1.78359 | 8.79291 | 1.62768 | 0.00269043 | 1.42616e-05 | 9.52972e-06 | 2560 | 7105.37ms | 183677 |

----
### Instruments Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18576.3 | 10984.5 | 0.042035 | 0.0917141 | 104253 | 0.275618 | 1.279 | 0.224422 | 0.000240163 | 5.25386e-06 | 2.71725e-06 | 4890 | 1828.15ms | 213963 |
| Glaze | 2(Loss) | true | 4902.6 | 41621 | 0.115068 | 0.115557 | 1.46796e+06 | 1.02843 | 3.63954 | 0.59794 | 0.000655443 | 1.54159e-05 | 9.20866e-06 | 640 | 4877.3ms | 213963 |

----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 18623.8 | 10956.4 | 0.0458989 | 0.0514173 | 123667 | 0.275066 | 1.27644 | 0.223838 | 0.000243432 | 3.87277e-06 | 1.89242e-06 | 4890 | 1826.18ms | 213963 |
| Glaze | 2(Loss) | true | 5379.91 | 37928.4 | 0.132764 | 0.0241439 | 1.23994e+07 | 0.942289 | 3.61277 | 0.591738 | 0.000651776 | 1.40794e-05 | 9.37035e-06 | 4890 | 4539.2ms | 213963 |

----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7367.13 | 14021.1 | 0.105981 | 0.10511 | 70659.9 | 0.692623 | 2.99061 | 0.639997 | 0.000896736 | 2.10616e-06 | 5.77031e-07 | 320 | 2120.45ms | 108313 |
| Jsonifier (two-stage) | 2(Loss) | true | 4894.64 | 21103.8 | 0.0583961 | 0.144707 | 194401 | 1.03996 | 5.42086 | 0.626942 | 0.000935296 | 7.01093e-06 | 4.1979e-06 | 1280 | 2843.31ms | 108313 |
| simdjson (ondemand) | 3(Loss) | true | 4875.28 | 21187.6 | 0.0275523 | 0.0214868 | 87240.7 | 1.045 | 5.41835 | 0.690398 | 0.00108492 | 5.85687e-06 | 3.68579e-06 | 2560 | 2846.72ms | 108313 |
| Glaze | 4(Loss) | true | 4273.94 | 24168.7 | 0.0532876 | 0.075963 | 424618 | 1.18804 | 5.99365 | 1.14586 | 0.00128885 | 5.00575e-06 | 2.75532e-06 | 2560 | 3143.29ms | 108313 |

----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7922.35 | 13038.5 | 0.0626299 | 0.0543528 | 21338.7 | 0.65232 | 2.83694 | 0.596835 | 0.000828617 | 3.23138e-06 | 1.8465e-06 | 320 | 2044.7ms | 108313 |
| simdjson (ondemand) | 2(Loss) | true | 5200.92 | 19861 | 0.0291548 | 0.190432 | 163957 | 0.981602 | 5.23941 | 0.642342 | 0.000763226 | 8.43197e-06 | 4.88813e-06 | 4890 | 2730.32ms | 108313 |
| Jsonifier (two-stage) | 3(Loss) | true | 5143.15 | 20084.1 | 0.0630073 | 0.0352262 | 204972 | 0.996389 | 5.26715 | 0.583781 | 0.000934134 | 6.4916e-06 | 4.45757e-06 | 1280 | 2757.57ms | 108313 |
| Glaze | 4(Loss) | true | 4562.8 | 22638.6 | 0.0321625 | 0.192699 | 135718 | 1.11842 | 5.81485 | 1.09796 | 0.00113551 | 2.65795e-06 | 1.15046e-06 | 2560 | 2993.7ms | 108313 |

----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9681.22 | 18093.6 | 0.0656078 | 0.0171361 | 4227.49 | 0.533508 | 2.50473 | 0.489854 | 0.000607951 | 1.81478e-06 | 0 | 30 | 2566.04ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 7120.02 | 24602.2 | 0.0399052 | 0.217864 | 123372 | 0.718895 | 3.71732 | 0.431611 | 0.000608839 | 5.46986e-06 | 3.76425e-06 | 1280 | 3190.28ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 7052.91 | 24836.3 | 0.082706 | 0.0421584 | 540078 | 0.720901 | 3.91094 | 0.408641 | 0.000462667 | 3.33466e-06 | 2.08416e-06 | 1280 | 3231.01ms | 183677 |
| Glaze | 4(Loss) | true | 5373.07 | 32601.1 | 0.0883753 | 0.137108 | 265630 | 0.950285 | 5.11608 | 1.0168 | 0.000747185 | 4.72977e-06 | 2.90932e-06 | 320 | 4002.08ms | 183677 |

----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10056 | 17419.3 | 0.0350933 | 0.0106372 | 95664.1 | 0.508007 | 2.414 | 0.464402 | 0.000551254 | 4.8914e-06 | 2.53927e-06 | 2560 | 2482.29ms | 183677 |
| simdjson (ondemand) | 2(Loss) | true | 7563.81 | 23158.7 | 0.0675165 | 0.161228 | 78234.5 | 0.680211 | 3.61203 | 0.403317 | 0.000443612 | 1.42914e-06 | 4.93393e-07 | 320 | 3082.84ms | 183677 |
| Jsonifier (two-stage) | 3(Loss) | true | 7300.69 | 23993.4 | 0.0442462 | 0.24671 | 551116 | 0.694311 | 3.82029 | 0.383189 | 0.00039923 | 3.93462e-06 | 2.79565e-06 | 4890 | 3143.74ms | 183677 |
| Glaze | 4(Loss) | true | 5549.39 | 31565.3 | 0.0466325 | 0.131267 | 554674 | 0.91903 | 5.01079 | 0.988594 | 0.000662176 | 2.39679e-06 | 9.74026e-07 | 2560 | 3908.41ms | 183677 |

----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 863.393 | 2.02599e+06 | 0.128163 | 0.108636 | 5.39378e+08 | 5.8979 | 24.9585 | 5.50452 | 0.0329892 | 0.0835424 | 0.00150502 | 80 | 6318.92ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 746.003 | 2.3448e+06 | 0.192362 | 0.0640679 | 1.62757e+09 | 6.77308 | 29.7578 | 6.21248 | 0.0404562 | 0.148379 | 0.00190256 | 80 | 7293.25ms | 1834197 |
| Glaze | 3(Loss) | true | 675.134 | 2.59093e+06 | 0.120213 | 0.411008 | 7.76078e+08 | 7.5194 | 31.7519 | 6.48995 | 0.0370161 | 0.0868928 | 0.00197728 | 80 | 8117.38ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 639.871 | 2.73372e+06 | 0.193595 | 0.0254297 | 8.40267e+08 | 7.92228 | 34.3253 | 5.9609 | 0.0335858 | 0.152544 | 0.00255534 | 30 | 8515.52ms | 1834197 |

----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 982.652 | 1.78011e+06 | 0.170339 | 0.230143 | 3.67772e+08 | 5.19362 | 21.9793 | 4.81053 | 0.0315565 | 0.0567965 | 0.000887623 | 40 | 6277.93ms | 1834197 |
| Jsonifier (two-stage) | 2(Loss) | true | 828.768 | 2.11063e+06 | 0.120934 | 0.24951 | 5.21209e+08 | 6.11703 | 26.7785 | 5.5189 | 0.0392587 | 0.121695 | 0.00176579 | 80 | 7300.74ms | 1834197 |
| Glaze | 3(Loss) | true | 738.799 | 2.36766e+06 | 0.135405 | 0.15836 | 1.64449e+09 | 6.87942 | 28.7687 | 5.7953 | 0.0354437 | 0.0609044 | 0.00513717 | 160 | 8075.14ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 713.36 | 2.45209e+06 | 0.0671046 | 0.316797 | 4.3321e+08 | 7.09033 | 31.3141 | 5.25932 | 0.0275277 | 0.120032 | 0.00186983 | 160 | 8295.53ms | 1834197 |

----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1981.13 | 925328 | 0.0569908 | 0.190047 | 8.8992e+07 | 2.58176 | 8.61969 | 1.13195 | 0.0031851 | 0.050991 | 0.00102715 | 320 | 5882.76ms | 1922245 |
| Glaze | 2(Loss) | true | 638.191 | 2.73999e+06 | 0.232732 | 0.0430753 | 3.25311e+09 | 8.06495 | 15.9388 | 0.996683 | 0.00180372 | 0.083735 | 0.00283424 | 80 | 8550.85ms | 1833577 |

----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1988.64 | 921832 | 0.0533017 | 0.127802 | 7.72566e+07 | 2.57969 | 8.61936 | 1.13188 | 0.00317767 | 0.0509032 | 0.00088389 | 320 | 5871.69ms | 1922245 |
| Glaze | 2(Loss) | true | 657.869 | 2.65803e+06 | 0.251403 | 0.166328 | 3.57232e+09 | 7.82594 | 15.9375 | 0.996383 | 0.00181244 | 0.0510684 | 0.00298559 | 80 | 8247.63ms | 1833577 |

----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2626.83 | 2.66908e+06 | 0.0919215 | 0.0270256 | 9.63115e+08 | 1.92267 | 8.35709 | 1.58929 | 0.0108205 | 0.061594 | 0.00144103 | 160 | 8331.76ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2540.24 | 2.76007e+06 | 0.14904 | 0.164323 | 1.35374e+09 | 1.99467 | 8.89207 | 1.9936 | 0.00785263 | 0.0342534 | 0.001639 | 80 | 8576.52ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 2327.79 | 3.01198e+06 | 0.222566 | 0.0660226 | 1.34816e+09 | 2.17324 | 9.46178 | 1.52676 | 0.00794235 | 0.0622838 | 0.00186613 | 30 | 9429.06ms | 7351818 |
| Glaze | 4(Loss) | true | 2085.16 | 3.36245e+06 | 0.142722 | 0.381125 | 1.8424e+09 | 2.42272 | 10.9718 | 2.24203 | 0.00970064 | 0.0345712 | 0.00146234 | 80 | 5067.5ms | 7351818 |

----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2868.4 | 2.4443e+06 | 0.0797755 | 0.00881896 | 6.08373e+08 | 1.75563 | 7.6144 | 1.41642 | 0.0104604 | 0.0549191 | 0.00130086 | 160 | 8319.66ms | 7351818 |
| Jsonifier | 2(Loss) | true | 2787.98 | 2.51481e+06 | 0.16364 | 0.00738372 | 5.08054e+08 | 1.82384 | 8.14859 | 1.82048 | 0.00755848 | 0.0275603 | 0.00119472 | 30 | 8571.06ms | 7351818 |
| simdjson (ondemand) | 3(Loss) | true | 2592 | 2.70496e+06 | 0.123 | 0.0933002 | 8.85572e+08 | 1.95925 | 8.71038 | 1.35171 | 0.00640238 | 0.0539917 | 0.001612 | 80 | 9168.15ms | 7351818 |
| Glaze | 4(Loss) | true | 2255.92 | 3.10793e+06 | 0.185595 | 0.249294 | 9.98155e+08 | 2.24438 | 10.2271 | 2.0686 | 0.00931144 | 0.0280563 | 0.00156671 | 30 | 5065.93ms | 7351818 |

----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7235.63 | 1.32052e+06 | 0.151049 | 0.295397 | 6.36563e+08 | 0.700261 | 2.43484 | 0.434285 | 0.000680611 | 0.0252611 | 0.000350305 | 160 | 8364.75ms | 10018896 |
| Glaze | 2(Loss) | true | 3049.7 | 3.10529e+06 | 0.368537 | 0.145357 | 1.04774e+10 | 1.67052 | 4.20237 | 0.484751 | 0.00128986 | 0.0755859 | 0.0130427 | 80 | 9657.41ms | 9930228 |

----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7372.78 | 1.29595e+06 | 0.0989381 | 0.108508 | 5.26082e+08 | 0.689729 | 2.40852 | 0.43324 | 0.000678891 | 0.0251397 | 0.000402798 | 320 | 8226.72ms | 10018896 |
| Glaze | 2(Loss) | true | 4077.27 | 2.32268e+06 | 0.198522 | 0.127112 | 8.50462e+08 | 1.25593 | 4.20195 | 0.484655 | 0.00130646 | 0.0222965 | 0.00060092 | 40 | 7237.87ms | 9930228 |

----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29551.5 | 59192.5 | 0.244165 | 0.0933079 | 1.33684e+07 | 0.172971 | 0.816385 | 0.0710388 | 5.15723e-06 | 0.00298239 | 2.6707e-05 | 640 | 6680.07ms | 1834197 |
| Glaze | 2(Loss) | true | 17287.1 | 101187 | 0.079073 | 0.0328724 | 8.19434e+06 | 0.294045 | 1.25442 | 0.079142 | 5.63598e-06 | 0.00296705 | 3.93096e-05 | 1280 | 5538.18ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 5211.26 | 335663 | 0.28453 | 0.00862398 | 7.29715e+07 | 0.980576 | 5.06453 | 0.312494 | 0.0016652 | 0.0755712 | 0.000235839 | 80 | 8791.5ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4232.65 | 413269 | 0.063118 | 0.217105 | 4.35465e+07 | 1.20062 | 6.36759 | 0.86986 | 0.00436403 | 0.0755489 | 0.000223003 | 640 | 5345.54ms | 1834197 |

----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 29576.5 | 59142.5 | 0.0844633 | 0.136063 | 1.22024e+07 | 0.172971 | 0.816172 | 0.0709886 | 5.04849e-06 | 0.0029379 | 2.64841e-05 | 4890 | 6683.5ms | 1834197 |
| Glaze | 2(Loss) | true | 17403.9 | 100508 | 0.068899 | 0.391937 | 1.22762e+07 | 0.294546 | 1.2542 | 0.0790941 | 5.61703e-06 | 0.0029539 | 4.69903e-05 | 2560 | 5522.74ms | 1834197 |
| Jsonifier (two-stage) | 3(Loss) | true | 5212.78 | 335565 | 0.130584 | 0.14455 | 6.14445e+07 | 0.97777 | 5.06432 | 0.312444 | 0.00154626 | 0.0755333 | 0.000201706 | 320 | 8763.24ms | 1834197 |
| simdjson (ondemand) | 4(Loss) | true | 4224.2 | 414097 | 0.127985 | 0.0402367 | 1.79762e+08 | 1.20407 | 6.36737 | 0.869811 | 0.00436803 | 0.0755222 | 0.000330172 | 640 | 5358.46ms | 1834197 |

----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26384.4 | 265734 | 0.603199 | 0.0198829 | 1.02772e+08 | 0.193089 | 0.779584 | 0.0674514 | 0.000686402 | 0.0157511 | 5.06303e-05 | 40 | 7084.67ms | 7351818 |
| Glaze | 2(Loss) | true | 17796 | 393978 | 0.159567 | 0.180296 | 2.52934e+08 | 0.28892 | 1.25128 | 0.0784042 | 3.88934e-07 | 0.0157267 | 0.000133733 | 640 | 5116.16ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 10848.5 | 646285 | 0.267481 | 0.228446 | 4.78141e+08 | 0.46416 | 2.16804 | 0.110798 | 0.00126474 | 0.042383 | 0.000158243 | 160 | 8298.6ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 9785.47 | 716495 | 0.265016 | 0.581278 | 5.76888e+08 | 0.521082 | 2.48659 | 0.256622 | 0.000948471 | 0.0424295 | 0.000211291 | 160 | 9222.89ms | 7351818 |

----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26212.1 | 267481 | 0.344914 | 0.26788 | 2.7237e+08 | 0.194241 | 0.779529 | 0.0674389 | 0.000686317 | 0.0157453 | 9.0501e-05 | 320 | 7065.6ms | 7351818 |
| Glaze | 2(Loss) | true | 17814.6 | 393567 | 0.501565 | 0.164767 | 3.11732e+08 | 0.289231 | 1.25123 | 0.0783922 | 3.2985e-07 | 0.0157214 | 0.000137354 | 80 | 5124.53ms | 7351818 |
| Jsonifier (two-stage) | 3(Loss) | true | 10884.3 | 644163 | 0.140099 | 0.070264 | 5.21241e+08 | 0.46401 | 2.16799 | 0.110785 | 0.00126758 | 0.0423766 | 0.00010961 | 640 | 8294.88ms | 7351818 |
| simdjson (ondemand) | 4(Loss) | true | 9813.39 | 714456 | 0.142187 | 0.37947 | 6.60469e+08 | 0.520011 | 2.48653 | 0.25661 | 0.000919457 | 0.0424186 | 0.00018825 | 640 | 9221.77ms | 7351818 |

----
### Mesh Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1645.06 | 377151 | 0.213776 | 0.101926 | 2.60021e+07 | 3.10726 | 16.9294 | 3.2115 | 0.00652375 | 0.0160459 | 0.000400877 | 40 | 9915.62ms | 650573 |
| Jsonifier (two-stage) | 2(Loss) | true | 1367.72 | 453627 | 0.196372 | 0.2771 | 3.17406e+07 | 3.70597 | 19.5268 | 3.69318 | 0.0108867 | 0.0543167 | 0.000478348 | 40 | 5897.71ms | 650573 |
| Glaze | 3(Loss) | true | 1330.18 | 466430 | 0.145409 | 0.310922 | 7.35995e+07 | 3.81079 | 18.7135 | 3.61917 | 0.0106389 | 0.0297977 | 0.000507216 | 160 | 6055.4ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1195.61 | 518929 | 0.0621977 | 0.0891966 | 6.66721e+07 | 4.21626 | 21.3715 | 3.22841 | 0.00334876 | 0.0681133 | 0.000638601 | 640 | 6683.28ms | 650573 |

----
### Mesh Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1745.76 | 355394 | 0.0495281 | 0.132728 | 9.91458e+06 | 2.90339 | 15.8261 | 2.95965 | 0.00625404 | 0.0135464 | 0.000268941 | 320 | 9925.18ms | 650573 |
| Glaze | 2(Loss) | true | 1506.21 | 411918 | 0.0810005 | 0.0445498 | 3.56244e+07 | 3.38636 | 17.5091 | 3.35127 | 0.0100581 | 0.00339032 | 2.03426e-05 | 320 | 5662.67ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 1460 | 424957 | 0.119571 | 0.111475 | 4.13105e+07 | 3.4862 | 18.4238 | 3.44139 | 0.0106105 | 0.0487268 | 0.000549506 | 160 | 5861.34ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 1343.72 | 461729 | 0.067038 | 0.0573927 | 3.06596e+07 | 3.78853 | 20.1331 | 2.95255 | 0.00254649 | 0.0175939 | 5.09983e-05 | 320 | 6308.37ms | 650573 |

----
### Mesh Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1957.68 | 320431 | 0.0576112 | 0.0221606 | 1.09051e+07 | 2.61251 | 11.1736 | 1.0107 | 0.000227135 | 0.00598521 | 0.000119575 | 320 | 8369.64ms | 657773 |
| Glaze | 2(Loss) | true | 949.567 | 645472 | 0.0736185 | 0.237487 | 7.22568e+07 | 5.40767 | 11.0376 | 0.71982 | 0.000145618 | 0.0390392 | 0.00084097 | 320 | 8319.63ms | 642692 |

----
### Mesh Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1955.66 | 320762 | 0.0573775 | 0.091203 | 1.08393e+07 | 2.60555 | 11.1727 | 1.01048 | 0.0002257 | 0.00585811 | 0.000131994 | 320 | 8363.6ms | 657773 |
| Glaze | 2(Loss) | true | 982.461 | 623861 | 0.0906134 | 0.183528 | 2.04522e+08 | 5.25504 | 11.0351 | 0.719254 | 0.000149311 | 0.00300448 | 0.000232107 | 640 | 8007.11ms | 642692 |

----
### Mesh Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2222.15 | 457564 | 0.0919705 | 0.0351454 | 2.83348e+07 | 2.29451 | 12.454 | 2.33403 | 0.00454283 | 0.0222131 | 0.000306419 | 160 | 5933.87ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 2170.69 | 468411 | 0.0909555 | 0.163351 | 1.16169e+08 | 2.32439 | 12.5417 | 2.28112 | 0.00517579 | 0.0569999 | 0.000460807 | 640 | 6065.13ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 1900.35 | 535048 | 0.20239 | 0.0830685 | 9.38107e+07 | 2.66953 | 13.5159 | 1.98595 | 0.00178585 | 0.0647585 | 0.000448734 | 80 | 6918.98ms | 1066167 |
| Glaze | 4(Loss) | true | 1789.88 | 568068 | 0.136895 | 0.21644 | 9.67596e+07 | 2.82102 | 14.6104 | 3.01175 | 0.00658278 | 0.029887 | 0.000644693 | 160 | 7298.11ms | 1066167 |

----
### Mesh Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2337.69 | 434950 | 0.076106 | 0.200121 | 3.50644e+07 | 2.16785 | 11.7808 | 2.18043 | 0.00441872 | 0.0193742 | 0.000386003 | 320 | 5946.26ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 2299.33 | 442206 | 0.116232 | 0.0238047 | 8.45384e+07 | 2.18698 | 11.8684 | 2.12753 | 0.00503048 | 0.0516689 | 0.000391812 | 320 | 6059.11ms | 1066167 |
| simdjson (ondemand) | 3(Loss) | true | 2127.79 | 477856 | 0.168313 | 0.0585893 | 2.58756e+07 | 2.40079 | 12.7594 | 1.81743 | 0.00137403 | 0.0312004 | 0.000187353 | 40 | 6535.21ms | 1066167 |
| Glaze | 4(Loss) | true | 1971.71 | 515681 | 0.0679266 | 0.0519703 | 3.92638e+07 | 2.5786 | 13.8754 | 2.84836 | 0.00621314 | 0.00923564 | 1.34975e-05 | 320 | 6989.66ms | 1066167 |

----
### Mesh Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3324.73 | 355984 | 0.0295315 | 0.154321 | 1.41462e+07 | 1.53051 | 6.49445 | 0.680286 | 0.000149752 | 0.013966 | 0.000169533 | 1280 | 9302.66ms | 1241040 |
| Glaze | 2(Loss) | true | 1695.81 | 689448 | 0.0993233 | 0.0548277 | 1.50057e+08 | 3.01707 | 6.85343 | 0.617947 | 0.000107137 | 0.0330299 | 0.000548227 | 320 | 8855.24ms | 1225970 |

----
### Mesh Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3341.76 | 354169 | 0.0446434 | 0.033864 | 1.59999e+07 | 1.51944 | 6.4745 | 0.67978 | 0.000149233 | 0.0138404 | 0.000170672 | 640 | 9241.68ms | 1241040 |
| Glaze | 2(Loss) | true | 1785.56 | 654796 | 0.121506 | 0.150532 | 5.06403e+07 | 2.90636 | 6.85156 | 0.61753 | 0.000102317 | 0.0118941 | 0.00024811 | 80 | 8477.9ms | 1225970 |

----
### Mesh Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3885.6 | 159675 | 0.0293952 | 0.0839805 | 2.81994e+06 | 1.30607 | 7.24766 | 1.27628 | 0.00150577 | 0.00181871 | 2.59147e-05 | 1280 | 8516.33ms | 650573 |
| Glaze | 2(Loss) | true | 3187.73 | 194632 | 0.103673 | 0.153126 | 2.60578e+07 | 1.60576 | 7.8708 | 1.46636 | 0.00288971 | 0.00378304 | 5.60684e-05 | 640 | 5192.3ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2768.36 | 224116 | 0.0543827 | 0.0497903 | 9.50708e+06 | 1.83916 | 10.2875 | 1.59758 | 0.00293711 | 0.010727 | 9.23897e-05 | 640 | 5934.27ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2329.33 | 266358 | 0.0527722 | 0.0181543 | 1.26451e+07 | 2.19568 | 11.8243 | 1.56743 | 0.000659056 | 0.0233306 | 0.000142848 | 640 | 7010.26ms | 650573 |

----
### Mesh Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3919.67 | 158287 | 0.112539 | 0.0827661 | 2.53855e+06 | 1.30512 | 7.24585 | 1.27586 | 0.0015079 | 0.00168849 | 1.393e-05 | 80 | 8543.25ms | 650573 |
| Glaze | 2(Loss) | true | 3506.11 | 176958 | 0.19153 | 0.0352114 | 9.18975e+06 | 1.45915 | 7.85186 | 1.46212 | 0.00286569 | 1.40261e-06 | 7.30126e-07 | 80 | 9471.07ms | 650573 |
| Jsonifier (two-stage) | 3(Loss) | true | 2754.68 | 225229 | 0.0856511 | 0.108653 | 2.38174e+07 | 1.83638 | 10.2857 | 1.59716 | 0.00291559 | 0.0102781 | 9.20967e-05 | 640 | 5946.83ms | 650573 |
| simdjson (ondemand) | 4(Loss) | true | 2428.68 | 255461 | 0.0586536 | 0.0791413 | 7.18438e+06 | 2.09324 | 11.8049 | 1.56296 | 0.000649682 | 0.00191536 | 1.52702e-05 | 320 | 6692.72ms | 650573 |

----
### Mesh Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4794.03 | 212092 | 0.0532664 | 0.162278 | 1.63367e+07 | 1.061 | 5.72701 | 0.994707 | 0.00100905 | 0.0039122 | 9.19041e-05 | 1280 | 5608.42ms | 1066167 |
| Jsonifier (two-stage) | 2(Loss) | true | 4150.97 | 244949 | 0.115334 | 0.05198 | 5.10792e+07 | 1.21433 | 6.86949 | 0.992205 | 0.0011152 | 0.021093 | 0.000173243 | 640 | 6462.54ms | 1066167 |
| Glaze | 3(Loss) | true | 4086.53 | 248812 | 0.0900179 | 0.0316881 | 3.21055e+07 | 1.24252 | 6.74921 | 1.34532 | 0.0018022 | 0.00857635 | 0.000102049 | 640 | 6555.64ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3513.02 | 289431 | 0.189252 | 0.0324281 | 4.80057e+07 | 1.44693 | 7.68948 | 0.972286 | 0.000274453 | 0.0308047 | 0.00019777 | 160 | 7589.13ms | 1066167 |

----
### Mesh Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4811.95 | 211302 | 0.155814 | 0.0432239 | 1.38749e+08 | 1.05956 | 5.72591 | 0.994449 | 0.000997212 | 0.00371303 | 6.92705e-05 | 1280 | 5591.69ms | 1066167 |
| Glaze | 2(Loss) | true | 4309.45 | 235941 | 0.0362143 | 0.187183 | 9.34498e+06 | 1.17974 | 6.7376 | 1.34271 | 0.00175476 | 0.00116771 | 5.78372e-06 | 1280 | 6206.17ms | 1066167 |
| Jsonifier (two-stage) | 3(Loss) | true | 4139.65 | 245619 | 0.114363 | 0.0585077 | 5.0498e+07 | 1.21536 | 6.86838 | 0.991947 | 0.00110369 | 0.0206919 | 0.000161424 | 640 | 6457.4ms | 1066167 |
| simdjson (ondemand) | 4(Loss) | true | 3688.91 | 275630 | 0.0679491 | 0.274674 | 1.12246e+07 | 1.38089 | 7.67763 | 0.969558 | 0.000257315 | 0.0122075 | 9.95623e-05 | 320 | 7251.23ms | 1066167 |

----
### Semantic Scholar Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1605.35 | 5.102e+06 | 0.35262 | 0.265681 | 9.70994e+09 | 3.17496 | 9.85085 | 2.01182 | 0.0204333 | 0.0950624 | 0.0168204 | 30 | 7732.48ms | 8588350 |
| Glaze | 2(Loss) | true | 1423.37 | 5.7543e+06 | 0.1853 | 0.0584361 | 4.54775e+09 | 3.5781 | 13.5415 | 2.65127 | 0.0281729 | 0.0920272 | 0.0151137 | 40 | 8678.9ms | 8588350 |
| Jsonifier (two-stage) | 3(Loss) | true | 1355.32 | 6.04323e+06 | 0.215859 | 0.146341 | 1.36134e+10 | 3.7376 | 12.9627 | 2.26604 | 0.0301719 | 0.122555 | 0.0293838 | 80 | 9112.37ms | 8588350 |
| simdjson (ondemand) | 4(Loss) | true | 1325.1 | 6.18104e+06 | 0.243645 | 0.0200994 | 6.80393e+09 | 3.81808 | 11.9693 | 2.14532 | 0.0301059 | 0.133445 | 0.0375873 | 30 | 9329.23ms | 8588350 |

----
### Semantic Scholar Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2325.37 | 3.52223e+06 | 0.215227 | 0.0171775 | 1.72405e+09 | 2.17863 | 7.05071 | 1.3597 | 0.0131146 | 0.0505238 | 0.00869041 | 30 | 7237.21ms | 8588350 |
| Glaze | 2(Loss) | true | 1995.8 | 4.10387e+06 | 0.117537 | 0.0681731 | 1.86133e+09 | 2.54533 | 10.6165 | 1.97133 | 0.0191415 | 0.0466679 | 0.00730184 | 80 | 8143.72ms | 8588350 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 1892.24 | 4.32847e+06 | 0.196933 | 0.27262 | 2.90647e+09 | 2.66686 | 9.04519 | 1.46673 | 0.0203372 | 0.0858056 | 0.0223299 | 40 | 8547.96ms | 8588350 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1887.08 | 4.34029e+06 | 0.259915 | 0.360994 | 3.81787e+09 | 2.68144 | 10.1632 | 1.61411 | 0.0228236 | 0.0770697 | 0.016161 | 30 | 8605.2ms | 8588350 |

----
### Semantic Scholar Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11502.5 | 712081 | 0.568162 | 0.891352 | 1.30946e+09 | 0.44384 | 1.04024 | 0.150645 | 0.00614782 | 0.0500487 | 0.00255092 | 80 | 9279.45ms | 8588566 |
| Glaze | 2(Loss) | true | 3760.37 | 2.17816e+06 | 0.480149 | 0.0752413 | 8.7503e+09 | 1.35383 | 2.5788 | 0.365741 | 0.0126098 | 0.0955154 | 0.0227972 | 80 | 6806.35ms | 8588562 |

----
### Semantic Scholar Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11510.2 | 711604 | 0.26346 | 0.550682 | 2.2495e+09 | 0.442169 | 1.04017 | 0.15063 | 0.00616122 | 0.0500841 | 0.00263816 | 640 | 9209ms | 8588566 |
| Glaze | 2(Loss) | true | 5434.67 | 1.50712e+06 | 0.33082 | 0.184311 | 3.9774e+09 | 0.93387 | 2.57761 | 0.365457 | 0.0125579 | 0.047299 | 0.00357395 | 160 | 9580.84ms | 8588562 |

----
### Semantic Scholar Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1974.96 | 5.0113e+06 | 0.166349 | 0.23944 | 5.55948e+09 | 2.58209 | 8.97624 | 1.78348 | 0.0170753 | 0.0818762 | 0.0156503 | 80 | 7580.5ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 1559.66 | 6.34571e+06 | 0.271398 | 0.166334 | 1.18641e+10 | 3.25746 | 10.1205 | 1.78568 | 0.0244864 | 0.115889 | 0.0345704 | 40 | 9525.1ms | 10377903 |
| Jsonifier (two-stage) | 3(Loss) | true | 1542.47 | 6.41641e+06 | 0.359088 | 0.279244 | 1.5926e+10 | 3.27662 | 11.5689 | 1.96901 | 0.0248107 | 0.106376 | 0.0268978 | 30 | 9658.93ms | 10377903 |
| Glaze | 4(Loss) | true | 1519.7 | 6.51257e+06 | 0.165798 | 0.314632 | 9.32728e+09 | 3.35793 | 12.6066 | 2.48728 | 0.0247927 | 0.0805407 | 0.0166992 | 80 | 9801.92ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2918.18 | 3.39154e+06 | 0.151317 | 0.0576415 | 2.10697e+09 | 1.74452 | 6.65958 | 1.24401 | 0.0109286 | 0.0448395 | 0.00760831 | 80 | 7098.1ms | 10377903 |
| simdjson (ondemand) | 2(Loss) | true | 2226.18 | 4.44578e+06 | 0.146889 | 0.0621012 | 3.41166e+09 | 2.26445 | 7.70086 | 1.22423 | 0.0164125 | 0.0764932 | 0.0207771 | 80 | 8757.82ms | 10377903 |
| Jsonifier (two-stage) | 3(Loss) | true | 2100.82 | 4.71108e+06 | 0.183148 | 0.351885 | 5.95576e+09 | 2.4012 | 9.25209 | 1.4295 | 0.0187204 | 0.0692773 | 0.015128 | 80 | 9139.26ms | 10377903 |
| Glaze | 4(Loss) | true | 2055.73 | 4.81441e+06 | 0.0975923 | 0.124799 | 1.76607e+09 | 2.48004 | 10.186 | 1.92488 | 0.0172983 | 0.0422798 | 0.00911969 | 80 | 9219.83ms | 10377903 |

----
### Semantic Scholar Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4839.86 | 2.18298e+06 | 0.412352 | 0.210747 | 6.48223e+09 | 1.03559 | 2.43114 | 0.336222 | 0.0164645 | 0.0857328 | 0.00680081 | 80 | 6805.38ms | 11078530 |
| Glaze | 2(Loss) | true | 3797.52 | 2.78216e+06 | 0.250879 | 0.55612 | 7.79492e+09 | 1.33937 | 2.93117 | 0.455174 | 0.00969666 | 0.0832005 | 0.0241933 | 160 | 8729.56ms | 11078526 |

----
### Semantic Scholar Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10277.2 | 1.02804e+06 | 0.749278 | 0.0655683 | 4.74673e+09 | 0.494529 | 1.1716 | 0.184731 | 0.00636718 | 0.0595303 | 0.00405616 | 80 | 6587.89ms | 11078530 |
| Glaze | 2(Loss) | true | 5307.07 | 1.9908e+06 | 0.363031 | 0.0134606 | 4.17861e+09 | 0.955291 | 2.93025 | 0.454957 | 0.00970042 | 0.0404164 | 0.005079 | 80 | 6213.25ms | 11078526 |

----
### Semantic Scholar Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6997.18 | 1.17054e+06 | 0.345551 | 0.148315 | 4.90817e+08 | 0.731503 | 2.02062 | 0.400032 | 0.00604295 | 0.0236355 | 0.000337193 | 30 | 7484.89ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5322.01 | 1.53898e+06 | 0.176143 | 0.0690859 | 1.17577e+09 | 0.951123 | 3.27885 | 0.397255 | 0.0110617 | 0.049534 | 0.000473019 | 160 | 9784.02ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 4890.62 | 1.67473e+06 | 0.354767 | 0.110747 | 1.41201e+09 | 1.03447 | 3.29932 | 0.397622 | 0.0108551 | 0.052218 | 0.000599213 | 40 | 5216.07ms | 8588350 |
| Glaze | 4(Loss) | true | 4221.93 | 1.93999e+06 | 0.216485 | 0.277512 | 1.41105e+09 | 1.20715 | 4.50898 | 0.735511 | 0.00721476 | 0.0240773 | 0.000664388 | 80 | 6021.91ms | 8588350 |

----
### Semantic Scholar Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7633.93 | 1.07291e+06 | 0.131503 | 0.0887226 | 6.37009e+08 | 0.664987 | 1.77081 | 0.345317 | 0.00597153 | 0.0191544 | 0.000349814 | 320 | 7365.8ms | 8588350 |
| Jsonifier (two-stage) | 2(Loss) | true | 5726.43 | 1.4303e+06 | 0.105968 | 0.0480208 | 7.35103e+08 | 0.879191 | 3.02933 | 0.34261 | 0.0108212 | 0.0450625 | 0.000411241 | 320 | 9632.25ms | 8588350 |
| simdjson (ondemand) | 3(Loss) | true | 5413.02 | 1.51311e+06 | 0.245731 | 0.0526943 | 5.52994e+08 | 0.935914 | 3.03568 | 0.339881 | 0.0102388 | 0.0453719 | 0.000436033 | 40 | 10153.4ms | 8588350 |
| Glaze | 4(Loss) | true | 4546.91 | 1.80133e+06 | 0.141985 | 0.159041 | 1.04663e+09 | 1.12436 | 4.2526 | 0.679994 | 0.00699126 | 0.0190213 | 0.00057387 | 160 | 5907.33ms | 8588350 |

----
### Semantic Scholar Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7301.39 | 1.35551e+06 | 0.163206 | 0.11018 | 7.83074e+08 | 0.699383 | 2.09484 | 0.386296 | 0.00515337 | 0.0224604 | 0.000418261 | 160 | 8653.44ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 5840.83 | 1.69448e+06 | 0.29288 | 0.0650862 | 1.97033e+09 | 0.866484 | 3.11187 | 0.34073 | 0.00864052 | 0.04661 | 0.000576183 | 80 | 5323.17ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 5606.22 | 1.76538e+06 | 0.242809 | 0.0396579 | 1.46994e+09 | 0.905037 | 2.94565 | 0.339395 | 0.00855387 | 0.0488897 | 0.000839099 | 80 | 5541.73ms | 10377903 |
| Glaze | 4(Loss) | true | 4517.71 | 2.19074e+06 | 0.16661 | 0.157094 | 1.0658e+09 | 1.12528 | 4.50045 | 0.764535 | 0.00639748 | 0.0228392 | 0.000800077 | 80 | 6811.78ms | 10377903 |

----
### Semantic Scholar Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7878.37 | 1.25624e+06 | 0.386481 | 0.159312 | 9.42894e+08 | 0.645609 | 1.8883 | 0.34106 | 0.00503021 | 0.0186427 | 0.000484428 | 40 | 8517.82ms | 10377903 |
| Jsonifier (two-stage) | 2(Loss) | true | 6244.27 | 1.585e+06 | 0.161823 | 0.110816 | 1.05258e+09 | 0.808744 | 2.90501 | 0.295424 | 0.00848539 | 0.042658 | 0.000558282 | 160 | 5223.4ms | 10377903 |
| simdjson (ondemand) | 3(Loss) | true | 6160.08 | 1.60666e+06 | 0.177945 | 0.0108214 | 1.30778e+09 | 0.825039 | 2.72736 | 0.291603 | 0.00805173 | 0.0430805 | 0.000578186 | 160 | 5272.03ms | 10377903 |
| Glaze | 4(Loss) | true | 4814.8 | 2.05557e+06 | 0.127883 | 0.273053 | 1.10562e+09 | 1.05807 | 4.2887 | 0.718728 | 0.00616983 | 0.0185947 | 0.000599393 | 160 | 6691.25ms | 10377903 |

----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2089.33 | 213119 | 0.0593021 | 0.0745827 | 1.02226e+07 | 2.44413 | 7.3107 | 1.40476 | 0.0109493 | 0.0132841 | 0.000284636 | 640 | 5656.14ms | 466906 |
| Glaze | 2(Loss) | true | 1872.08 | 237851 | 0.0844033 | 0.0412969 | 1.28967e+07 | 2.73461 | 10.0179 | 1.80573 | 0.0125613 | 0.0101716 | 0.000277257 | 320 | 6294.41ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 1725.73 | 258022 | 0.0901195 | 0.201556 | 6.92086e+07 | 2.93918 | 9.57987 | 1.56705 | 0.0167919 | 0.0274119 | 0.000483346 | 1280 | 6798.56ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 1698.73 | 262122 | 0.0848539 | 0.05775 | 6.33231e+07 | 2.97541 | 10.1444 | 1.57566 | 0.0116751 | 0.041566 | 0.000431096 | 1280 | 6889.27ms | 466906 |

----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2742.73 | 162348 | 0.0588455 | 0.135153 | 5.84117e+06 | 1.85979 | 5.81927 | 1.06264 | 0.00807249 | 0.00241644 | 8.36457e-05 | 640 | 5087.23ms | 466906 |
| Glaze | 2(Loss) | true | 2364.33 | 188331 | 0.0565305 | 0.0574793 | 7.25418e+06 | 2.14857 | 8.52647 | 1.46348 | 0.00968 | 0.00225959 | 9.07102e-05 | 640 | 5731.44ms | 466906 |
| Jsonifier (two-stage) | 3(Loss) | true | 2214.8 | 201046 | 0.232682 | 0.0955894 | 3.50137e+07 | 2.30442 | 8.08967 | 1.22562 | 0.0129831 | 0.00699873 | 0.00024997 | 160 | 6152.88ms | 466906 |
| simdjson (ondemand) | 4(Loss) | true | 2191.71 | 203163 | 0.0837707 | 0.0251754 | 3.70753e+07 | 2.31431 | 8.61707 | 1.22317 | 0.00819834 | 0.00809628 | 0.000134457 | 1280 | 6134.77ms | 466906 |

----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20590.6 | 22044.3 | 0.0721285 | 0.0904177 | 80901.4 | 0.248371 | 1.01869 | 0.137207 | 0.000259026 | 9.10999e-05 | 5.61373e-06 | 320 | 2969.11ms | 475954 |
| Glaze | 2(Loss) | true | 6277.23 | 72309.8 | 0.175265 | 0.072119 | 4.11172e+07 | 0.809042 | 2.36564 | 0.337417 | 0.00034935 | 0.0169946 | 8.99123e-05 | 2560 | 7981.92ms | 475954 |

----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 20839.9 | 21780.6 | 0.175555 | 0.134038 | 43861.7 | 0.247503 | 1.01742 | 0.136906 | 0.000263261 | 9.74184e-05 | 1.4007e-05 | 30 | 2950.29ms | 475954 |
| Glaze | 2(Loss) | true | 6971.69 | 65106.9 | 0.182951 | 0.0288835 | 6.93793e+07 | 0.729821 | 2.35216 | 0.334371 | 0.00032852 | 0.000272326 | 3.93939e-05 | 4890 | 7273.68ms | 475954 |

----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2660.35 | 226383 | 0.0628523 | 0.0232894 | 1.29572e+07 | 1.92346 | 5.95558 | 1.11828 | 0.00804664 | 0.0188996 | 0.000293456 | 640 | 5985.49ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 2217.91 | 271543 | 0.103211 | 0.046534 | 5.02699e+07 | 2.29006 | 7.83482 | 1.1807 | 0.00896284 | 0.0450929 | 0.000393296 | 640 | 7171.03ms | 631514 |
| Jsonifier (two-stage) | 3(Loss) | true | 2147.96 | 280387 | 0.362244 | 0.107753 | 8.25292e+07 | 2.35437 | 7.80479 | 1.21756 | 0.0123934 | 0.0348023 | 0.000517843 | 80 | 7343.02ms | 631514 |
| Glaze | 4(Loss) | true | 2053.23 | 293323 | 0.0399523 | 0.239056 | 1.75786e+07 | 2.48983 | 9.01742 | 1.6781 | 0.0109472 | 0.0171683 | 0.000290854 | 1280 | 7691.85ms | 631514 |

----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3450.78 | 174528 | 0.0590088 | 0.191314 | 6.78805e+06 | 1.48377 | 4.85364 | 0.865884 | 0.00590949 | 0.00463929 | 0.000109108 | 640 | 5415.47ms | 631514 |
| simdjson (ondemand) | 2(Loss) | true | 2847.61 | 211496 | 0.136403 | 0.174584 | 2.6632e+07 | 1.78082 | 6.70449 | 0.920306 | 0.00601907 | 0.0129551 | 0.000160873 | 320 | 6392.7ms | 631514 |
| Jsonifier (two-stage) | 3(Loss) | true | 2693.65 | 223585 | 0.147692 | 0.10499 | 3.48939e+07 | 1.87314 | 6.70445 | 0.965578 | 0.0098547 | 0.014078 | 0.000151922 | 320 | 6694.75ms | 631514 |
| Glaze | 4(Loss) | true | 2499.38 | 240963 | 0.0724304 | 0.285299 | 9.7475e+06 | 2.02727 | 7.91797 | 1.42613 | 0.0086122 | 0.00441117 | 0.000101289 | 320 | 7099.34ms | 631514 |

----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10208 | 66925.6 | 0.0320691 | 0.0369876 | 2.25251e+06 | 0.49587 | 1.9477 | 0.265239 | 0.000357159 | 0.0022065 | 3.05482e-05 | 4890 | 7459.67ms | 716365 |
| Glaze | 2(Loss) | true | 4647.06 | 147013 | 0.10103 | 0.00967321 | 5.64749e+07 | 1.09334 | 2.81907 | 0.463935 | 0.000523186 | 0.0503877 | 0.000186733 | 2560 | 7947.36ms | 716365 |

----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10258.3 | 66597.5 | 0.0819644 | 0.0807998 | 1.90698e+06 | 0.495453 | 1.94684 | 0.265045 | 0.000362632 | 0.00222391 | 2.49175e-05 | 640 | 7434.39ms | 716365 |
| Glaze | 2(Loss) | true | 5768.5 | 118433 | 0.109977 | 0.243553 | 2.1715e+07 | 0.879032 | 2.80855 | 0.46142 | 0.000553998 | 0.00708132 | 5.52366e-05 | 1280 | 6434.55ms | 716365 |

----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12283.8 | 36249.2 | 0.0481083 | 0.0618167 | 389266 | 0.416752 | 1.62853 | 0.292853 | 0.000561355 | 8.23239e-06 | 6.12911e-06 | 1280 | 4351.11ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 8877.87 | 50155.7 | 0.0639666 | 0.0613342 | 164690 | 0.569526 | 2.8884 | 0.239474 | 0.00047448 | 3.81501e-06 | 2.71736e-06 | 160 | 5745.94ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 7280.5 | 61160.1 | 0.0703482 | 0.0592597 | 1.18474e+06 | 0.702636 | 3.40766 | 0.367282 | 0.000798712 | 7.66013e-06 | 4.59474e-06 | 640 | 6903.1ms | 466906 |
| Glaze | 4(Loss) | true | 3707.55 | 120100 | 0.0615988 | 0.0682358 | 3.50276e+06 | 1.38047 | 5.59692 | 0.983444 | 0.00144179 | 9.5576e-06 | 5.80952e-06 | 640 | 6518.93ms | 466906 |

----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12721.2 | 35002.6 | 0.17563 | 0.151349 | 604673 | 0.403266 | 1.5943 | 0.284865 | 0.000540955 | 2.26223e-06 | 1.20474e-06 | 160 | 4375.24ms | 466906 |
| Jsonifier (two-stage) | 2(Loss) | true | 9042.37 | 49243.3 | 0.0899618 | 0.0646953 | 1.256e+06 | 0.559378 | 2.85416 | 0.231486 | 0.000453062 | 7.28533e-06 | 4.72526e-06 | 640 | 5760.82ms | 466906 |
| simdjson (ondemand) | 3(Loss) | true | 7327.03 | 60771.7 | 0.0562155 | 0.0180818 | 1.49391e+06 | 0.690456 | 3.3714 | 0.359428 | 0.000831814 | 7.85088e-06 | 4.59809e-06 | 1280 | 6874.66ms | 466906 |
| Glaze | 4(Loss) | true | 3724.9 | 119540 | 0.0415924 | 0.0817093 | 3.16422e+06 | 1.37072 | 5.55049 | 0.973044 | 0.00139955 | 1.00479e-05 | 7.12135e-06 | 1280 | 6529.29ms | 466906 |

----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13624.4 | 44204.4 | 0.0598422 | 0.211834 | 1.79138e+06 | 0.371729 | 1.5437 | 0.25775 | 0.000516063 | 6.28883e-06 | 4.13132e-06 | 2560 | 5166.1ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 10102.9 | 59612.3 | 0.0262736 | 0.249167 | 1.19955e+06 | 0.501948 | 2.62558 | 0.193975 | 0.000241109 | 7.93173e-06 | 6.322e-06 | 4890 | 6718.34ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8620.69 | 69862 | 0.0485377 | 0.175364 | 735902 | 0.591407 | 2.85404 | 0.287649 | 0.000609827 | 4.21482e-05 | 7.38553e-06 | 640 | 7755.61ms | 631514 |
| Glaze | 4(Loss) | true | 4277.36 | 140801 | 0.0591756 | 0.0554878 | 2.22152e+06 | 1.19901 | 5.21115 | 0.939775 | 0.001491 | 8.0115e-06 | 6.2845e-06 | 320 | 7598.77ms | 631514 |

----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14035.3 | 42910.4 | 0.0501088 | 0.068096 | 1.18357e+06 | 0.363257 | 1.51837 | 0.251844 | 0.000506687 | 4.95832e-06 | 3.42184e-06 | 2560 | 5140.08ms | 631514 |
| Jsonifier (two-stage) | 2(Loss) | true | 10224.6 | 58903 | 0.116421 | 0.0640315 | 1.50483e+06 | 0.49408 | 2.60026 | 0.188069 | 0.000240929 | 5.99254e-06 | 2.64246e-06 | 320 | 6707.09ms | 631514 |
| simdjson (ondemand) | 3(Loss) | true | 8708.62 | 69156.6 | 0.0386075 | 0.0548973 | 3.48594e+06 | 0.583494 | 2.82722 | 0.281842 | 0.000625393 | 7.11699e-05 | 1.09653e-05 | 4890 | 7737.14ms | 631514 |
| Glaze | 4(Loss) | true | 4293.58 | 140269 | 0.0250091 | 0.143448 | 3.15038e+06 | 1.18534 | 5.1768 | 0.932086 | 0.00142615 | 1.18756e-05 | 9.86469e-06 | 2560 | 7567.66ms | 631514 |

----
### Update Center Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1292.19 | 393341 | 0.0612751 | 0.0966249 | 3.71781e+07 | 3.93574 | 11.3956 | 2.34622 | 0.038281 | 0.0301398 | 0.000607332 | 640 | 5106.51ms | 532959 |
| Glaze | 2(Loss) | true | 1013.01 | 501740 | 0.169367 | 0.245626 | 5.77703e+07 | 5.02825 | 15.7703 | 3.05373 | 0.0540155 | 0.0240458 | 0.00079319 | 80 | 6490.53ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 948.274 | 535994 | 0.0920154 | 0.0837411 | 7.7838e+07 | 5.37442 | 16.2252 | 2.84368 | 0.0576318 | 0.0601383 | 0.00120256 | 320 | 6913.11ms | 532959 |
| simdjson (ondemand) | 4(Loss) | true | 923.796 | 550196 | 0.128891 | 0.336444 | 8.04637e+07 | 5.51377 | 15.0913 | 2.79004 | 0.0518059 | 0.0765578 | 0.00124188 | 160 | 7098.36ms | 532959 |

----
### Update Center Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1916.34 | 265230 | 0.0579063 | 0.420492 | 1.50965e+07 | 2.65098 | 8.37571 | 1.6401 | 0.0252826 | 0.0163764 | 0.000332753 | 640 | 9850.18ms | 532959 |
| Glaze | 2(Loss) | true | 1361.49 | 373318 | 0.0595125 | 0.122824 | 3.15904e+07 | 3.74255 | 12.7438 | 2.34765 | 0.0403423 | 0.0130202 | 0.000360297 | 640 | 6298.03ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 1307.5 | 388733 | 0.075661 | 0.00597176 | 2.7682e+07 | 3.89521 | 11.9072 | 2.03957 | 0.031714 | 0.0412006 | 0.000468393 | 320 | 6467.32ms | 532959 |
| Jsonifier (two-stage) | 4(Loss) | true | 1256.8 | 404415 | 0.0597196 | 0.0846533 | 3.73309e+07 | 4.04285 | 13.2043 | 2.13734 | 0.0445641 | 0.0396566 | 0.000678998 | 640 | 6698.03ms | 532959 |

----
### Update Center Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15132.9 | 35653.5 | 0.156072 | 0.198507 | 1.51413e+07 | 0.335738 | 1.33432 | 0.20115 | 2.41257e-05 | 0.0192408 | 6.75256e-05 | 4890 | 4341.75ms | 565748 |
| Glaze | 2(Loss) | true | 3187.3 | 169278 | 0.11833 | 0.308451 | 1.02714e+08 | 1.5883 | 3.82046 | 0.587454 | 0.0168673 | 0.0912411 | 0.000436623 | 2560 | 9098.31ms | 565748 |

----
### Update Center Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15253.8 | 35370.7 | 0.143467 | 0.727702 | 1.25922e+07 | 0.332284 | 1.33324 | 0.200904 | 4.27185e-05 | 0.0185735 | 8.82488e-05 | 4890 | 4305.87ms | 565748 |
| Glaze | 2(Loss) | true | 3821.3 | 141193 | 0.373816 | 0.151394 | 4.45717e+07 | 1.33562 | 3.80671 | 0.584167 | 0.0170369 | 0.02521 | 0.000479399 | 160 | 7564.42ms | 565748 |

----
### Update Center Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1528.81 | 439645 | 0.0865039 | 0.0878831 | 9.2567e+07 | 3.33512 | 9.80437 | 1.95142 | 0.0290077 | 0.0326214 | 0.000676886 | 640 | 5706.67ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1197.61 | 561232 | 0.262265 | 0.103446 | 8.6661e+07 | 4.24349 | 11.7313 | 2.12564 | 0.0383416 | 0.0721971 | 0.00101396 | 40 | 7247.19ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1166.52 | 576190 | 0.100977 | 0.314189 | 2.16649e+08 | 4.33013 | 13.3562 | 2.26619 | 0.0431728 | 0.0623695 | 0.00108089 | 640 | 7438.66ms | 704785 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1165.03 | 576925 | 0.171694 | 0.0657019 | 7.84946e+07 | 4.36021 | 13.8097 | 2.68216 | 0.0423179 | 0.0262708 | 0.000760196 | 80 | 7442.44ms | 704785 |

----
### Update Center Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2159.6 | 311232 | 0.0583934 | 0.0799304 | 2.11386e+07 | 2.35259 | 7.51875 | 1.41711 | 0.0192927 | 0.0192748 | 0.000385645 | 640 | 5511.92ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 1687.05 | 398408 | 0.109642 | 0.0454098 | 1.2212e+08 | 3.02087 | 9.32371 | 1.55809 | 0.0234635 | 0.0427901 | 0.000615886 | 640 | 6592.92ms | 704785 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 1517.27 | 442989 | 0.199942 | 0.0218747 | 2.51039e+08 | 3.31982 | 11.0683 | 1.73136 | 0.0330919 | 0.0437434 | 0.000739392 | 320 | 7195.24ms | 704785 |
| Glaze STATISTICAL TIE | 3(Tie) | true | 1513.03 | 444232 | 0.0532205 | 0.0163856 | 3.57731e+07 | 3.3794 | 11.513 | 2.14611 | 0.0320046 | 0.0153934 | 0.000458076 | 640 | 7217.4ms | 704785 |

----
### Update Center Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4198.97 | 187295 | 0.173241 | 0.0869123 | 6.73805e+07 | 1.20421 | 3.18685 | 0.437097 | 0.0185596 | 0.0224751 | 0.000244772 | 640 | 10001.1ms | 824646 |
| Glaze | 2(Loss) | true | 3488.92 | 225412 | 0.113416 | 0.159859 | 8.36586e+07 | 1.45574 | 3.97555 | 0.666221 | 0.0126921 | 0.0744254 | 0.000359277 | 1280 | 6001.27ms | 824646 |

----
### Update Center Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4207.5 | 186915 | 0.175451 | 0.209522 | 6.88298e+07 | 1.20285 | 3.18612 | 0.436927 | 0.0186132 | 0.0221218 | 0.000231603 | 640 | 9989.14ms | 824646 |
| Glaze | 2(Loss) | true | 4040.32 | 194649 | 0.143244 | 0.151515 | 9.95103e+07 | 1.26302 | 3.96605 | 0.663955 | 0.0126255 | 0.0273955 | 0.000311548 | 1280 | 5190.96ms | 824646 |

----
### Update Center Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3911.14 | 129954 | 0.112334 | 0.164098 | 6.81946e+06 | 1.31144 | 3.57431 | 0.69697 | 0.00953733 | 7.03033e-05 | 1.55031e-05 | 320 | 7014.8ms | 532959 |
| Jsonifier (two-stage) | 2(Loss) | true | 3592.47 | 141482 | 0.110399 | 0.119973 | 7.80702e+06 | 1.41006 | 4.81631 | 0.686002 | 0.0127866 | 0.000126927 | 3.89922e-05 | 320 | 7599.37ms | 532959 |
| simdjson (ondemand) | 3(Loss) | true | 3580.45 | 141957 | 0.0505945 | 0.188416 | 6.6028e+06 | 1.4303 | 4.64002 | 0.666781 | 0.0117888 | 8.55659e-05 | 3.34219e-05 | 1280 | 7685.48ms | 532959 |
| Glaze | 4(Loss) | true | 2841.35 | 178883 | 0.0979758 | 0.022345 | 3.93174e+07 | 1.79114 | 6.24932 | 1.1115 | 0.0121796 | 9.5783e-05 | 4.20104e-05 | 1280 | 9523.5ms | 532959 |

----
### Update Center Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4554.89 | 111588 | 0.0554915 | 0.0273858 | 4.90788e+06 | 1.11922 | 3.12701 | 0.594435 | 0.0085443 | 3.83839e-05 | 1.1812e-05 | 1280 | 6798.04ms | 532959 |
| simdjson (ondemand) | 2(Loss) | true | 4409.22 | 115274 | 0.14769 | 0.0215402 | 1.15938e+06 | 1.14566 | 4.18643 | 0.564502 | 0.00788883 | 4.56414e-05 | 2.44859e-05 | 40 | 6879.41ms | 532959 |
| Jsonifier (two-stage) | 3(Loss) | true | 4290.39 | 118467 | 0.160432 | 0.142666 | 4.62365e+07 | 1.1849 | 4.36904 | 0.583458 | 0.0105735 | 0.000168915 | 4.98866e-05 | 1280 | 7123.9ms | 532959 |
| Glaze | 4(Loss) | true | 3264.42 | 155700 | 0.111812 | 0.0220784 | 3.87941e+07 | 1.55901 | 5.80293 | 1.0092 | 0.00977975 | 3.16394e-05 | 1.49871e-05 | 1280 | 8998.14ms | 532959 |

----
### Update Center Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4494.27 | 149554 | 0.0357819 | 0.0260131 | 7.33097e+06 | 1.13316 | 3.26088 | 0.62647 | 0.00783151 | 0.000163791 | 4.48092e-05 | 2560 | 8016.66ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 4274.52 | 157242 | 0.0417596 | 0.0696354 | 1.1038e+07 | 1.19211 | 3.82698 | 0.519659 | 0.00978941 | 0.00142216 | 6.69453e-05 | 2560 | 8443ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 4242.84 | 158416 | 0.195628 | 0.00983266 | 1.53667e+07 | 1.19301 | 4.21761 | 0.556934 | 0.00976333 | 0.00156734 | 8.61522e-05 | 160 | 8480.55ms | 704785 |
| Glaze | 4(Loss) | true | 3399.2 | 197734 | 0.120546 | 0.0350215 | 9.09043e+06 | 1.50909 | 5.92366 | 1.07825 | 0.0101242 | 0.0001667 | 6.20845e-05 | 160 | 5253.59ms | 704785 |

----
### Update Center Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5380.72 | 124915 | 0.0497752 | 0.134225 | 2.47422e+06 | 0.945479 | 2.92238 | 0.548879 | 0.00580894 | 5.02414e-05 | 1.40624e-05 | 640 | 7417.74ms | 704785 |
| simdjson (ondemand) | 2(Loss) | true | 5370.32 | 125157 | 0.0627262 | 0.109047 | 3.9445e+06 | 0.951168 | 3.4834 | 0.442224 | 0.00620317 | 0.000125934 | 2.2232e-05 | 640 | 7442.91ms | 704785 |
| Jsonifier (two-stage) | 3(Loss) | true | 5063.88 | 132731 | 0.204516 | 0.101077 | 5.89509e+06 | 0.996606 | 3.87912 | 0.479343 | 0.00746863 | 0.000791961 | 3.08959e-05 | 80 | 7847.32ms | 704785 |
| Glaze | 4(Loss) | true | 3839.9 | 175040 | 0.109565 | 0.0861689 | 5.88487e+06 | 1.32785 | 5.58627 | 1.00094 | 0.00818502 | 2.79429e-05 | 1.26723e-05 | 160 | 5000.99ms | 704785 |

----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3076.87 | 815.788 | 0.227687 | 0.0653128 | 16871 | 1.76018 | 6.52242 | 1.30623 | 0.00137672 | 5.57089e-05 | 2.95249e-05 | 4890 | 805.479ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 2048.42 | 1225.37 | 0.0831154 | 0.114566 | 2655.43 | 2.59496 | 11.0133 | 1.75114 | 0.000800099 | 6.12949e-05 | 2.64176e-05 | 2560 | 844.723ms | 2632 |
| Glaze | 3(Loss) | true | 1983.68 | 1265.36 | 0.290852 | 0.163963 | 8668.64 | 2.64008 | 11.3229 | 2.1345 | 0.000720697 | 8.31117e-06 | 2.37462e-06 | 640 | 841.692ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 1848.33 | 1358.02 | 0.117907 | 0.311751 | 6563.45 | 2.86144 | 10.603 | 1.84195 | 0.0022685 | 4.9867e-05 | 2.18168e-05 | 2560 | 855.571ms | 2632 |

----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3802.78 | 660.062 | 0.143913 | 0.377323 | 144.373 | 1.44313 | 5.57751 | 1.05965 | 0.0014034 | 1.66223e-05 | 0 | 160 | 793.426ms | 2632 |
| Glaze | 2(Loss) | true | 2584.47 | 971.212 | 0.090452 | 0.158558 | 123.477 | 2.08061 | 9.46125 | 1.70061 | 0.00155538 | 7.12386e-06 | 0 | 160 | 824.677ms | 2632 |
| Jsonifier (two-stage) | 3(Loss) | true | 2365.8 | 1060.98 | 0.0572458 | 0.0998008 | 944.372 | 2.26899 | 10.0669 | 1.5038 | 0.000767151 | 5.69909e-05 | 3.32447e-05 | 2560 | 833.489ms | 2632 |
| simdjson (ondemand) | 4(Loss) | true | 2224.25 | 1128.5 | 0.105338 | 0.259344 | 3617.56 | 2.42553 | 9.2348 | 1.5114 | 0.00160183 | 4.76408e-05 | 2.50819e-05 | 2560 | 843.88ms | 2632 |

----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9875.03 | 254.184 | 0.113588 | 0.533016 | 106.7 | 0.607387 | 1.90805 | 0.309271 | 0.000380236 | 2.73081e-05 | 6.23338e-06 | 1280 | 746.251ms | 2632 |
| Glaze | 2(Loss) | true | 3407.34 | 736.666 | 0.295898 | 0.423184 | 23234.5 | 1.60121 | 4.77242 | 0.742401 | 0.000384679 | 4.79392e-05 | 2.29207e-05 | 4890 | 790.834ms | 2632 |

----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11763.6 | 213.376 | 0.403668 | 0.381883 | 949.616 | 0.524415 | 1.68275 | 0.255699 | 0.000381127 | 1.57319e-05 | 7.71752e-06 | 1280 | 740.674ms | 2632 |
| Glaze | 2(Loss) | true | 3668.45 | 684.231 | 0.325663 | 0.120866 | 24280.2 | 1.48582 | 4.30927 | 0.646657 | 0.000383358 | 4.01694e-05 | 1.66272e-05 | 4890 | 785.427ms | 2632 |

----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3254.89 | 987.4 | 0.13756 | 0.114122 | 9021.53 | 1.6548 | 6.47122 | 1.25668 | 0.00111097 | 3.36179e-05 | 1.74765e-05 | 4890 | 820.611ms | 3370 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 2338.11 | 1374.56 | 0.0992182 | 0.0202864 | 4761.58 | 2.25888 | 9.73442 | 1.48665 | 0.000660121 | 4.3699e-05 | 2.10961e-05 | 2560 | 862.108ms | 3370 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 2337.51 | 1374.92 | 0.0774473 | 0.0163673 | 2902.73 | 2.27667 | 8.44214 | 1.42641 | 0.00190201 | 3.92943e-05 | 1.70391e-05 | 2560 | 854.421ms | 3370 |
| Glaze | 4(Loss) | true | 2103.48 | 1527.89 | 0.101042 | 0.0900746 | 381.333 | 2.51883 | 10.7047 | 2.06113 | 0.00165245 | 7.4184e-06 | 1.8546e-06 | 160 | 872.253ms | 3370 |

----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3894.66 | 825.203 | 0.0958239 | 0.158422 | 200.087 | 1.39389 | 5.73027 | 1.06409 | 0.00107752 | 4.26558e-05 | 1.48368e-05 | 320 | 812.298ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 2759.44 | 1164.69 | 0.126855 | 0.243904 | 5588.18 | 1.93758 | 7.33383 | 1.16142 | 0.00138967 | 4.35831e-05 | 1.47209e-05 | 2560 | 845.4ms | 3370 |
| Jsonifier (two-stage) | 3(Loss) | true | 2666.1 | 1205.46 | 0.0675607 | 0.325621 | 106.124 | 2.03831 | 8.99525 | 1.29347 | 0.000593472 | 2.04006e-05 | 0 | 160 | 855.243ms | 3370 |
| Glaze | 4(Loss) | true | 2594.94 | 1238.52 | 0.0647287 | 0.0358419 | 102.83 | 2.05388 | 9.24777 | 1.72226 | 0.00108123 | 3.7092e-06 | 0 | 160 | 852.086ms | 3370 |

----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8174.96 | 424.985 | 0.13 | 0.81421 | 781.394 | 0.696484 | 1.88224 | 0.328301 | 0.000274713 | 4.56784e-05 | 1.99441e-05 | 2560 | 760.187ms | 3643 |
| Glaze | 2(Loss) | true | 3680.18 | 954.147 | 0.32 | 0.00229257 | 2983.19 | 1.4624 | 4.48425 | 0.747963 | 0.000275835 | 1.44283e-05 | 8.48724e-07 | 320 | 814.991ms | 3682 |

----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13262.3 | 261.963 | 0.067795 | 0.259381 | 80.745 | 0.451038 | 1.6566 | 0.267088 | 0.000274499 | 2.6056e-05 | 1.52261e-05 | 2560 | 745.418ms | 3643 |
| Glaze | 2(Loss) | true | 3952.87 | 888.325 | 0.245844 | 0.211575 | 23322.4 | 1.37629 | 4.1969 | 0.680066 | 0.000275424 | 2.46043e-05 | 1.07748e-05 | 4890 | 807.934ms | 3682 |

----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5147.68 | 487.613 | 0.077633 | 0.00769112 | 45.8556 | 1.08747 | 4.16413 | 0.840426 | 0.000379939 | 1.18731e-05 | 1.18731e-06 | 320 | 769.416ms | 2632 |
| Jsonifier (two-stage) | 2(Loss) | true | 3264.13 | 768.987 | 0.262518 | 0.0871934 | 10432.7 | 1.66669 | 6.91185 | 1.03305 | 0.000888108 | 2.34494e-05 | 1.14279e-05 | 2560 | 799.815ms | 2632 |
| simdjson (ondemand) | 3(Loss) | true | 2894.48 | 867.194 | 0.229742 | 0.160462 | 635.088 | 1.87174 | 6.99316 | 1.14324 | 0.00234612 | 4.74924e-06 | 0 | 160 | 808.747ms | 2632 |
| Glaze | 4(Loss) | true | 2849.68 | 880.825 | 0.324003 | 0.118121 | 325.789 | 1.92005 | 7.98974 | 1.49544 | 0.000512918 | 0 | 0 | 40 | 806.515ms | 2632 |

----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5510 | 455.548 | 0.162794 | 0.283488 | 2689.38 | 1.02338 | 3.87082 | 0.765198 | 0.000382814 | 3.06127e-05 | 1.78704e-05 | 4890 | 770.268ms | 2632 |
| simdjson (ondemand) | 2(Loss) | true | 3697.94 | 678.775 | 0.119142 | 0.258986 | 104.641 | 1.48648 | 5.93845 | 0.890198 | 0.000776501 | 0 | 0 | 160 | 795.206ms | 2632 |
| Jsonifier (two-stage) | 3(Loss) | true | 3457.38 | 726.003 | 0.2069 | 0.0109266 | 11033.3 | 1.57377 | 6.61778 | 0.957827 | 0.000811236 | 4.51421e-05 | 2.17552e-05 | 4890 | 798.036ms | 2632 |
| Glaze | 4(Loss) | true | 3436.17 | 730.486 | 0.0755669 | 0.361361 | 1490.03 | 1.57828 | 6.93807 | 1.24544 | 0.000952567 | 1.5384e-05 | 6.60426e-06 | 4890 | 791.4ms | 2632 |

----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4743.13 | 677.587 | 0.10049 | 0.297964 | 74.181 | 1.1567 | 4.57329 | 0.876261 | 0.00076224 | 1.8546e-06 | 0 | 160 | 789.501ms | 3370 |
| Jsonifier (two-stage) | 2(Loss) | true | 3748.1 | 857.469 | 0.105801 | 0.423816 | 131.685 | 1.4425 | 6.32433 | 0.902374 | 0.000595326 | 1.29822e-05 | 5.5638e-06 | 160 | 802.8ms | 3370 |
| simdjson (ondemand) | 3(Loss) | true | 3531.67 | 910.019 | 0.159145 | 0.188538 | 671.178 | 1.52833 | 5.74095 | 0.905935 | 0.00184718 | 1.29822e-05 | 4.6365e-06 | 320 | 810.599ms | 3370 |
| Glaze | 4(Loss) | true | 2783.96 | 1154.43 | 0.10984 | 0.321868 | 4116.18 | 1.91802 | 8.07062 | 1.54659 | 0.000333364 | 1.21708e-05 | 4.17285e-06 | 2560 | 833.255ms | 3370 |

----
### Apache Builds Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5040.86 | 637.566 | 0.207791 | 0.351107 | 8582.49 | 1.08605 | 4.34006 | 0.817508 | 0.000748333 | 2.53652e-05 | 1.07407e-05 | 4890 | 789.617ms | 3370 |
| simdjson (ondemand) | 2(Loss) | true | 4397.31 | 730.875 | 0.174268 | 0.146868 | 129.782 | 1.24303 | 4.91721 | 0.708309 | 0.000597181 | 1.11276e-05 | 3.7092e-06 | 80 | 796.921ms | 3370 |
| Jsonifier (two-stage) | 3(Loss) | true | 4064.86 | 790.65 | 0.137488 | 0.0316296 | 94.5342 | 1.35865 | 6.09466 | 0.84362 | 0.000597181 | 1.48368e-05 | 0 | 80 | 801.575ms | 3370 |
| Glaze | 4(Loss) | true | 3163.34 | 1015.98 | 0.0869046 | 0.193846 | 1995.7 | 1.70052 | 7.24688 | 1.35134 | 0.00121024 | 9.04117e-06 | 3.12964e-06 | 2560 | 821.388ms | 3370 |

----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1055.46 | 4475.37 | 0.100828 | 0.0565741 | 610.861 | 4.93913 | 24.8381 | 4.53079 | 0.00653476 | 2.01898e-05 | 2.01898e-05 | 30 | 1170.11ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 968.337 | 4878 | 0.0796945 | 0.116715 | 453.379 | 5.36837 | 27.0894 | 5.08177 | 0.00613769 | 4.03796e-05 | 2.01898e-05 | 30 | 1218.27ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 788.595 | 5989.83 | 0.0705561 | 0.0262746 | 22861.6 | 6.47287 | 29.4288 | 5.24652 | 0.00672951 | 0.000100318 | 4.49538e-05 | 1280 | 1324.62ms | 4953 |
| Glaze | 4(Loss) | true | 732.595 | 6447.69 | 0.0510534 | 0.0919596 | 27739.5 | 7.06759 | 31.0885 | 5.78499 | 0.00990624 | 0.000106391 | 6.04116e-05 | 2560 | 1369.42ms | 4953 |

----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1338.82 | 3528.14 | 0.0402548 | 0.0138156 | 322.736 | 3.89893 | 20.7115 | 3.57177 | 0.00375278 | 2.64991e-05 | 7.57117e-06 | 160 | 1172.07ms | 4953 |
| Jsonifier (two-stage) | 2(Loss) | true | 1170.24 | 4036.39 | 0.0767675 | 0.0314039 | 12290 | 4.42499 | 22.9358 | 4.1171 | 0.00437267 | 5.50487e-05 | 2.22403e-05 | 1280 | 1219.21ms | 4953 |
| simdjson (ondemand) | 3(Loss) | true | 927.317 | 5093.78 | 0.0356968 | 0.230993 | 16167.7 | 5.56386 | 25.7751 | 4.40884 | 0.00577019 | 6.97353e-05 | 3.33193e-05 | 4890 | 1328.72ms | 4953 |
| Glaze | 4(Loss) | true | 846.901 | 5577.45 | 0.0431148 | 0.0987029 | 14803.5 | 6.05459 | 26.8898 | 4.80981 | 0.00833207 | 3.91177e-05 | 1.58521e-05 | 2560 | 1374.66ms | 4953 |

----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1742.79 | 2533.58 | 0.160833 | 0.0514914 | 21253.4 | 2.97091 | 9.59331 | 0.776891 | 0.000400412 | 4.57276e-05 | 1.50175e-05 | 1280 | 974.116ms | 4630 |
| Glaze | 2(Loss) | true | 961.035 | 4594.54 | 0.0716592 | 0.0122073 | 13875.2 | 5.40799 | 9.73564 | 0.680778 | 0.000222901 | 5.39957e-05 | 2.39606e-05 | 1280 | 1178.64ms | 4630 |

----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1807.75 | 2442.54 | 0.0644904 | 0.384475 | 12133.4 | 2.88002 | 9.48661 | 0.751836 | 0.000320043 | 4.14298e-05 | 1.8109e-05 | 4890 | 966.933ms | 4630 |
| Glaze | 2(Loss) | true | 1024.85 | 4308.44 | 0.0597633 | 0.0185717 | 1060.79 | 5.07606 | 9.23434 | 0.567603 | 0.000215983 | 1.34989e-05 | 0 | 160 | 1148.97ms | 4630 |

----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2184.01 | 5197.16 | 0.0351936 | 0.393295 | 16359.4 | 2.3624 | 11.7973 | 2.10141 | 0.00221863 | 2.52746e-05 | 9.32977e-06 | 4890 | 1242.95ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2111.29 | 5376.15 | 0.0433032 | 0.225124 | 26502.9 | 2.43605 | 12.0733 | 2.06764 | 0.002449 | 5.33154e-05 | 2.579e-05 | 4890 | 1260.75ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 1840.52 | 6167.09 | 0.0312025 | 0.287504 | 18107.1 | 2.79962 | 12.8131 | 2.18442 | 0.00296422 | 3.37968e-05 | 1.5773e-05 | 4890 | 1342.97ms | 11902 |
| Glaze | 4(Loss) | true | 1497.91 | 7577.65 | 0.131494 | 0.038065 | 3971.36 | 3.45991 | 15.7089 | 2.92842 | 0.00631196 | 9.66224e-05 | 4.83112e-05 | 40 | 1488.92ms | 11902 |

----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2643.8 | 4293.3 | 0.170526 | 0.0260513 | 17152 | 1.97079 | 10.0912 | 1.70534 | 0.00162131 | 2.99319e-05 | 1.23404e-05 | 320 | 1249.47ms | 11902 |
| Jsonifier (two-stage) | 2(Loss) | true | 2554.09 | 4444.11 | 0.0450243 | 0.189081 | 10249.5 | 2.03181 | 10.3694 | 1.67207 | 0.00152092 | 1.19793e-05 | 2.62561e-06 | 2560 | 1262.92ms | 11902 |
| simdjson (ondemand) | 3(Loss) | true | 2101.29 | 5401.75 | 0.0506379 | 0.133863 | 19154 | 2.46177 | 11.4023 | 1.85809 | 0.00270956 | 2.49105e-05 | 8.17221e-06 | 2560 | 1363.17ms | 11902 |
| Glaze | 4(Loss) | true | 1667.49 | 6807.01 | 0.0424391 | 0.164548 | 40808.9 | 3.08009 | 13.9751 | 2.52613 | 0.00569424 | 2.49481e-05 | 8.47068e-06 | 4890 | 1504.25ms | 11902 |

----
### Canada Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4749.53 | 2970.74 | 0.122471 | 0.218637 | 4235.94 | 1.10155 | 3.5074 | 0.382967 | 0.000466374 | 1.30956e-05 | 1.26732e-06 | 320 | 1027.07ms | 14795 |
| Glaze | 2(Loss) | true | 2876.48 | 4905.16 | 0.0941086 | 0.0490553 | 54551.3 | 1.80013 | 4.45232 | 0.536938 | 0.000988034 | 1.99867e-05 | 6.23099e-06 | 2560 | 1214.12ms | 14795 |

----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5097.61 | 2767.89 | 0.154538 | 0.0103859 | 1463.72 | 1.02668 | 3.45387 | 0.370531 | 0.000381886 | 2.02771e-05 | 1.09834e-05 | 80 | 1004.39ms | 14795 |
| Glaze | 2(Loss) | true | 3634.64 | 3881.98 | 0.0593502 | 0.380984 | 13589.1 | 1.4253 | 4.23853 | 0.486786 | 0.0010358 | 5.59733e-06 | 2.69306e-06 | 2560 | 1105.6ms | 14795 |

----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21454.8 | 220.162 | 0.0678156 | 0.056744 | 7.13339 | 0.285824 | 0.996972 | 0.112457 | 0.000403796 | 3.78558e-06 | 6.30931e-07 | 320 | 737.072ms | 4953 |
| Glaze | 2(Loss) | true | 13153.4 | 359.113 | 0.169015 | 0.0799944 | 58.9432 | 0.443118 | 1.65132 | 0.175449 | 0.000201898 | 3.78558e-06 | 1.26186e-06 | 160 | 750.597ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 7969.54 | 592.7 | 0.24748 | 0.16283 | 86.0615 | 0.692762 | 2.94306 | 0.210176 | 0.000338179 | 8.07591e-05 | 1.00949e-05 | 40 | 776.23ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 7419.12 | 636.673 | 0.0305966 | 0.0455041 | 48.5722 | 0.740455 | 3.65274 | 0.45003 | 0.000403796 | 7.88663e-06 | 3.15465e-06 | 1280 | 776.775ms | 4953 |

----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22930.9 | 205.991 | 0.0598598 | 0.0364227 | 9.73074 | 0.270847 | 0.963658 | 0.104785 | 0.000414837 | 9.77943e-06 | 9.46396e-07 | 640 | 735.352ms | 4953 |
| Glaze | 2(Loss) | true | 13322 | 354.567 | 0.178212 | 0.226138 | 11.9782 | 0.432398 | 1.61781 | 0.168181 | 0.000201898 | 6.72993e-06 | 6.72993e-06 | 30 | 749.765ms | 4953 |
| Jsonifier (two-stage) | 3(Loss) | true | 8326.37 | 567.3 | 0.272043 | 0.281245 | 190.542 | 0.675492 | 2.90955 | 0.202504 | 0.000275086 | 0 | 0 | 80 | 776.046ms | 4953 |
| simdjson (ondemand) | 4(Loss) | true | 7594.78 | 621.947 | 0.0681778 | 0.00954572 | 57.5364 | 0.725055 | 3.61902 | 0.44256 | 0.000404427 | 1.13568e-05 | 2.52372e-06 | 320 | 775.141ms | 4953 |

----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 25550.8 | 444.238 | 0.0658293 | 0.0646758 | 6.84161 | 0.220901 | 0.906906 | 0.0942699 | 0.000168039 | 4.20097e-06 | 0 | 80 | 763.053ms | 11902 |
| Glaze | 2(Loss) | true | 15096.6 | 751.868 | 0.33039 | 0.197763 | 15797.1 | 0.362608 | 1.44136 | 0.115779 | 0.000168236 | 4.20097e-06 | 2.19895e-06 | 2560 | 792.065ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 12939.9 | 877.184 | 0.0361863 | 0.158609 | 492.695 | 0.415897 | 1.97673 | 0.112754 | 0.000153726 | 8.45349e-06 | 2.42265e-06 | 4890 | 804.808ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 11605.8 | 978.017 | 0.119379 | 0.146717 | 3489.68 | 0.46178 | 2.25239 | 0.222652 | 0.000169089 | 8.99271e-06 | 1.34562e-06 | 2560 | 812.878ms | 11902 |

----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 26454.2 | 429.067 | 0.132659 | 0.0077694 | 9.71954 | 0.213701 | 0.892455 | 0.0910771 | 0.000168039 | 0 | 0 | 30 | 760.084ms | 11902 |
| Glaze | 2(Loss) | true | 15669.8 | 724.362 | 0.0898397 | 0.0569142 | 33.8796 | 0.354181 | 1.42732 | 0.112754 | 0.000168039 | 4.20097e-06 | 0 | 80 | 792.898ms | 11902 |
| Jsonifier (two-stage) | 3(Loss) | true | 13206.6 | 859.464 | 0.101264 | 0.0238214 | 484.778 | 0.411143 | 1.96278 | 0.109561 | 0.000157668 | 7.48299e-06 | 3.93841e-06 | 640 | 801.118ms | 11902 |
| simdjson (ondemand) | 4(Loss) | true | 11825.5 | 959.847 | 0.0703602 | 0.196437 | 2230.32 | 0.454544 | 2.23836 | 0.219543 | 0.000180565 | 7.0274e-06 | 3.74565e-06 | 4890 | 809.042ms | 11902 |

----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1594.72 | 1927.42 | 0.0601825 | 0.120402 | 3444.54 | 3.28743 | 12.233 | 2.35247 | 0.00110291 | 5.4176e-05 | 1.87859e-05 | 2560 | 916.397ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 1368.4 | 2246.2 | 0.21323 | 0.035603 | 917.6 | 3.80529 | 15.17 | 2.59386 | 0.00121781 | 3.1027e-05 | 0 | 40 | 946.155ms | 3223 |
| Glaze | 3(Loss) | true | 1309.54 | 2347.15 | 0.188302 | 0.0333849 | 781.362 | 4.02986 | 15.4065 | 2.94353 | 0.00167546 | 1.55135e-05 | 0 | 40 | 956.463ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 1203.68 | 2553.58 | 0.0942048 | 0.0100951 | 7407.2 | 4.33478 | 16.5721 | 2.76016 | 0.00150602 | 2.59366e-05 | 8.48394e-06 | 1280 | 978.457ms | 3223 |

----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2039.76 | 1506.89 | 0.0606045 | 0.085513 | 4078.32 | 2.60557 | 10.0928 | 1.84052 | 0.00107021 | 5.43131e-05 | 2.39841e-05 | 4890 | 895.759ms | 3223 |
| Glaze | 2(Loss) | true | 1594.38 | 1927.83 | 0.0612726 | 0.129835 | 3571.98 | 3.30111 | 13.3795 | 2.45144 | 0.00104389 | 3.55114e-05 | 1.72103e-05 | 2560 | 934.782ms | 3223 |
| Jsonifier (two-stage) | 3(Loss) | true | 1580.3 | 1945.01 | 0.0888817 | 0.114486 | 7650.82 | 3.30368 | 13.7239 | 2.21781 | 0.0011943 | 4.18137e-05 | 1.07867e-05 | 2560 | 938.489ms | 3223 |
| simdjson (ondemand) | 4(Loss) | true | 1396.04 | 2201.72 | 0.0484193 | 0.0077024 | 5557.37 | 3.75742 | 14.9375 | 2.34425 | 0.00188744 | 7.05563e-05 | 3.93389e-05 | 4890 | 964.138ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7622.4 | 403.245 | 0.0370335 | 0.0103662 | 57.0908 | 0.749367 | 2.47937 | 0.328886 | 0.000310391 | 3.91473e-05 | 1.05443e-05 | 2560 | 760.37ms | 3223 |
| Glaze | 2(Loss) | true | 2684.6 | 1144.93 | 0.461564 | 0.00600435 | 35746.6 | 1.98951 | 5.23332 | 0.782191 | 0.000326995 | 0.000111746 | 5.91452e-05 | 1280 | 836.251ms | 3223 |

----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8505.22 | 361.389 | 0.221391 | 0.440343 | 819.373 | 0.676499 | 2.3112 | 0.289793 | 0.000312452 | 2.83606e-05 | 1.11503e-05 | 1280 | 757.29ms | 3223 |
| Glaze | 2(Loss) | true | 3077.69 | 998.7 | 0.423668 | 0.13077 | 45831.3 | 1.74049 | 4.66832 | 0.651877 | 0.000321178 | 4.12077e-05 | 2.46034e-05 | 2560 | 822.101ms | 3223 |

----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2544.51 | 2188.44 | 0.0496415 | 0.412519 | 755.333 | 2.066 | 8.03237 | 1.51105 | 0.000430296 | 2.72949e-05 | 3.47876e-06 | 640 | 937.744ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 2250.43 | 2474.42 | 0.052197 | 0.0309415 | 8157.29 | 2.31834 | 9.43209 | 1.51995 | 0.000695521 | 4.66155e-05 | 1.60055e-05 | 4890 | 970.902ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2103.97 | 2646.67 | 0.119468 | 0.138692 | 6398.52 | 2.48579 | 9.67477 | 1.54958 | 0.00095666 | 3.34496e-05 | 1.20419e-05 | 640 | 989.656ms | 5839 |
| Glaze | 4(Loss) | true | 1782.56 | 3123.88 | 0.084533 | 0.0439089 | 17851.8 | 2.9236 | 11.1764 | 2.1752 | 0.00166358 | 4.62943e-05 | 2.46858e-05 | 2560 | 1034.31ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2993.94 | 1859.92 | 0.175285 | 0.0587286 | 425.148 | 1.76198 | 7.19079 | 1.29491 | 0.000445282 | 4.28156e-05 | 3.42524e-05 | 40 | 925.907ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 2580.7 | 2157.75 | 0.115216 | 0.00463424 | 494.443 | 2.03844 | 8.63384 | 1.31238 | 0.000672204 | 1.9267e-05 | 0 | 80 | 960.374ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 2387.37 | 2332.48 | 0.0419138 | 0.00146692 | 4673.69 | 2.19496 | 8.77334 | 1.31983 | 0.00107552 | 3.02248e-05 | 1.44995e-05 | 4890 | 976.022ms | 5839 |
| Glaze | 4(Loss) | true | 2015.19 | 2763.26 | 0.085887 | 0.0250559 | 7209.57 | 2.59213 | 10.2737 | 1.9464 | 0.00137598 | 3.31821e-05 | 1.83304e-05 | 1280 | 1014.16ms | 5839 |

----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10328.8 | 640.594 | 0.108088 | 0.00878169 | 76.7081 | 0.532813 | 1.82243 | 0.278755 | 0.000144134 | 8.10752e-06 | 1.80167e-06 | 160 | 783.486ms | 6938 |
| Glaze | 2(Loss) | true | 3402.65 | 1950.71 | 0.232189 | 0.072997 | 52518.2 | 1.54871 | 4.24928 | 0.726868 | 0.000292744 | 4.46749e-05 | 1.63322e-05 | 2560 | 921.602ms | 6960 |

----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10720.1 | 617.213 | 0.288261 | 0.406375 | 8103.65 | 0.517799 | 1.77645 | 0.267512 | 0.000144697 | 2.08881e-05 | 7.99492e-06 | 2560 | 776.506ms | 6938 |
| Glaze | 2(Loss) | true | 3886.09 | 1708.04 | 0.369646 | 0.470745 | 102049 | 1.37121 | 3.87787 | 0.646265 | 0.00029179 | 2.6659e-05 | 1.16177e-05 | 2560 | 893.718ms | 6960 |

----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7274.15 | 422.55 | 0.314818 | 0.597111 | 8653.35 | 0.779007 | 2.6919 | 0.527459 | 0.000757719 | 2.27785e-05 | 1.12941e-05 | 4890 | 758.121ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 4988.9 | 616.106 | 0.140635 | 0.0395473 | 120.121 | 1.10473 | 4.64629 | 0.444617 | 0.00101032 | 1.55135e-05 | 5.81756e-06 | 160 | 779.099ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 4415.35 | 696.138 | 0.124082 | 0.345358 | 59.6897 | 1.23892 | 5.21905 | 0.648154 | 0.00114024 | 1.16351e-05 | 3.87837e-06 | 80 | 785.667ms | 3223 |
| Glaze | 4(Loss) | true | 4190.62 | 733.47 | 0.239484 | 0.0161875 | 3949.39 | 1.29355 | 4.72758 | 0.789637 | 0.00151426 | 2.3755e-05 | 1.35743e-05 | 1280 | 788.53ms | 3223 |

----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7461.78 | 411.925 | 0.208685 | 0.203909 | 29.5583 | 0.763349 | 2.63605 | 0.514738 | 0.000752405 | 3.1027e-05 | 7.75675e-06 | 40 | 755.873ms | 3223 |
| Jsonifier (two-stage) | 2(Loss) | true | 5063.53 | 607.025 | 0.164659 | 0.0164711 | 79.9234 | 1.08831 | 4.58951 | 0.431896 | 0.000988985 | 7.75675e-06 | 0 | 80 | 780.084ms | 3223 |
| simdjson (ondemand) | 3(Loss) | true | 4624.63 | 664.635 | 0.07686 | 0.0491687 | 668.046 | 1.18174 | 5.03134 | 0.607509 | 0.00104825 | 2.23007e-05 | 8.72634e-06 | 2560 | 783.998ms | 3223 |
| Glaze | 4(Loss) | true | 4507.54 | 681.9 | 0.18989 | 0.302159 | 67.0667 | 1.21556 | 4.5408 | 0.749922 | 0.000783432 | 3.1027e-05 | 0 | 40 | 785.84ms | 3223 |

----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10236.6 | 543.98 | 0.619286 | 0.105239 | 14526.4 | 0.539346 | 1.97123 | 0.33379 | 0.000437789 | 5.08435e-06 | 1.87318e-06 | 1280 | 769.381ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 7578.84 | 734.744 | 0.0635711 | 0.257503 | 139.628 | 0.719198 | 3.22315 | 0.272478 | 0.000435916 | 2.30134e-05 | 1.01687e-05 | 640 | 796.233ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 6674.91 | 834.244 | 0.0866955 | 0.0786022 | 83.6949 | 0.811136 | 3.40897 | 0.383627 | 0.000852029 | 7.49272e-06 | 2.14078e-06 | 160 | 799.47ms | 5839 |
| Glaze | 4(Loss) | true | 6031.96 | 923.166 | 0.121648 | 0.277505 | 6167.02 | 0.893718 | 3.53228 | 0.557973 | 0.000676468 | 1.23281e-05 | 5.84883e-06 | 4890 | 807.396ms | 5839 |

----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10605.2 | 525.075 | 0.185675 | 0.0998858 | 38.0199 | 0.525163 | 1.93869 | 0.326768 | 0.000406748 | 4.28156e-05 | 0 | 40 | 769.388ms | 5839 |
| Jsonifier (two-stage) | 2(Loss) | true | 7748.52 | 718.654 | 0.13939 | 0.0335571 | 4906.93 | 0.705777 | 3.19181 | 0.265456 | 0.000403079 | 1.17677e-05 | 5.63869e-06 | 4890 | 788.052ms | 5839 |
| simdjson (ondemand) | 3(Loss) | true | 7174.89 | 776.11 | 0.0653977 | 0.0358335 | 1259.74 | 0.757387 | 3.30536 | 0.361192 | 0.000451271 | 1.16276e-05 | 6.19906e-06 | 4890 | 792.154ms | 5839 |
| Glaze | 4(Loss) | true | 6352.86 | 876.534 | 0.21006 | 0.0185355 | 8678.88 | 0.855312 | 3.42867 | 0.536051 | 0.00037196 | 1.00349e-05 | 2.74287e-06 | 2560 | 802.538ms | 5839 |

----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2230.9 | 2076.29 | 0.151458 | 0.283154 | 6329.04 | 2.32675 | 8.80482 | 1.72658 | 0.0012141 | 2.7988e-05 | 1.38331e-05 | 640 | 932.79ms | 4857 |
| Glaze | 2(Loss) | true | 1765.93 | 2622.98 | 0.0879443 | 0.273612 | 13622.1 | 2.9663 | 11.8763 | 2.26477 | 0.000493489 | 0.000200098 | 8.71004e-05 | 2560 | 986.151ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 1719.59 | 2693.66 | 0.0440307 | 0.766684 | 6878.66 | 3.026 | 12.6325 | 2.1153 | 0.000506216 | 5.29668e-05 | 2.8336e-05 | 4890 | 997.18ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1484.52 | 3120.19 | 0.0429144 | 0.12994 | 8767.51 | 3.50826 | 13.6825 | 2.18283 | 0.000585456 | 6.87558e-05 | 3.12832e-05 | 4890 | 1037.94ms | 4857 |

----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2990.41 | 1548.95 | 0.117355 | 0.215934 | 528.689 | 1.77301 | 6.81038 | 1.26827 | 0.000947087 | 2.44492e-05 | 1.9302e-05 | 160 | 906.138ms | 4857 |
| Glaze | 2(Loss) | true | 2516.43 | 1840.7 | 0.297462 | 0.186872 | 1199.19 | 2.09848 | 8.97138 | 1.60964 | 0.00137431 | 2.05888e-05 | 0 | 40 | 928.933ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 2132.25 | 2172.35 | 0.137861 | 0.0391434 | 717.522 | 2.46708 | 10.6376 | 1.65411 | 0.000437513 | 2.57361e-05 | 1.2868e-05 | 80 | 969.267ms | 4857 |
| simdjson (ondemand) | 4(Loss) | true | 1878.17 | 2466.22 | 0.228394 | 0.00642048 | 1269.1 | 2.82389 | 11.5102 | 1.68973 | 0.00149784 | 9.7797e-05 | 6.17665e-05 | 40 | 1021.83ms | 4857 |

----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7991.75 | 579.597 | 0.0973955 | 0.0770416 | 101.972 | 0.693691 | 1.8007 | 0.28845 | 0.000207175 | 1.54416e-05 | 4.50381e-06 | 320 | 779.278ms | 4857 |
| Glaze | 2(Loss) | true | 3109.82 | 1489.47 | 0.335798 | 0.015261 | 32020.6 | 1.7097 | 4.19395 | 0.642372 | 0.000209105 | 4.19819e-05 | 1.75327e-05 | 1280 | 870.161ms | 4857 |

----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11633.8 | 398.151 | 0.336401 | 0.167159 | 8772.42 | 0.4881 | 1.63043 | 0.242743 | 0.000206815 | 2.54308e-05 | 1.4568e-05 | 4890 | 763.178ms | 4857 |
| Glaze | 2(Loss) | true | 3475.83 | 1332.63 | 0.233111 | 0.613017 | 47190.1 | 1.5353 | 3.68911 | 0.525016 | 0.00020892 | 3.8062e-05 | 1.93257e-05 | 4890 | 856.443ms | 4857 |

----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2677.15 | 2387.08 | 0.132256 | 0.207426 | 12757.6 | 1.95106 | 7.64274 | 1.46993 | 0.00129983 | 3.73079e-05 | 1.45734e-05 | 1280 | 961.72ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2191.3 | 2916.34 | 0.121509 | 0.0621113 | 1004.58 | 2.38669 | 10.1146 | 1.632 | 0.00105208 | 1.67885e-05 | 0 | 80 | 1019.23ms | 6701 |
| simdjson (ondemand) | 3(Loss) | true | 1991.13 | 3209.51 | 0.0864659 | 0.0842445 | 9857.77 | 2.62296 | 10.2989 | 1.60066 | 0.000296831 | 8.73237e-05 | 4.30206e-05 | 1280 | 1051.37ms | 6701 |
| Glaze | 4(Loss) | true | 1946.35 | 3283.36 | 0.10222 | 0.0542689 | 14418.5 | 2.64556 | 11.0514 | 2.17527 | 0.00137235 | 5.7594e-05 | 2.85638e-05 | 1280 | 1049.38ms | 6701 |

----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3540.68 | 1804.9 | 0.0539194 | 0.117245 | 4631.33 | 1.48804 | 6.06104 | 1.10715 | 0.000572512 | 3.14332e-05 | 1.45875e-05 | 4890 | 929.299ms | 6701 |
| Jsonifier (two-stage) | 2(Loss) | true | 2712.9 | 2355.62 | 0.0652896 | 0.331677 | 3027.68 | 1.927 | 8.5344 | 1.26757 | 0.000324462 | 1.37573e-05 | 4.5469e-06 | 1280 | 983.343ms | 6701 |
| Glaze | 3(Loss) | true | 2662.06 | 2400.61 | 0.190917 | 0.0974659 | 1680.44 | 1.97234 | 8.85017 | 1.67945 | 0.00130204 | 2.79809e-05 | 1.86539e-05 | 80 | 986.506ms | 6701 |
| simdjson (ondemand) | 4(Loss) | true | 2482.93 | 2573.8 | 0.045517 | 0.110484 | 6711.28 | 2.09798 | 8.68709 | 1.23584 | 0.000834292 | 2.91139e-05 | 1.14441e-05 | 4890 | 1032.98ms | 6701 |

----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11550.3 | 609.013 | 0.0624774 | 0.0225724 | 11.5821 | 0.480448 | 1.59111 | 0.264507 | 0.000135575 | 6.77874e-06 | 0 | 80 | 788.127ms | 7376 |
| Glaze | 2(Loss) | true | 2477.95 | 2838.76 | 0.145162 | 0.973781 | 83037 | 2.11047 | 4.56358 | 0.738341 | 0.000643412 | 3.15787e-05 | 1.15058e-05 | 4890 | 1010.87ms | 7376 |

----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12130.2 | 579.9 | 0.0925688 | 0.0517598 | 8.64483 | 0.456191 | 1.54718 | 0.253796 | 0.000135575 | 4.51916e-06 | 4.51916e-06 | 30 | 783.711ms | 7376 |
| Glaze | 2(Loss) | true | 2650.38 | 2654.08 | 0.205208 | 0.264327 | 145052 | 1.96951 | 4.25298 | 0.666757 | 0.000526579 | 1.9047e-05 | 7.51345e-06 | 4890 | 988.97ms | 7376 |

----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5640.09 | 821.263 | 0.116682 | 0.056284 | 146.924 | 0.962348 | 3.36195 | 0.694873 | 0.000617665 | 1.2868e-05 | 5.14721e-06 | 160 | 796.357ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 4062.12 | 1140.29 | 0.0868265 | 0.437665 | 4793.41 | 1.31673 | 5.48693 | 0.767552 | 0.000274055 | 2.31993e-05 | 8.96815e-06 | 4890 | 842.345ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 4023.32 | 1151.29 | 0.0918551 | 0.364157 | 2862.95 | 1.32858 | 5.64937 | 0.716286 | 0.000483596 | 1.29485e-05 | 4.90593e-06 | 2560 | 833.488ms | 4857 |
| Glaze | 4(Loss) | true | 2856.74 | 1621.43 | 0.040436 | 0.0641783 | 2102.04 | 1.84713 | 7.99856 | 1.51019 | 0.00112944 | 1.36417e-05 | 5.89456e-06 | 4890 | 878.757ms | 4857 |

----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6132.91 | 755.269 | 0.110501 | 0.123149 | 111.443 | 0.888976 | 3.14062 | 0.635166 | 0.000413064 | 2.44492e-05 | 1.02944e-05 | 160 | 801.43ms | 4857 |
| simdjson (ondemand) | 2(Loss) | true | 4704.53 | 984.581 | 0.0823821 | 0.259666 | 210.533 | 1.14427 | 4.92238 | 0.637842 | 0.000602224 | 9.65102e-06 | 3.21701e-06 | 320 | 819.235ms | 4857 |
| Jsonifier (two-stage) | 3(Loss) | true | 4283.52 | 1081.35 | 0.195126 | 0.184612 | 5698.65 | 1.24905 | 5.42722 | 0.656578 | 0.000503301 | 1.62459e-05 | 4.34296e-06 | 1280 | 833.078ms | 4857 |
| Glaze | 4(Loss) | true | 3188.79 | 1452.59 | 0.0699772 | 0.0891427 | 5052.51 | 1.66504 | 7.43546 | 1.38213 | 0.000945445 | 1.47785e-05 | 6.02087e-06 | 4890 | 864.804ms | 4857 |

----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6384.8 | 1000.9 | 0.0572111 | 0.0772142 | 209.858 | 0.841182 | 3.23713 | 0.625728 | 0.000302893 | 1.74881e-05 | 5.36301e-06 | 640 | 818.837ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5340.05 | 1196.72 | 0.109506 | 0.266683 | 274.779 | 1.01778 | 4.3586 | 0.57484 | 0.00023877 | 6.52888e-06 | 3.73079e-06 | 160 | 837.999ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 4972.36 | 1285.22 | 0.0986944 | 0.0267393 | 257.43 | 1.0707 | 4.76332 | 0.56305 | 0.000179078 | 8.39427e-06 | 1.86539e-06 | 160 | 850.307ms | 6701 |
| Glaze | 4(Loss) | true | 3069.45 | 2081.99 | 0.0406316 | 0.089902 | 916.003 | 1.71197 | 7.6987 | 1.51798 | 0.00182389 | 9.32697e-06 | 2.79809e-06 | 1280 | 925.6ms | 6701 |

----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6753.05 | 946.324 | 0.0788961 | 0.000978341 | 2725.84 | 0.794414 | 3.07417 | 0.582451 | 0.000300721 | 1.76087e-05 | 8.17874e-06 | 4890 | 819.497ms | 6701 |
| simdjson (ondemand) | 2(Loss) | true | 5927.06 | 1078.2 | 0.105965 | 0.0955916 | 3341.68 | 0.897455 | 3.94941 | 0.480824 | 0.000489666 | 1.52729e-05 | 9.21038e-06 | 2560 | 828.918ms | 6701 |
| Jsonifier (two-stage) | 3(Loss) | true | 5236.95 | 1220.29 | 0.142959 | 0.0891131 | 14881.7 | 1.0159 | 4.6023 | 0.519773 | 0.000176545 | 1.52283e-05 | 5.09645e-06 | 4890 | 843.723ms | 6701 |
| Glaze | 4(Loss) | true | 3365.58 | 1898.8 | 0.207369 | 0.115729 | 620.164 | 1.56579 | 7.28936 | 1.42516 | 0.00125728 | 4.10387e-05 | 1.11924e-05 | 40 | 911.656ms | 6701 |

----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2298.63 | 701.575 | 0.355902 | 0.414285 | 15960.6 | 2.36653 | 7.3702 | 1.41573 | 0.00118943 | 8.47779e-05 | 3.21093e-05 | 2560 | 788.778ms | 1691 |
| Glaze | 2(Loss) | true | 2018.27 | 799.031 | 0.156288 | 0.219315 | 249.515 | 2.69234 | 10.0396 | 1.9042 | 0.000717031 | 7.76168e-05 | 7.39208e-06 | 160 | 799.689ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 1810.52 | 890.719 | 0.117064 | 0.242667 | 347.921 | 2.9852 | 10.1839 | 1.6298 | 0.0013546 | 0.000101641 | 3.69604e-05 | 320 | 809.312ms | 1691 |
| Jsonifier (two-stage) | 4(Loss) | true | 1788.6 | 901.633 | 0.255665 | 0.0814001 | 159.413 | 3.01676 | 10.8522 | 1.75813 | 0.00063079 | 0.000157698 | 7.88488e-05 | 30 | 811.605ms | 1691 |

----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2888.52 | 558.3 | 0.626461 | 0.00363814 | 15657.9 | 1.91824 | 6.01774 | 1.07392 | 0.0012391 | 9.7945e-05 | 5.26685e-05 | 1280 | 795.959ms | 1691 |
| Glaze | 2(Loss) | true | 2461.61 | 655.125 | 0.214951 | 0.183507 | 158.642 | 2.26708 | 8.68539 | 1.56357 | 0.000887049 | 5.91366e-05 | 0 | 80 | 790.556ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 3(Tie) | true | 2136.82 | 754.704 | 0.154375 | 0.194289 | 6637.67 | 2.5496 | 8.90656 | 1.30396 | 0.00068509 | 0.000123111 | 4.23268e-05 | 4890 | 806.247ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 3(Tie) | true | 2127.84 | 757.889 | 0.461043 | 0.0274274 | 15628 | 2.56235 | 9.49852 | 1.41632 | 0.000665749 | 7.57688e-05 | 2.86443e-05 | 1280 | 804.967ms | 1691 |

----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9619.98 | 197.873 | 0.140072 | 0.767718 | 196.661 | 0.652928 | 1.67685 | 0.271042 | 0.000501002 | 4.52076e-05 | 2.9747e-05 | 2560 | 735.948ms | 1996 |
| Glaze | 2(Loss) | true | 3644 | 522.375 | 0.348819 | 1.55518 | 16235.8 | 1.5343 | 3.73547 | 0.584168 | 0.000502231 | 4.74364e-05 | 2.21301e-05 | 4890 | 769.428ms | 1996 |

----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11992.7 | 158.725 | 0.154436 | 0.14548 | 19.2282 | 0.543025 | 1.43637 | 0.21493 | 0.000501002 | 1.72219e-05 | 4.69689e-06 | 320 | 733.189ms | 1996 |
| Glaze | 2(Loss) | true | 3981.94 | 478.042 | 0.609902 | 0.0499837 | 21761.7 | 1.41691 | 3.25251 | 0.479459 | 0.000503546 | 2.19188e-05 | 4.50119e-06 | 2560 | 762.993ms | 1996 |

----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2632.3 | 781.837 | 0.140452 | 0.132877 | 96.4669 | 2.068 | 6.93188 | 1.31325 | 0.000463392 | 9.26784e-05 | 6.37164e-05 | 80 | 801.428ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2152.73 | 956.011 | 0.33016 | 0.0581099 | 25504.3 | 2.49892 | 8.42678 | 1.3355 | 0.000467555 | 8.86961e-05 | 2.8962e-05 | 2560 | 816.992ms | 2158 |
| Glaze | 3(Loss) | true | 2074.55 | 992.034 | 0.123181 | 0.13755 | 7302.08 | 2.57385 | 9.57646 | 1.84847 | 0.000467088 | 7.41048e-05 | 3.75262e-05 | 4890 | 819.3ms | 2158 |
| Jsonifier (two-stage) | 4(Loss) | true | 2007.44 | 1025.2 | 0.269043 | 0.039032 | 228.234 | 2.67492 | 9.64921 | 1.5088 | 0.000463392 | 4.63392e-05 | 1.54464e-05 | 30 | 823.467ms | 2158 |

----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3315.06 | 620.812 | 0.193776 | 0.0221533 | 115.775 | 1.67661 | 5.73633 | 1.01251 | 0.000463392 | 2.31696e-05 | 0 | 80 | 793.649ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 2688.24 | 765.567 | 0.138872 | 0.111357 | 1446.79 | 2.04697 | 7.22799 | 1.03475 | 0.000475701 | 6.44405e-05 | 1.4843e-05 | 1280 | 805.768ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 2463.62 | 835.367 | 0.240479 | 0.276088 | 121.068 | 2.24169 | 8.45227 | 1.20806 | 0.000478838 | 9.26784e-05 | 0 | 30 | 814.451ms | 2158 |
| Glaze | 4(Loss) | true | 2407.92 | 854.691 | 0.185967 | 0.683999 | 12353.8 | 2.25711 | 8.57692 | 1.59407 | 0.000465477 | 7.10724e-05 | 3.29776e-05 | 4890 | 814.517ms | 2158 |

----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10441.4 | 261.769 | 0.231018 | 0.53434 | 117.025 | 0.570427 | 1.56246 | 0.257502 | 0.000348918 | 2.0717e-05 | 3.27111e-06 | 320 | 745.674ms | 2866 |
| Glaze | 2(Loss) | true | 3528.55 | 774.604 | 0.346421 | 0.295295 | 35210.8 | 1.53526 | 4.18039 | 0.724006 | 0.000353485 | 3.12528e-05 | 1.51983e-05 | 4890 | 798.806ms | 2866 |

----
### Github Events Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11884.5 | 229.982 | 0.292489 | 0.207634 | 1158.37 | 0.511854 | 1.44941 | 0.230286 | 0.000349327 | 3.35289e-05 | 2.12622e-05 | 2560 | 742.642ms | 2866 |
| Glaze | 2(Loss) | true | 4429.07 | 617.112 | 0.310594 | 0.0426716 | 17964.8 | 1.2412 | 3.57223 | 0.58409 | 0.000351844 | 2.43315e-05 | 1.24155e-05 | 4890 | 780.471ms | 2866 |

----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7143.33 | 225.758 | 0.0481356 | 0.126817 | 7.55784 | 0.86273 | 2.74867 | 0.506801 | 0.00059229 | 2.31002e-05 | 9.24009e-07 | 640 | 737.28ms | 1691 |
| Jsonifier (two-stage) | 2(Loss) | true | 4985.82 | 323.45 | 0.166082 | 0.201363 | 23.0861 | 1.1864 | 4.38439 | 0.556475 | 0.000598758 | 2.21762e-05 | 0 | 80 | 749.875ms | 1691 |
| simdjson (ondemand) | 3(Loss) | true | 4720.13 | 341.656 | 0.192447 | 0.335891 | 69.1704 | 1.23929 | 4.62389 | 0.632762 | 0.000809432 | 2.95683e-05 | 0 | 160 | 750.738ms | 1691 |
| Glaze | 4(Loss) | true | 3988.73 | 404.305 | 0.124949 | 0.190891 | 163.33 | 1.41814 | 5.11709 | 0.901242 | 0.000593214 | 1.47842e-05 | 2.77203e-06 | 640 | 759.62ms | 1691 |

----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7577.41 | 212.825 | 0.131279 | 0.326053 | 3.12244 | 0.814119 | 2.57658 | 0.464222 | 0.000591366 | 0 | 0 | 40 | 736.37ms | 1691 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 5230.35 | 308.328 | 1.01938 | 0.0456297 | 3161.15 | 1.14674 | 4.21171 | 0.513899 | 0.00118828 | 1.10881e-05 | 0 | 320 | 749.187ms | 1691 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 5182.29 | 311.188 | 0.186474 | 0.0481792 | 53.8766 | 1.13037 | 4.27972 | 0.55411 | 0.00099793 | 7.39208e-06 | 0 | 160 | 749.634ms | 1691 |
| Glaze | 4(Loss) | true | 4367.49 | 369.242 | 0.0863447 | 0.114546 | 65.0539 | 1.31561 | 4.77351 | 0.823773 | 0.000591366 | 1.10881e-05 | 1.84802e-06 | 640 | 754.088ms | 1691 |

----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 6930.74 | 296.942 | 0.0429205 | 0.202176 | 10.3957 | 0.847932 | 2.83318 | 0.519462 | 0.000463392 | 1.52051e-05 | 7.2405e-07 | 640 | 747.407ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 5619.19 | 366.25 | 0.37518 | 0.223479 | 75.5256 | 1.03972 | 3.8721 | 0.508804 | 0.000741427 | 2.31696e-05 | 0 | 40 | 751.876ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 5406.4 | 380.666 | 0.104984 | 0.131995 | 51.1073 | 1.05869 | 4.05885 | 0.474977 | 0.000463392 | 1.30329e-05 | 1.4481e-06 | 320 | 756.104ms | 2158 |
| Glaze | 4(Loss) | true | 4143.51 | 496.688 | 0.130302 | 0.168333 | 33.5087 | 1.34818 | 5.03939 | 0.914272 | 0.000463392 | 1.15848e-05 | 0 | 80 | 768.794ms | 2158 |

----
### Github Events Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7459.55 | 275.892 | 0.347114 | 0.0177542 | 4484.67 | 0.799334 | 2.69787 | 0.486099 | 0.000464055 | 1.84788e-05 | 6.63342e-06 | 4890 | 745.111ms | 2158 |
| simdjson (ondemand) | 2(Loss) | true | 6126.97 | 335.897 | 0.113891 | 0.128553 | 93.6638 | 0.945717 | 3.60241 | 0.447173 | 0.000762425 | 2.17215e-05 | 7.2405e-06 | 640 | 749.58ms | 2158 |
| Jsonifier (two-stage) | 3(Loss) | true | 5704.47 | 360.775 | 0.195112 | 0.224558 | 19.8199 | 1.00794 | 3.92354 | 0.441613 | 0.000463392 | 0 | 0 | 40 | 751.88ms | 2158 |
| Glaze | 4(Loss) | true | 4452.68 | 462.2 | 0.109342 | 0.428167 | 40.8654 | 1.26251 | 4.76923 | 0.853568 | 0.000463392 | 0 | 0 | 160 | 763.267ms | 2158 |

----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2573.96 | 1626.53 | 0.244286 | 0.137495 | 473.637 | 2.05578 | 9.24374 | 1.73713 | 0.00214123 | 6.07441e-05 | 1.5186e-05 | 30 | 876.969ms | 4390 |
| Glaze | 2(Loss) | true | 1757.22 | 2382.53 | 0.084157 | 0.0126229 | 10291.9 | 2.97883 | 13.8396 | 2.65103 | 0.000714604 | 3.18551e-05 | 1.50377e-05 | 2560 | 954.628ms | 4390 |
| Jsonifier (two-stage) | 3(Loss) | true | 1639.92 | 2552.95 | 0.0472244 | 0.205344 | 465.123 | 3.19482 | 15.5474 | 2.50615 | 0.0030887 | 1.8508e-05 | 4.27107e-06 | 320 | 979.004ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1333.66 | 3139.2 | 0.0497508 | 0.0984822 | 11927.4 | 3.88953 | 17.12 | 2.83668 | 0.00136828 | 5.19865e-05 | 2.11952e-05 | 4890 | 1042.6ms | 4390 |

----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3046 | 1374.47 | 0.0734985 | 0.459535 | 2612.55 | 1.74996 | 8.16219 | 1.48428 | 0.00187438 | 2.66942e-05 | 1.05887e-05 | 2560 | 878.934ms | 4390 |
| Glaze | 2(Loss) | true | 2042.34 | 2049.92 | 0.057638 | 0.0343759 | 6826.51 | 2.57846 | 12.3036 | 2.31093 | 0.000794704 | 2.40368e-05 | 9.27e-06 | 4890 | 944.397ms | 4390 |
| Jsonifier (two-stage) | 3(Loss) | true | 1776.64 | 2356.49 | 0.0433882 | 0.0550644 | 5111.91 | 2.9154 | 14.4661 | 2.2533 | 0.00309679 | 3.02323e-05 | 1.53724e-05 | 4890 | 981.723ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 1448.14 | 2891.04 | 0.0664252 | 0.0173789 | 4720.45 | 3.60369 | 15.9556 | 2.56902 | 0.00271907 | 2.47366e-05 | 3.91515e-06 | 1280 | 1038.41ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11171.5 | 374.761 | 0.0614468 | 0.00708735 | 33.9381 | 0.510052 | 2.34487 | 0.32369 | 0.000228146 | 1.74402e-05 | 1.06777e-06 | 640 | 758.736ms | 4390 |
| Glaze | 2(Loss) | true | 3719.16 | 1125.69 | 0.432849 | 0.157986 | 3798.69 | 1.43786 | 5.79317 | 0.86287 | 0.000566629 | 3.84396e-05 | 1.99317e-05 | 160 | 828.681ms | 4390 |

----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11897.6 | 351.887 | 0.159864 | 0.244507 | 25.3163 | 0.485396 | 2.27107 | 0.305923 | 0.00022779 | 5.12528e-05 | 1.70843e-05 | 80 | 755.68ms | 4390 |
| Glaze | 2(Loss) | true | 4197.2 | 997.481 | 0.373617 | 0.44911 | 8888.78 | 1.27694 | 5.39112 | 0.770615 | 0.000666999 | 6.76253e-06 | 2.49146e-06 | 640 | 817.551ms | 4390 |

----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3942.77 | 2268.34 | 0.0941297 | 0.184129 | 11671.1 | 1.33079 | 6.1158 | 1.11495 | 0.00100193 | 1.17462e-05 | 4.08203e-06 | 2560 | 942.378ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 2857.6 | 3129.74 | 0.0784857 | 0.284251 | 15446.8 | 1.81747 | 8.76466 | 1.33867 | 0.00210503 | 3.47805e-05 | 1.58699e-05 | 2560 | 1033.89ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2645.68 | 3380.43 | 0.0703246 | 0.0612988 | 14467.7 | 1.9612 | 8.66421 | 1.36362 | 0.00062655 | 3.15732e-05 | 1.17462e-05 | 2560 | 1064.81ms | 9378 |
| Glaze | 4(Loss) | true | 2419.76 | 3696.05 | 0.0325501 | 0.266925 | 7077.64 | 2.15068 | 9.71103 | 1.90478 | 0.00295383 | 3.58713e-05 | 1.60494e-05 | 4890 | 1096.64ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4434.17 | 2016.96 | 0.0463631 | 0.14204 | 4276.12 | 1.18511 | 5.60791 | 0.996588 | 0.000825345 | 1.54824e-05 | 7.30509e-06 | 4890 | 942.128ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 3069.57 | 2913.62 | 0.108743 | 0.225797 | 6424.66 | 1.68181 | 8.25805 | 1.2203 | 0.00206251 | 2.06601e-05 | 1.04966e-05 | 640 | 1030.97ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 2883.92 | 3101.18 | 0.107644 | 0.00851365 | 54493.2 | 1.80366 | 8.04958 | 1.22436 | 0.00107468 | 3.14228e-05 | 1.10994e-05 | 4890 | 1055.83ms | 9378 |
| Glaze | 4(Loss) | true | 2659.89 | 3362.38 | 0.0587595 | 0.144533 | 9992.82 | 1.95325 | 8.99072 | 1.74558 | 0.00309663 | 1.20378e-05 | 2.29093e-06 | 2560 | 1078.12ms | 9378 |

----
### Google Maps Response Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14565.9 | 754.317 | 0.131828 | 0.174315 | 632.852 | 0.379193 | 1.61956 | 0.267164 | 8.69336e-05 | 1.16635e-05 | 2.30557e-06 | 640 | 790.182ms | 11521 |
| Glaze | 2(Loss) | true | 4551.67 | 2413.9 | 0.232659 | 0.185729 | 5046.59 | 1.15256 | 3.87518 | 0.691433 | 0.00126671 | 1.73596e-05 | 4.88239e-06 | 160 | 963.161ms | 11521 |

----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17245.8 | 637.1 | 0.286605 | 0.323338 | 100.024 | 0.318751 | 1.55082 | 0.250325 | 8.6798e-05 | 8.6798e-06 | 2.89327e-06 | 30 | 784.953ms | 11521 |
| Glaze | 2(Loss) | true | 5591.81 | 1964.89 | 0.0775967 | 0.320179 | 11367.7 | 0.94077 | 3.62295 | 0.633626 | 0.00113315 | 3.01042e-05 | 2.08386e-05 | 4890 | 915.94ms | 11521 |

----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3300.04 | 1268.66 | 0.066215 | 0.600331 | 1806.52 | 1.60985 | 6.16241 | 1.10843 | 0.00278643 | 2.43807e-05 | 8.36418e-06 | 2560 | 841.917ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2635.74 | 1588.41 | 0.0986347 | 0.204385 | 3141.91 | 1.99227 | 9.07244 | 1.35421 | 0.0034375 | 1.04997e-05 | 1.42369e-06 | 1280 | 875.033ms | 4390 |
| Glaze | 3(Loss) | true | 2536.79 | 1650.37 | 0.0798877 | 0.740597 | 8500.21 | 2.07354 | 9.21572 | 1.64784 | 0.0031116 | 3.86172e-05 | 2.17076e-05 | 4890 | 881.059ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 2422.26 | 1728.4 | 0.156228 | 0.129623 | 1166.62 | 2.17913 | 9.82776 | 1.57366 | 0.00174544 | 7.11845e-06 | 0 | 160 | 908.986ms | 4390 |

----
### Google Maps Response Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3391.85 | 1234.32 | 0.155679 | 0.129205 | 1181.59 | 1.56436 | 5.98246 | 1.06014 | 0.00264878 | 5.41002e-05 | 4.19989e-05 | 320 | 841.072ms | 4390 |
| Jsonifier (two-stage) | 2(Loss) | true | 2738.32 | 1528.91 | 0.0890879 | 0.270376 | 4749.41 | 1.9276 | 8.89294 | 1.30592 | 0.00315703 | 3.06093e-05 | 1.58386e-05 | 2560 | 874.535ms | 4390 |
| Glaze | 3(Loss) | true | 2696.11 | 1552.84 | 0.0667706 | 0.563282 | 5256.94 | 1.95316 | 8.87768 | 1.56765 | 0.00275897 | 1.69562e-05 | 1.01551e-05 | 4890 | 887.038ms | 4390 |
| simdjson (ondemand) | 4(Loss) | true | 2529.69 | 1655 | 0.0819332 | 0.480755 | 4707.11 | 2.09345 | 9.54169 | 1.50365 | 0.00136986 | 1.95757e-05 | 4.80495e-06 | 2560 | 886.427ms | 4390 |

----
### Google Maps Response Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5001.11 | 1788.32 | 0.0466765 | 0.211866 | 445.928 | 1.05228 | 4.38558 | 0.741843 | 0.00135773 | 5.49824e-06 | 3.83211e-06 | 640 | 895.344ms | 9378 |
| Jsonifier (two-stage) | 2(Loss) | true | 4682.11 | 1910.16 | 0.0582405 | 0.0206092 | 198.019 | 1.12552 | 5.2862 | 0.71977 | 0.0015775 | 8.66389e-06 | 2.66581e-06 | 160 | 916.305ms | 9378 |
| simdjson (ondemand) | 3(Loss) | true | 4621.34 | 1935.28 | 0.0847018 | 0.0245503 | 214.961 | 1.13951 | 5.22286 | 0.766901 | 0.000749094 | 5.33163e-06 | 0 | 80 | 912.46ms | 9378 |
| Glaze | 4(Loss) | true | 3420.11 | 2614.99 | 0.0852835 | 0.00191202 | 795.773 | 1.53104 | 6.8054 | 1.22873 | 0.00269847 | 5.33163e-06 | 1.33291e-06 | 160 | 977.009ms | 9378 |

----
### Google Maps Response Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5184.97 | 1724.9 | 0.131244 | 0.131581 | 153.748 | 1.03699 | 4.30113 | 0.719237 | 0.00140755 | 2.84353e-05 | 0 | 30 | 899.895ms | 9378 |
| simdjson (ondemand) | 2(Loss) | true | 4793.72 | 1865.68 | 0.0609009 | 0.107419 | 206.558 | 1.10142 | 5.08968 | 0.734272 | 0.000640462 | 1.26626e-05 | 3.33227e-06 | 160 | 908.414ms | 9378 |
| Jsonifier (two-stage) | 3(Loss) | true | 4759.52 | 1879.09 | 0.0649481 | 0.283491 | 1906.5 | 1.10291 | 5.20218 | 0.697164 | 0.00156492 | 1.60782e-05 | 4.66517e-06 | 1280 | 911.698ms | 9378 |
| Glaze | 4(Loss) | true | 3494.21 | 2559.54 | 0.0720374 | 0.07075 | 16624.5 | 1.50119 | 6.67339 | 1.19652 | 0.00273215 | 7.6976e-06 | 2.46411e-06 | 4890 | 999.448ms | 9378 |

----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2553.48 | 1743.78 | 0.0639231 | 0.136572 | 3180.83 | 2.05953 | 8.17177 | 1.55729 | 0.0011451 | 2.33421e-05 | 9.53764e-06 | 2560 | 891.479ms | 4669 |
| Glaze | 2(Loss) | true | 2124.14 | 2096.24 | 0.0706386 | 0.0738129 | 5613.13 | 2.45328 | 10.1332 | 1.79567 | 0.000771712 | 3.04535e-05 | 1.90753e-05 | 2560 | 930.198ms | 4669 |
| Jsonifier (two-stage) | 3(Loss) | true | 2040.76 | 2181.89 | 0.214016 | 0.130217 | 13955.2 | 2.5709 | 11.0454 | 1.87985 | 0.00111774 | 0.000142563 | 9.97269e-05 | 640 | 936.425ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1609.62 | 2766.32 | 0.155839 | 0.0930577 | 5947.08 | 3.24813 | 13.7676 | 1.89248 | 0.00115322 | 4.08278e-05 | 1.00396e-05 | 320 | 1003.21ms | 4669 |

----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2705.42 | 1645.84 | 0.0634109 | 0.0368216 | 174.271 | 1.9552 | 7.88135 | 1.4819 | 0.00111641 | 1.33862e-05 | 0 | 160 | 886.423ms | 4669 |
| Glaze | 2(Loss) | true | 2375.23 | 1874.64 | 0.0953926 | 0.12869 | 2046.66 | 2.22747 | 9.41187 | 1.63054 | 0.000779744 | 1.7402e-05 | 3.6812e-06 | 640 | 912.962ms | 4669 |
| Jsonifier (two-stage) | 3(Loss) | true | 2147.32 | 2073.61 | 0.245983 | 0.109892 | 8325.57 | 2.44584 | 10.7535 | 1.80446 | 0.00109499 | 1.13782e-05 | 6.69308e-07 | 320 | 934.361ms | 4669 |
| simdjson (ondemand) | 4(Loss) | true | 1767.89 | 2518.65 | 0.0799281 | 0.0590246 | 648.418 | 2.96758 | 13.0465 | 1.72607 | 0.000796477 | 2.40951e-05 | 6.69308e-06 | 160 | 980.74ms | 4669 |

----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12692.6 | 350.812 | 0.310115 | 0.202688 | 94.6859 | 0.455858 | 1.56243 | 0.236882 | 0.000216856 | 6.15764e-05 | 5.35447e-06 | 80 | 756.69ms | 4669 |
| Glaze | 2(Loss) | true | 2312.38 | 1925.59 | 0.147504 | 0.0526074 | 39449.8 | 2.27382 | 3.69223 | 0.511245 | 0.000226092 | 6.05306e-05 | 2.30384e-05 | 4890 | 913.498ms | 4669 |

----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13768.1 | 323.407 | 0.504566 | 0.385166 | 13021 | 0.423863 | 1.44763 | 0.210538 | 0.000215011 | 2.75936e-05 | 1.32274e-05 | 4890 | 751.809ms | 4669 |
| Glaze | 2(Loss) | true | 2602.42 | 1710.99 | 0.333425 | 0.020178 | 83316.4 | 2.02722 | 3.19512 | 0.397088 | 0.000221541 | 1.8406e-05 | 7.86437e-06 | 2560 | 888.698ms | 4669 |

----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3704.16 | 2042.18 | 0.0655048 | 0.0653422 | 8750.68 | 1.41989 | 6.02332 | 1.12405 | 0.000638118 | 2.36674e-05 | 1.05189e-05 | 4890 | 924.195ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3094.34 | 2444.64 | 0.0736506 | 0.126056 | 8298.96 | 1.69298 | 7.35439 | 1.16894 | 0.000636317 | 2.27027e-05 | 4.87543e-06 | 2560 | 982.771ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 2608.78 | 2899.65 | 0.167321 | 0.224236 | 941.567 | 2.00526 | 8.61233 | 1.13742 | 0.000526349 | 1.26072e-05 | 0 | 40 | 1017.93ms | 7932 |
| Glaze | 4(Loss) | true | 2508.72 | 3015.3 | 0.142185 | 0.220474 | 735.241 | 2.0844 | 8.91894 | 1.66452 | 0.00147189 | 5.35804e-05 | 1.26072e-05 | 40 | 1026.11ms | 7932 |

----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3888.69 | 1945.27 | 0.222307 | 0.0325683 | 561.03 | 1.35643 | 5.84997 | 1.07968 | 0.00066818 | 4.62263e-05 | 8.40477e-06 | 30 | 922.511ms | 7932 |
| Jsonifier (two-stage) | 2(Loss) | true | 3195.35 | 2367.36 | 0.0644869 | 0.0655299 | 5966.38 | 1.63702 | 7.18255 | 1.12456 | 0.000795926 | 2.91541e-05 | 7.63324e-06 | 2560 | 961.955ms | 7932 |
| simdjson (ondemand) | 3(Loss) | true | 2835.57 | 2667.73 | 0.0591494 | 0.14946 | 398.386 | 1.84743 | 8.18785 | 1.03946 | 0.000483012 | 1.96987e-05 | 6.30358e-06 | 160 | 998.275ms | 7932 |
| Glaze | 4(Loss) | true | 2672.69 | 2830.31 | 0.15998 | 0.000662468 | 13121.4 | 1.93558 | 8.49395 | 1.56732 | 0.00152527 | 1.63499e-05 | 4.5307e-06 | 640 | 1007.3ms | 7932 |

----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12603.4 | 699.856 | 0.342222 | 0.415195 | 917.809 | 0.434358 | 1.38783 | 0.248243 | 0.00010812 | 1.95967e-05 | 1.68937e-05 | 160 | 789.468ms | 9249 |
| Glaze | 2(Loss) | true | 2715.68 | 3248 | 0.110064 | 0.180654 | 62493 | 1.92454 | 3.88301 | 0.650017 | 0.000414747 | 2.05848e-05 | 5.19594e-06 | 4890 | 1050.82ms | 9249 |

----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 15563.4 | 566.749 | 0.0518235 | 0.116896 | 110.419 | 0.355223 | 1.2996 | 0.226403 | 0.000108289 | 1.54578e-05 | 7.60217e-06 | 1280 | 777.989ms | 9249 |
| Glaze | 2(Loss) | true | 2882.21 | 3060.33 | 0.17559 | 0.138522 | 141203 | 1.81006 | 3.62266 | 0.590226 | 0.000328826 | 1.25145e-05 | 4.02409e-06 | 4890 | 1034.07ms | 9249 |

----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7858.64 | 566.6 | 0.134492 | 0.544146 | 17.4207 | 0.704419 | 2.51167 | 0.537588 | 0.000428357 | 7.13929e-06 | 7.13929e-06 | 30 | 774.571ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 4805.42 | 926.6 | 0.214511 | 0.143688 | 118.524 | 1.12058 | 5.19019 | 0.665881 | 0.000963804 | 7.13929e-06 | 7.13929e-06 | 30 | 808.404ms | 4669 |
| Jsonifier (two-stage) | 3(Loss) | true | 4720.41 | 943.288 | 0.115257 | 0.141993 | 94.5619 | 1.1403 | 4.91497 | 0.514885 | 0.000706789 | 0 | 0 | 80 | 810.222ms | 4669 |
| Glaze | 4(Loss) | true | 3946.77 | 1128.19 | 0.0605055 | 0.377554 | 2278.57 | 1.3563 | 5.6284 | 1.05804 | 0.00142203 | 8.89126e-06 | 3.24115e-06 | 4890 | 827.094ms | 4669 |

----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8394.47 | 530.433 | 0.11458 | 0.51266 | 11.0816 | 0.67402 | 2.42343 | 0.516599 | 0.000428357 | 1.42786e-05 | 0 | 30 | 773.716ms | 4669 |
| simdjson (ondemand) | 2(Loss) | true | 5162.73 | 862.472 | 0.0692796 | 0.131336 | 228.497 | 1.04679 | 4.92161 | 0.604198 | 0.0011318 | 1.50594e-05 | 8.36635e-06 | 640 | 800.958ms | 4669 |
| Jsonifier (two-stage) | 3(Loss) | true | 4816.19 | 924.529 | 0.131554 | 0.205 | 1893.47 | 1.11801 | 4.82544 | 0.493896 | 0.000774892 | 1.60634e-05 | 5.35447e-06 | 1280 | 810.567ms | 4669 |
| Glaze | 4(Loss) | true | 4204.16 | 1059.12 | 0.155017 | 0.125852 | 431.288 | 1.27471 | 5.36114 | 0.997651 | 0.00149925 | 2.67723e-06 | 0 | 160 | 821.247ms | 4669 |

----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9506.33 | 795.737 | 0.137925 | 0.561977 | 1541.83 | 0.569152 | 2.15709 | 0.415532 | 0.000507931 | 1.52665e-05 | 8.07646e-06 | 1280 | 798.307ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 6937.4 | 1090.4 | 0.164796 | 0.00305689 | 96.869 | 0.77118 | 3.56341 | 0.415406 | 0.000806858 | 0 | 0 | 30 | 827.297ms | 7932 |
| Jsonifier (two-stage) | 3(Loss) | true | 6684.46 | 1131.66 | 0.117199 | 0.13397 | 4503.21 | 0.795092 | 3.56896 | 0.33346 | 0.000365066 | 1.37398e-05 | 5.22015e-06 | 2560 | 830.828ms | 7932 |
| Glaze | 4(Loss) | true | 5220.4 | 1449.04 | 0.119292 | 0.215357 | 3824.66 | 1.01623 | 4.66604 | 0.895234 | 0.000604356 | 5.31865e-06 | 1.37891e-06 | 1280 | 862.812ms | 7932 |

----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9780.97 | 773.394 | 0.162017 | 0.202238 | 2009.71 | 0.554516 | 2.10262 | 0.403177 | 0.000511772 | 7.19002e-06 | 2.85631e-06 | 1280 | 799.069ms | 7932 |
| simdjson (ondemand) | 2(Loss) | true | 7515.37 | 1006.54 | 0.0861167 | 0.0756969 | 240.431 | 0.714121 | 3.40532 | 0.379097 | 0.000644147 | 1.02433e-05 | 7.09153e-06 | 320 | 818.763ms | 7932 |
| Jsonifier (two-stage) | 3(Loss) | true | 6907.58 | 1095.11 | 0.0644385 | 0.0868963 | 1274.81 | 0.775597 | 3.51626 | 0.321105 | 0.000378018 | 9.01215e-06 | 3.74275e-06 | 2560 | 827.271ms | 7932 |
| Glaze | 4(Loss) | true | 5455.2 | 1386.67 | 0.059476 | 0.157729 | 217.659 | 0.974123 | 4.50794 | 0.859682 | 0.000754066 | 5.51563e-06 | 1.18192e-06 | 320 | 854.941ms | 7932 |

----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 980.058 | 4480.06 | 0.0412858 | 0.136246 | 16729.3 | 5.29371 | 22.343 | 4.88293 | 0.00569266 | 0.000166966 | 9.59422e-05 | 4890 | 1172.83ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 836.634 | 5248.07 | 0.12093 | 0.0743682 | 12889 | 6.21048 | 27.3065 | 5.51455 | 0.00475334 | 7.19483e-05 | 3.66529e-05 | 320 | 1251.94ms | 4604 |
| Glaze | 3(Loss) | true | 647.036 | 6785.9 | 0.0369562 | 0.154664 | 30753.7 | 7.94519 | 32.8417 | 6.74501 | 0.00637291 | 0.000112155 | 5.45005e-05 | 4890 | 1405.69ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 597.165 | 7352.61 | 0.0557226 | 0.0656171 | 42972 | 8.61068 | 35.4791 | 6.57276 | 0.00606241 | 0.000189628 | 9.81653e-05 | 2560 | 1461.44ms | 4604 |

----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1226.04 | 3581.21 | 0.0670192 | 0.227234 | 921.674 | 4.25552 | 18.1602 | 3.92965 | 0.0049305 | 4.07255e-05 | 1.62902e-05 | 160 | 1171.27ms | 4604 |
| Jsonifier (two-stage) | 2(Loss) | true | 1000.78 | 4387.29 | 0.0914064 | 0.0966703 | 10292.6 | 5.19901 | 23.3558 | 4.60665 | 0.00381665 | 5.15856e-05 | 1.35752e-05 | 640 | 1253.93ms | 4604 |
| Glaze | 3(Loss) | true | 744.993 | 5893.64 | 0.036084 | 0.102039 | 22115.9 | 6.93727 | 28.5392 | 5.75504 | 0.00696629 | 6.12076e-05 | 2.74945e-05 | 4890 | 1405.49ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 664.239 | 6610.15 | 0.0322105 | 0.329893 | 22168 | 7.78565 | 32.3531 | 5.84688 | 0.00621252 | 7.95965e-05 | 3.78439e-05 | 4890 | 1488.81ms | 4604 |

----
### Marine IK Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2643.29 | 1774.37 | 0.0583495 | 0.0466509 | 5241.68 | 2.0012 | 5.30297 | 0.742579 | 0.00087567 | 0.000101335 | 5.09792e-05 | 4890 | 896.59ms | 4918 |
| Glaze | 2(Loss) | true | 840.108 | 5226.37 | 0.0932504 | 0.0557557 | 30402.7 | 6.17912 | 12.8875 | 1.08276 | 0.00174627 | 0.000276424 | 0.000168671 | 1280 | 1243.99ms | 4604 |

----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2907.57 | 1613.09 | 0.0793904 | 0.0269297 | 8019.76 | 1.81461 | 5.14091 | 0.703132 | 0.000844691 | 9.2353e-05 | 4.13322e-05 | 4890 | 880.182ms | 4918 |
| Glaze | 2(Loss) | true | 860.544 | 5102.26 | 0.133301 | 0.206665 | 118422 | 6.05189 | 12.3981 | 0.970462 | 0.00114328 | 0.000105801 | 5.26037e-05 | 2560 | 1232.34ms | 4604 |

----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 2985.77 | 5827.57 | 0.105289 | 0.070877 | 1129.43 | 1.7703 | 7.94382 | 1.45081 | 0.00130264 | 9.13492e-06 | 0 | 30 | 1324.69ms | 18245 |
| Jsonifier | 2(Loss) | true | 2482.68 | 7008.48 | 0.0440978 | 0.00108684 | 24452.4 | 2.07508 | 8.39573 | 1.88468 | 0.0020927 | 2.07677e-05 | 1.08977e-05 | 2560 | 1427.13ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 2199 | 7912.58 | 0.0417636 | 0.242556 | 27955.8 | 2.35224 | 9.72297 | 1.66772 | 0.00179017 | 3.59045e-05 | 1.49656e-05 | 2560 | 1525.59ms | 18245 |
| Glaze | 4(Loss) | true | 1846.32 | 9424.05 | 0.0304622 | 0.0558618 | 40300 | 2.79683 | 11.6215 | 2.35788 | 0.00401858 | 5.25118e-05 | 2.46699e-05 | 4890 | 1670.18ms | 18245 |

----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 3376.69 | 5152.92 | 0.0485315 | 0.0470462 | 16010.1 | 1.52267 | 6.94722 | 1.22187 | 0.00111105 | 2.27374e-05 | 9.33475e-06 | 2560 | 1323.44ms | 18245 |
| Jsonifier | 2(Loss) | true | 2823.29 | 6162.95 | 0.0364477 | 0.407525 | 24673.3 | 1.82927 | 7.39304 | 1.65459 | 0.00199704 | 2.28317e-05 | 9.44876e-06 | 4890 | 1430.68ms | 18245 |
| simdjson (ondemand) | 3(Loss) | true | 2450.71 | 7099.89 | 0.0709521 | 0.0444747 | 8120.51 | 2.11469 | 9.00674 | 1.50047 | 0.00125942 | 6.16607e-06 | 0 | 320 | 1538.89ms | 18245 |
| Glaze | 4(Loss) | true | 2036.32 | 8544.74 | 0.182934 | 0.00921705 | 19546.9 | 2.54114 | 10.5671 | 2.1154 | 0.00365169 | 1.50726e-05 | 2.05536e-06 | 80 | 1672.8ms | 18245 |

----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8127.51 | 2920.92 | 0.142175 | 0.089521 | 11037.4 | 0.640217 | 1.88414 | 0.350982 | 0.000189812 | 1.16122e-05 | 4.01719e-06 | 640 | 1020.13ms | 24893 |
| Glaze | 2(Loss) | true | 3231.58 | 7253.53 | 0.120205 | 0.124653 | 97309 | 1.5868 | 3.74669 | 0.48574 | 0.000453862 | 2.08193e-05 | 1.20148e-05 | 1280 | 1453.7ms | 24579 |

----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8392.34 | 2828.75 | 0.0710041 | 0.0481292 | 10327.5 | 0.62037 | 1.86006 | 0.345 | 0.000180758 | 2.33342e-05 | 1.12984e-05 | 2560 | 1011.4ms | 24893 |
| Glaze | 2(Loss) | true | 3889.24 | 6026.98 | 0.0877513 | 0.2414 | 71605.4 | 1.32489 | 3.58757 | 0.447577 | 0.000332665 | 1.4653e-05 | 6.59544e-06 | 2560 | 1329.62ms | 24579 |

----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12005.2 | 365.733 | 0.074082 | 0.549853 | 2.2023 | 0.479062 | 1.60665 | 0.235447 | 0.000434405 | 1.44802e-05 | 0 | 30 | 754.168ms | 4604 |
| Glaze | 2(Loss) | true | 7160.63 | 613.175 | 0.175609 | 0.110204 | 185.516 | 0.768705 | 2.93245 | 0.446134 | 0.000217202 | 8.14509e-06 | 5.43006e-06 | 160 | 776.846ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4222.9 | 1039.74 | 0.0895307 | 0.00871688 | 277.296 | 1.25853 | 5.72654 | 0.456777 | 0.000435762 | 1.35752e-05 | 8.14509e-06 | 320 | 819.477ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 4104.42 | 1069.75 | 0.0226187 | 0.167362 | 149.88 | 1.30595 | 6.73827 | 0.936142 | 0.00043449 | 1.23873e-05 | 4.24224e-06 | 2560 | 819.919ms | 4604 |

----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 12621.9 | 347.866 | 0.101081 | 0.160544 | 39.565 | 0.456805 | 1.52194 | 0.215465 | 0.000433726 | 7.46633e-06 | 6.78758e-07 | 320 | 755.527ms | 4604 |
| Glaze | 2(Loss) | true | 7274.2 | 603.602 | 0.21166 | 0.0614003 | 7981.56 | 0.755103 | 2.84731 | 0.42702 | 0.000218091 | 1.18151e-05 | 3.86434e-06 | 4890 | 774.775ms | 4604 |
| Jsonifier (two-stage) | 3(Loss) | true | 4364.3 | 1006.05 | 0.0720072 | 0.0615406 | 335.872 | 1.22258 | 5.6414 | 0.436794 | 0.000434744 | 9.50261e-06 | 2.03627e-06 | 640 | 818.794ms | 4604 |
| simdjson (ondemand) | 4(Loss) | true | 4201.64 | 1045 | 0.110973 | 0.0764965 | 40.3448 | 1.27831 | 6.65291 | 0.916594 | 0.000499566 | 1.44802e-05 | 0 | 30 | 820.282ms | 4604 |

----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 21791.9 | 798.452 | 0.0577296 | 0.18137 | 271.96 | 0.249002 | 1.04171 | 0.119923 | 5.48095e-05 | 7.36503e-06 | 1.96972e-06 | 1280 | 795.655ms | 18245 |
| Glaze | 2(Loss) | true | 12488.5 | 1393.27 | 0.0623953 | 0.0315523 | 3695.58 | 0.424524 | 1.76174 | 0.190518 | 0.000110011 | 5.12228e-06 | 1.72611e-06 | 4890 | 854.272ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 10770.3 | 1615.53 | 0.190828 | 0.434936 | 12165.3 | 0.488394 | 2.3949 | 0.153686 | 0.000117113 | 8.39271e-06 | 2.74048e-06 | 1280 | 879.357ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 10326.9 | 1684.89 | 0.116149 | 0.0195634 | 2451.09 | 0.513684 | 2.60959 | 0.27613 | 0.000186096 | 8.47835e-06 | 8.56399e-07 | 640 | 885.596ms | 18245 |

----
### Marine IK Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 22329.1 | 779.244 | 0.155458 | 0.118042 | 469.596 | 0.244566 | 1.01957 | 0.114881 | 5.48095e-05 | 6.33735e-06 | 5.30967e-06 | 320 | 792.247ms | 18245 |
| Glaze | 2(Loss) | true | 12415.1 | 1401.51 | 0.166875 | 0.151406 | 875.17 | 0.419677 | 1.74015 | 0.185695 | 0.000109619 | 2.26089e-05 | 1.50726e-05 | 160 | 858.079ms | 18245 |
| Jsonifier (two-stage) | 3(Loss) | true | 11055.2 | 1573.9 | 0.112002 | 0.02754 | 124.297 | 0.481115 | 2.37342 | 0.148643 | 0.000165799 | 8.22143e-06 | 1.37024e-06 | 40 | 877.319ms | 18245 |
| simdjson (ondemand) | 4(Loss) | true | 10488.8 | 1658.9 | 0.124127 | 0.087331 | 339.205 | 0.503835 | 2.58805 | 0.271198 | 0.000131543 | 1.7128e-05 | 1.02768e-05 | 80 | 886.835ms | 18245 |

----
### Mesh Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1103.47 | 1053.52 | 0.12244 | 0.245389 | 2129.85 | 4.84059 | 20.9237 | 4.14438 | 0.00379281 | 8.58798e-05 | 3.71719e-05 | 1280 | 823.128ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1021.82 | 1137.7 | 0.125817 | 0.0498329 | 81.959 | 5.23911 | 23.1189 | 4.6292 | 0.0026251 | 0.000164069 | 4.10172e-05 | 40 | 829.191ms | 1219 |
| Glaze | 3(Loss) | true | 829.266 | 1401.88 | 0.178191 | 0.00078021 | 3993.67 | 6.38988 | 26.2412 | 5.26251 | 0.00538095 | 0.000125615 | 5.63987e-05 | 640 | 859.382ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 770.355 | 1509.08 | 0.211209 | 0.117137 | 6501.72 | 6.85983 | 28.7974 | 5.02297 | 0.00442089 | 5.51169e-05 | 1.15361e-05 | 640 | 866.624ms | 1219 |

----
### Mesh Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1303.04 | 892.167 | 0.226103 | 0.115689 | 122.075 | 4.14113 | 18.411 | 3.53486 | 0.0026251 | 5.46896e-05 | 0 | 30 | 814.591ms | 1219 |
| Jsonifier (two-stage) | 2(Loss) | true | 1157.04 | 1004.74 | 0.0588105 | 0.344038 | 1707.37 | 4.65583 | 20.5956 | 4.01969 | 0.00276753 | 0.000100152 | 4.63017e-05 | 4890 | 826.2ms | 1219 |
| Glaze | 3(Loss) | true | 1094.56 | 1062.1 | 0.0903417 | 0.120337 | 589.229 | 4.88741 | 20.2502 | 3.89336 | 0.0045606 | 6.92166e-05 | 4.2299e-05 | 640 | 840.737ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 979.421 | 1186.96 | 0.0833731 | 0.0232618 | 2507.04 | 5.39941 | 22.703 | 3.60377 | 0.00247129 | 8.26753e-05 | 4.26195e-05 | 2560 | 852.019ms | 1219 |

----
### Mesh Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1867.49 | 638.85 | 0.108089 | 0.0625733 | 152.586 | 2.94147 | 10.797 | 1.13829 | 0.000959233 | 4.2466e-05 | 2.498e-06 | 320 | 785.696ms | 1251 |
| Glaze | 2(Loss) | true | 821.006 | 1371.84 | 0.187763 | 0.385062 | 32444.2 | 6.47271 | 12.5445 | 0.983067 | 0.000900419 | 6.30293e-05 | 2.5281e-05 | 4890 | 852.149ms | 1181 |

----
### Mesh Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 1932.46 | 617.372 | 0.110706 | 0.0652543 | 149.482 | 2.85077 | 10.538 | 1.07594 | 0.000969225 | 2.7478e-05 | 2.498e-06 | 320 | 781.882ms | 1251 |
| Glaze | 2(Loss) | true | 834.866 | 1349.07 | 0.20455 | 0.116221 | 37237 | 6.39269 | 11.9985 | 0.858636 | 0.000872194 | 4.86573e-05 | 2.12984e-05 | 4890 | 853.763ms | 1181 |

----
### Mesh Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1689.42 | 1217.62 | 0.0631963 | 0.038511 | 2895.45 | 3.15403 | 13.7024 | 2.63607 | 0.0020539 | 7.10105e-05 | 3.31825e-05 | 4890 | 839.86ms | 2157 |
| Jsonifier | 2(Loss) | true | 1638.6 | 1255.39 | 0.116967 | 0.290593 | 172.494 | 3.25205 | 14.2188 | 2.77098 | 0.00202248 | 1.73853e-05 | 1.15902e-05 | 80 | 842.748ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1323.44 | 1554.34 | 0.11561 | 0.147386 | 258.328 | 3.99837 | 16.7617 | 2.85582 | 0.00232962 | 2.31803e-05 | 0 | 80 | 870.617ms | 2157 |
| Glaze | 4(Loss) | true | 1209.03 | 1701.42 | 0.0508413 | 0.552106 | 3659.02 | 4.34675 | 18.4465 | 3.81363 | 0.00250812 | 0.000141642 | 7.30015e-05 | 4890 | 888.068ms | 2157 |

----
### Mesh Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier (two-stage) | 1(Win) | true | 1950.44 | 1054.67 | 0.135091 | 0.30799 | 81.1994 | 2.76837 | 12.2225 | 2.28048 | 0.00205146 | 5.79509e-05 | 0 | 40 | 832.879ms | 2157 |
| Jsonifier | 2(Loss) | true | 1861.31 | 1105.18 | 0.0891281 | 0.0650771 | 1241.95 | 2.87896 | 12.7367 | 2.41539 | 0.00186783 | 1.15902e-05 | 3.25974e-06 | 1280 | 837.654ms | 2157 |
| simdjson (ondemand) | 3(Loss) | true | 1706.32 | 1205.56 | 0.215617 | 0.129256 | 4324.4 | 3.16872 | 13.3176 | 2.05378 | 0.00139589 | 0.000542565 | 0.000285408 | 640 | 854.69ms | 2157 |
| Glaze | 4(Loss) | true | 1538.94 | 1336.68 | 0.0916469 | 0.112384 | 1920.89 | 3.45629 | 14.9342 | 3.01669 | 0.0030196 | 3.54949e-05 | 3.62193e-06 | 1280 | 866.729ms | 2157 |

----
### Mesh Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3144.52 | 778.22 | 0.179634 | 0.48481 | 1250.73 | 1.70122 | 6.10834 | 0.745518 | 0.000787339 | 6.02835e-05 | 3.59265e-05 | 640 | 800.228ms | 2566 |
| Glaze | 2(Loss) | true | 1467.32 | 1629.41 | 0.150179 | 0.346512 | 29281.1 | 3.60014 | 7.98644 | 0.910253 | 0.000873464 | 7.51271e-05 | 4.05409e-05 | 4890 | 881.094ms | 2507 |

----
### Mesh Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3379.6 | 724.087 | 0.141424 | 0.299049 | 671.132 | 1.61355 | 5.90608 | 0.694856 | 0.000783686 | 1.27874e-05 | 1.82677e-06 | 640 | 796.977ms | 2566 |
| Glaze | 2(Loss) | true | 1616.2 | 1479.31 | 0.356872 | 0.0396986 | 2229.64 | 3.27931 | 7.27922 | 0.750698 | 0.000867571 | 9.97208e-06 | 0 | 80 | 867.373ms | 2507 |

----
### Mesh Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3376.25 | 344.325 | 0.247166 | 0.174558 | 57.9437 | 1.71452 | 6.01723 | 1.08203 | 0.000840853 | 2.05086e-05 | 0 | 80 | 750.16ms | 1219 |
| Glaze | 2(Loss) | true | 2804.77 | 414.482 | 0.377953 | 0.0396183 | 12000.4 | 2.02052 | 6.96062 | 1.26661 | 0.000910431 | 3.67394e-05 | 1.20787e-05 | 4890 | 758.48ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2661.8 | 436.745 | 0.0865342 | 0.0139507 | 91.4139 | 2.12337 | 8.37408 | 1.22559 | 0.000821626 | 1.66632e-05 | 3.84537e-06 | 640 | 762.088ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 2240.26 | 518.925 | 0.113995 | 0.299589 | 27.9943 | 2.48948 | 9.94914 | 1.47334 | 0.00164069 | 0 | 0 | 80 | 770.709ms | 1219 |

----
### Mesh Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3601.53 | 322.788 | 0.242094 | 0.112429 | 48.853 | 1.64187 | 5.83593 | 1.0361 | 0.000820345 | 0 | 0 | 80 | 747.657ms | 1219 |
| Glaze | 2(Loss) | true | 3457.85 | 336.2 | 0.49899 | 0.378185 | 112.574 | 1.69233 | 5.82034 | 1.00082 | 0.00258409 | 0 | 0 | 40 | 751.52ms | 1219 |
| Jsonifier (two-stage) | 3(Loss) | true | 2781.9 | 417.89 | 0.30661 | 0.0812252 | 8027.95 | 2.04203 | 8.19032 | 1.17966 | 0.000823364 | 4.09333e-05 | 2.28153e-05 | 4890 | 758.991ms | 1219 |
| simdjson (ondemand) | 4(Loss) | true | 2593.14 | 448.309 | 0.534401 | 0.132226 | 28067.1 | 2.16809 | 8.79327 | 1.18704 | 0.00119445 | 4.66372e-05 | 2.08022e-05 | 4890 | 761.507ms | 1219 |

----
### Mesh Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4844.74 | 424.6 | 0.365837 | 0.211516 | 72.3862 | 1.17017 | 4.2624 | 0.753361 | 0.000602689 | 0 | 0 | 30 | 760.4ms | 2157 |
| Jsonifier (two-stage) | 2(Loss) | true | 4288.25 | 479.7 | 0.211591 | 0.201922 | 30.9069 | 1.3077 | 5.33797 | 0.70051 | 0.00047906 | 0.000123628 | 4.63607e-05 | 30 | 767.292ms | 2157 |
| Glaze | 3(Loss) | true | 4023.07 | 511.32 | 0.121839 | 0.0137531 | 248.393 | 1.38727 | 5.25823 | 0.959203 | 0.000467953 | 2.46291e-05 | 1.23146e-05 | 640 | 763.272ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 3669.1 | 560.649 | 0.339569 | 0.0996746 | 17723.4 | 1.51286 | 6.10988 | 0.849792 | 0.000568274 | 2.50291e-05 | 1.05236e-05 | 4890 | 771.444ms | 2157 |

----
### Mesh Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Mesh%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Mesh%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5023.08 | 409.524 | 0.231235 | 0.0206359 | 4385.05 | 1.13016 | 4.15809 | 0.727399 | 0.000532626 | 2.64512e-05 | 1.26093e-05 | 4890 | 754.838ms | 2157 |
| Glaze | 2(Loss) | true | 4644.56 | 442.9 | 0.34883 | 0.0376166 | 95.4769 | 1.2149 | 4.61613 | 0.808994 | 0.00132128 | 8.11312e-05 | 8.11312e-05 | 40 | 758.466ms | 2157 |
| Jsonifier (two-stage) | 3(Loss) | true | 4462.54 | 460.966 | 0.0659028 | 0.114438 | 118.129 | 1.25565 | 5.23412 | 0.674548 | 0.000463969 | 1.62987e-05 | 7.96824e-06 | 1280 | 762.844ms | 2157 |
| simdjson (ondemand) | 4(Loss) | true | 4361.56 | 471.637 | 0.164203 | 0.252418 | 47.9809 | 1.28868 | 5.45665 | 0.687993 | 0.000469402 | 0 | 0 | 80 | 762.697ms | 2157 |

----
### Semantic Scholar Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2781.78 | 1182.76 | 0.0870089 | 0.121531 | 5178.8 | 1.91538 | 6.58319 | 1.24145 | 0.000580421 | 5.93936e-05 | 2.92226e-05 | 4890 | 838.029ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 2130.1 | 1544.61 | 0.0647444 | 0.234649 | 4890.47 | 2.48148 | 9.73188 | 1.49536 | 0.0009992 | 5.46516e-05 | 2.60218e-05 | 4890 | 876.281ms | 3450 |
| Glaze | 3(Loss) | true | 2023.04 | 1626.35 | 0.181703 | 0.119757 | 349.31 | 2.61314 | 10.9617 | 2.03536 | 0.00144203 | 4.34783e-05 | 0 | 40 | 880.196ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 1906.57 | 1725.71 | 0.0907726 | 0.190502 | 785.224 | 2.78705 | 9.80377 | 1.56812 | 0.00174004 | 0.000124094 | 7.33696e-05 | 320 | 895.149ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3445.86 | 954.82 | 0.0784314 | 0.163924 | 2742.41 | 1.56242 | 5.86029 | 1.04609 | 0.000529978 | 3.82324e-05 | 1.70712e-05 | 4890 | 829.195ms | 3450 |
| Glaze | 2(Loss) | true | 2424.89 | 1356.84 | 0.146925 | 0.0230368 | 317.935 | 2.1951 | 9.67217 | 1.71217 | 0.00144928 | 4.71014e-05 | 0 | 80 | 867.833ms | 3450 |
| Jsonifier (two-stage) | 3(Loss) | true | 2408.69 | 1365.96 | 0.116701 | 0.0628741 | 813.161 | 2.21594 | 9.0087 | 1.3 | 0.000981884 | 5.07246e-05 | 1.72101e-05 | 320 | 872.417ms | 3450 |
| simdjson (ondemand) | 4(Loss) | true | 2356.93 | 1395.96 | 0.117777 | 0.167614 | 432.495 | 2.25549 | 8.47536 | 1.2371 | 0.00134964 | 5.43478e-05 | 5.43478e-06 | 160 | 876.225ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8722.63 | 377.2 | 0.400194 | 0.148883 | 11142.8 | 0.657606 | 1.59565 | 0.257681 | 0.000439999 | 0.000104206 | 4.9554e-05 | 4890 | 755.086ms | 3450 |
| Glaze | 2(Loss) | true | 4349.03 | 756.531 | 0.94455 | 0.0635723 | 8170.04 | 1.25339 | 3.48817 | 0.543197 | 0.000556159 | 1.81159e-05 | 1.44928e-05 | 160 | 793.308ms | 3450 |

----
### Semantic Scholar Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13467.8 | 244.3 | 0.172299 | 0.244998 | 7.08718 | 0.447645 | 1.35594 | 0.205217 | 0.000289855 | 4.34783e-05 | 0 | 40 | 739.717ms | 3450 |
| Glaze | 2(Loss) | true | 5183.72 | 634.713 | 0.302199 | 0.455185 | 17990.7 | 1.05851 | 2.98116 | 0.427246 | 0.000544441 | 2.66145e-05 | 1.16772e-05 | 4890 | 778.998ms | 3450 |

----
### Semantic Scholar Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3343.52 | 1232.48 | 0.110909 | 0.0195832 | 2391.7 | 1.60269 | 6.26499 | 1.14071 | 0.000447126 | 3.18213e-05 | 1.24754e-05 | 1280 | 839.788ms | 4321 |
| Jsonifier (two-stage) | 2(Loss) | true | 2517.23 | 1637.05 | 0.109413 | 0.112024 | 8213.05 | 2.09646 | 8.66512 | 1.29739 | 0.000645648 | 5.40601e-05 | 2.73013e-05 | 2560 | 883.364ms | 4321 |
| simdjson (ondemand) | 3(Loss) | true | 2326.92 | 1770.94 | 0.0614647 | 0.0410541 | 5793.85 | 2.26588 | 8.0854 | 1.26452 | 0.00120929 | 6.19507e-05 | 2.76862e-05 | 4890 | 899.269ms | 4321 |
| Glaze | 4(Loss) | true | 2095.87 | 1966.17 | 0.135949 | 0.035272 | 4572.67 | 2.51091 | 10.4686 | 1.97223 | 0.00173318 | 3.03749e-05 | 9.40176e-06 | 640 | 914.777ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3813.89 | 1080.48 | 0.0606773 | 0.18298 | 2101.81 | 1.40467 | 5.6878 | 0.984726 | 0.00045216 | 3.19456e-05 | 2.03032e-05 | 4890 | 838.663ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 2860.25 | 1440.72 | 0.0704328 | 0.0646794 | 659.01 | 1.84814 | 7.02476 | 1.00023 | 0.00122548 | 2.27812e-05 | 5.7857e-06 | 640 | 879.938ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 2818.88 | 1461.87 | 0.054474 | 0.134066 | 405.857 | 1.88538 | 8.08771 | 1.1414 | 0.000529391 | 2.42276e-05 | 7.59373e-06 | 640 | 880.621ms | 4321 |
| Glaze | 4(Loss) | true | 2475.6 | 1664.57 | 0.103633 | 0.00560829 | 7618 | 2.14509 | 9.43902 | 1.71419 | 0.00170976 | 4.502e-05 | 2.35044e-05 | 2560 | 898.336ms | 4321 |

----
### Semantic Scholar Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11985.1 | 370.325 | 0.1925 | 0.074204 | 20.3276 | 0.478363 | 1.47164 | 0.237215 | 0.000214869 | 4.29738e-05 | 2.14869e-05 | 40 | 750.852ms | 4654 |
| Glaze | 2(Loss) | true | 3537.33 | 1254.73 | 0.26129 | 0.383837 | 52559.9 | 1.50859 | 3.70241 | 0.593898 | 0.000275111 | 4.82466e-05 | 2.33763e-05 | 4890 | 848.377ms | 4654 |

----
### Semantic Scholar Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13004.8 | 341.29 | 0.0585433 | 0.228441 | 195.214 | 0.446134 | 1.40095 | 0.220241 | 0.000216407 | 3.62948e-05 | 1.46322e-05 | 4890 | 748.9ms | 4654 |
| Glaze | 2(Loss) | true | 4339.77 | 1022.73 | 0.344552 | 0.477999 | 31788.4 | 1.23296 | 3.28212 | 0.503868 | 0.000227039 | 1.42686e-05 | 3.86093e-06 | 2560 | 822.877ms | 4654 |

----
### Semantic Scholar Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8222.02 | 400.167 | 0.212342 | 0.0749126 | 21.6609 | 0.706019 | 2.41362 | 0.494493 | 0.000289855 | 0 | 0 | 30 | 759.191ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 5674.48 | 579.819 | 0.287275 | 0.0283727 | 13567.2 | 0.974985 | 3.84986 | 0.48058 | 0.00029193 | 2.43028e-05 | 1.38111e-05 | 4890 | 776.372ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 5408.29 | 608.358 | 0.297273 | 0.0892769 | 15993.3 | 1.01692 | 4.01101 | 0.478551 | 0.000343499 | 1.41075e-05 | 5.21621e-06 | 4890 | 780.039ms | 3450 |
| Glaze | 4(Loss) | true | 3550.02 | 926.806 | 0.369096 | 0.0492524 | 7489.24 | 1.51878 | 6.089 | 1.01305 | 0.000642663 | 6.34058e-06 | 9.05797e-07 | 640 | 807.893ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8849.62 | 371.788 | 0.166211 | 0.338426 | 30.5492 | 0.661167 | 2.2771 | 0.458261 | 0.000289855 | 6.15942e-05 | 1.44928e-05 | 80 | 757.738ms | 3450 |
| Jsonifier (two-stage) | 2(Loss) | true | 6127.81 | 536.925 | 0.331117 | 0.00155202 | 126.43 | 0.921565 | 3.71246 | 0.444348 | 0.000289855 | 7.24638e-06 | 7.24638e-06 | 40 | 776.758ms | 3450 |
| simdjson (ondemand) | 3(Loss) | true | 5901.25 | 557.539 | 0.29189 | 0.00528835 | 12950.9 | 0.941176 | 3.75101 | 0.42058 | 0.000498207 | 2.28802e-05 | 1.14994e-05 | 4890 | 776.114ms | 3450 |
| Glaze | 4(Loss) | true | 3720.94 | 884.233 | 0.483463 | 0.0602795 | 548.254 | 1.4799 | 5.86841 | 0.963768 | 0.000801932 | 0 | 0 | 30 | 810.006ms | 3450 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7648.89 | 538.748 | 0.346628 | 0.253836 | 17053.3 | 0.727402 | 2.55734 | 0.485085 | 0.000232942 | 1.37248e-05 | 4.02278e-06 | 4890 | 772.123ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 6484.64 | 635.475 | 0.172381 | 0.31176 | 47.9994 | 0.846725 | 3.46031 | 0.394585 | 0.000271928 | 0 | 0 | 40 | 779.346ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 6275.49 | 656.654 | 0.249335 | 0.153276 | 13108.4 | 0.869822 | 3.52118 | 0.39875 | 0.000232469 | 2.03505e-05 | 9.70199e-06 | 4890 | 785.987ms | 4321 |
| Glaze | 4(Loss) | true | 3939.86 | 1045.93 | 0.0681703 | 0.00239016 | 162.685 | 1.35991 | 5.93983 | 1.03402 | 0.000448392 | 7.23212e-06 | 1.44642e-06 | 320 | 822.278ms | 4321 |

----
### Semantic Scholar Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Semantic%20Scholar%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Semantic%20Scholar%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8135.44 | 506.528 | 0.276093 | 0.0252883 | 625.849 | 0.687117 | 2.44596 | 0.456144 | 0.000232151 | 3.03749e-05 | 2.09732e-05 | 320 | 772.194ms | 4321 |
| simdjson (ondemand) | 2(Loss) | true | 6959.97 | 592.075 | 0.231422 | 0.0661078 | 75.0968 | 0.78991 | 3.25272 | 0.348299 | 0.000503356 | 1.73571e-05 | 1.73571e-05 | 40 | 776.007ms | 4321 |
| Jsonifier (two-stage) | 3(Loss) | true | 6541.71 | 629.931 | 0.263201 | 0.39545 | 439.825 | 0.831693 | 3.41148 | 0.369822 | 0.000232874 | 2.60356e-05 | 1.59107e-05 | 160 | 785.125ms | 4321 |
| Glaze | 4(Loss) | true | 4146.54 | 993.799 | 0.0832937 | 0.107121 | 3350.66 | 1.29435 | 5.7323 | 0.98844 | 0.000465222 | 1.2021e-05 | 4.54337e-06 | 4890 | 814.57ms | 4321 |

----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 2964.14 | 929.5 | 0.246238 | 0.591609 | 157.155 | 1.81974 | 5.80755 | 1.06473 | 0.00103842 | 2.3076e-05 | 0 | 30 | 817.105ms | 2889 |
| Glaze | 2(Loss) | true | 2556.26 | 1077.81 | 0.161471 | 0.0127589 | 242.306 | 2.13258 | 8.61613 | 1.48044 | 0.000752856 | 3.02873e-05 | 0 | 80 | 829.203ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 2365.15 | 1164.9 | 0.215854 | 0.0486688 | 189.679 | 2.25886 | 8.40914 | 1.27934 | 0.000588439 | 0.000138456 | 8.07661e-05 | 30 | 838.389ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 2269.03 | 1214.25 | 0.100018 | 0.426975 | 235.987 | 2.30863 | 8.78782 | 1.26134 | 0.000687954 | 9.7352e-05 | 2.81239e-05 | 160 | 841.714ms | 2889 |

----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3391.89 | 812.281 | 0.0756808 | 0.046145 | 120.93 | 1.59994 | 5.26099 | 0.922465 | 0.00103842 | 8.65351e-06 | 0 | 320 | 810.609ms | 2889 |
| Glaze | 2(Loss) | true | 2782.62 | 990.133 | 0.0588499 | 0.149341 | 1660.3 | 1.93963 | 8.05919 | 1.33783 | 0.000682796 | 3.16411e-05 | 1.67761e-05 | 4890 | 821.494ms | 2889 |
| Jsonifier (two-stage) | 3(Loss) | true | 2631.32 | 1047.07 | 0.28899 | 0.516231 | 274.685 | 2.05312 | 7.86189 | 1.13603 | 0.000692281 | 6.92281e-05 | 2.3076e-05 | 30 | 832.91ms | 2889 |
| simdjson (ondemand) | 4(Loss) | true | 2520.75 | 1092.99 | 0.236998 | 0.677164 | 32812.1 | 2.12647 | 8.36007 | 1.15197 | 0.000351945 | 8.89064e-05 | 3.8932e-05 | 4890 | 834.646ms | 2889 |

----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9415.59 | 300.113 | 0.112073 | 0.245139 | 18.1005 | 0.629628 | 1.49106 | 0.227812 | 0.000352261 | 4.2187e-06 | 0 | 160 | 747.96ms | 2963 |
| Glaze | 2(Loss) | true | 4259.18 | 663.446 | 0.311218 | 0.168886 | 20847.2 | 1.28509 | 3.07931 | 0.45157 | 0.000342603 | 4.44473e-05 | 2.12574e-05 | 4890 | 786.447ms | 2963 |

----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11066.7 | 255.338 | 0.10353 | 0.0881964 | 11.181 | 0.539795 | 1.33885 | 0.192373 | 0.000337496 | 0 | 0 | 160 | 745.18ms | 2963 |
| Glaze | 2(Loss) | true | 4273.54 | 661.216 | 0.477539 | 0.199634 | 25523.8 | 1.29433 | 2.72798 | 0.37867 | 0.000339473 | 5.37884e-05 | 2.51803e-05 | 2560 | 781.175ms | 2963 |

----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3598.75 | 1009.12 | 0.182403 | 0 | 271.047 | 1.51785 | 5.07563 | 0.911502 | 0.000262605 | 3.28256e-05 | 9.84769e-06 | 80 | 822.553ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 2871.13 | 1264.86 | 0.0659624 | 0.00135882 | 445.514 | 1.824 | 6.98214 | 0.972689 | 0.000784122 | 5.86758e-05 | 2.50295e-05 | 640 | 848.628ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 2803.24 | 1295.5 | 0.0827723 | 0.14467 | 2943.63 | 1.89746 | 7.13025 | 1.03493 | 0.000266606 | 5.27262e-05 | 2.79018e-05 | 2560 | 849.224ms | 3808 |
| Glaze | 4(Loss) | true | 2773.8 | 1309.25 | 0.2075 | 0.02674 | 295.218 | 1.98756 | 8.19144 | 1.47059 | 0.000321691 | 0 | 0 | 40 | 855.881ms | 3808 |

----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4083.94 | 889.237 | 0.181123 | 0.212712 | 207.525 | 1.3473 | 4.66098 | 0.803571 | 0.000262605 | 2.62605e-05 | 9.84769e-06 | 80 | 817.099ms | 3808 |
| simdjson (ondemand) | 2(Loss) | true | 3179.41 | 1142.22 | 0.0714562 | 0.179201 | 3257.54 | 1.68276 | 6.65756 | 0.889706 | 0.000273077 | 4.87081e-05 | 2.72271e-05 | 4890 | 840.92ms | 3808 |
| Jsonifier (two-stage) | 3(Loss) | true | 3079.92 | 1179.12 | 0.0980422 | 0.0121567 | 3421.23 | 1.74028 | 6.71507 | 0.926208 | 0.00026599 | 6.60616e-05 | 3.43643e-05 | 2560 | 845.955ms | 3808 |
| Glaze | 4(Loss) | true | 2849.23 | 1274.59 | 0.133983 | 0.0637868 | 233.309 | 1.87225 | 7.8041 | 1.36949 | 0.000367647 | 1.96954e-05 | 0 | 80 | 853.341ms | 3808 |

----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10512.2 | 390.1 | 0.0825054 | 0.0427058 | 4.14359 | 0.55561 | 1.41651 | 0.234651 | 0.000232558 | 1.16279e-05 | 0 | 40 | 759.244ms | 4300 |
| Glaze | 2(Loss) | true | 3230.94 | 1269.23 | 0.245858 | 0.256912 | 47616.6 | 1.63685 | 3.73837 | 0.631163 | 0.000238265 | 8.07533e-05 | 4.34204e-05 | 4890 | 849.503ms | 4300 |

----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 11790.3 | 347.812 | 0.0672902 | 0.0611335 | 4.38212 | 0.500913 | 1.29744 | 0.206512 | 0.000232558 | 5.81395e-06 | 0 | 80 | 753.435ms | 4300 |
| Glaze | 2(Loss) | true | 3375.69 | 1214.8 | 0.572075 | 0.277109 | 61819.8 | 1.57434 | 3.20837 | 0.506977 | 0.000234557 | 2.79797e-05 | 1.65334e-05 | 1280 | 842.834ms | 4300 |

----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 7987.94 | 344.916 | 0.148451 | 0.428515 | 83.8957 | 0.725084 | 2.35687 | 0.462444 | 0.000347222 | 1.08169e-05 | 0 | 320 | 753.146ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 6333.87 | 434.989 | 0.128557 | 0.319633 | 200.136 | 0.889478 | 3.5026 | 0.356179 | 0.00044836 | 8.11267e-06 | 1.08169e-06 | 640 | 763.171ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 5905.41 | 466.549 | 0.389734 | 0.0640079 | 8463.9 | 0.95404 | 3.69159 | 0.41883 | 0.000889013 | 2.10929e-05 | 8.65351e-06 | 2560 | 766.199ms | 2889 |
| Glaze | 4(Loss) | true | 3409.78 | 808.018 | 0.211725 | 0.0242143 | 7492.49 | 1.59084 | 6.57079 | 1.21357 | 0.000584247 | 1.39267e-05 | 3.6507e-06 | 2560 | 797.474ms | 2889 |

----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8347.25 | 330.069 | 0.224881 | 0.0359903 | 88.1525 | 0.698334 | 2.28314 | 0.444444 | 0.000346141 | 1.08169e-05 | 6.49013e-06 | 160 | 750.651ms | 2889 |
| Jsonifier (two-stage) | 2(Loss) | true | 6575.77 | 418.988 | 0.413248 | 0.412978 | 239.835 | 0.87301 | 3.42783 | 0.338179 | 0.000411042 | 1.29803e-05 | 4.32676e-06 | 80 | 761.283ms | 2889 |
| simdjson (ondemand) | 3(Loss) | true | 6148.46 | 448.106 | 0.101161 | 0.197664 | 65.7567 | 0.917674 | 3.61613 | 0.401177 | 0.000982174 | 7.57182e-06 | 2.16338e-06 | 320 | 763.305ms | 2889 |
| Glaze | 4(Loss) | true | 3415.19 | 806.737 | 0.160134 | 0.237629 | 133.512 | 1.58814 | 6.49567 | 1.19626 | 0.000597092 | 8.65351e-06 | 0 | 80 | 795.094ms | 2889 |

----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8545.42 | 424.975 | 0.212288 | 0.08229 | 65.1133 | 0.662516 | 2.26129 | 0.415704 | 0.000275735 | 1.96954e-05 | 3.28256e-06 | 80 | 765.109ms | 3808 |
| Jsonifier (two-stage) STATISTICAL TIE | 2(Tie) | true | 7115.09 | 510.407 | 0.280684 | 0.0288997 | 10036.4 | 0.782082 | 3.14653 | 0.289129 | 0.000268029 | 1.65404e-05 | 8.6461e-06 | 4890 | 772.875ms | 3808 |
| simdjson (ondemand) STATISTICAL TIE | 2(Tie) | true | 7106.92 | 510.994 | 0.115385 | 0.116583 | 1699.96 | 0.781252 | 3.11581 | 0.333509 | 0.000563607 | 1.6433e-05 | 6.33689e-06 | 4890 | 771.882ms | 3808 |
| Glaze | 4(Loss) | true | 3832.15 | 947.665 | 0.218686 | 0.301067 | 5497.44 | 1.39709 | 6.24685 | 1.19827 | 0.000297482 | 1.5387e-05 | 4.1032e-06 | 1280 | 811.844ms | 3808 |

----
### Twitter Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 8756.76 | 414.719 | 0.170733 | 0.243224 | 80.216 | 0.649074 | 2.20273 | 0.402048 | 0.000264246 | 8.20641e-06 | 1.64128e-06 | 160 | 765.02ms | 3808 |
| Jsonifier (two-stage) | 2(Loss) | true | 7434.55 | 488.475 | 0.331712 | 0.0717029 | 420.075 | 0.753612 | 3.08981 | 0.275473 | 0.000262605 | 2.95431e-05 | 1.47715e-05 | 160 | 775.863ms | 3808 |
| simdjson (ondemand) | 3(Loss) | true | 7360.85 | 493.366 | 0.314382 | 0.034857 | 11764.2 | 0.761992 | 3.05856 | 0.320116 | 0.000530849 | 2.01921e-05 | 9.34423e-06 | 4890 | 768.055ms | 3808 |
| Glaze | 4(Loss) | true | 3869.93 | 938.413 | 0.155626 | 0.0199766 | 170.625 | 1.39273 | 6.1896 | 1.18514 | 0.000275735 | 3.61082e-05 | 3.28256e-06 | 80 | 810.774ms | 3808 |

----
### Update Center Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3806.44 | 1141.72 | 0.141371 | 0.17016 | 12739.4 | 1.39951 | 5.12113 | 0.997587 | 0.000441219 | 6.94677e-05 | 4.12857e-05 | 4890 | 835.14ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 2771.01 | 1568.34 | 0.0580504 | 0.230925 | 2121.94 | 1.89695 | 7.03928 | 1.13254 | 0.000582552 | 2.85447e-05 | 9.42917e-06 | 2560 | 880.678ms | 4557 |
| Glaze | 3(Loss) | true | 2526.46 | 1720.15 | 0.112266 | 0.0501661 | 596.694 | 2.09007 | 9.24117 | 1.70704 | 0.00130706 | 7.68049e-05 | 1.92012e-05 | 160 | 891.26ms | 4557 |
| Jsonifier (two-stage) | 4(Loss) | true | 2489.07 | 1745.99 | 0.0519264 | 0.394059 | 4019.48 | 2.11677 | 8.56353 | 1.32499 | 0.000623998 | 8.94823e-05 | 4.34846e-05 | 4890 | 900.157ms | 4557 |

----
### Update Center Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5419.24 | 801.938 | 0.230123 | 0.262862 | 16653.7 | 0.999237 | 3.80294 | 0.689489 | 0.000441757 | 3.98497e-05 | 1.59758e-05 | 4890 | 821.376ms | 4557 |
| Glaze | 2(Loss) | true | 3198.69 | 1358.65 | 0.0811633 | 0.262668 | 389.119 | 1.66372 | 7.77617 | 1.3702 | 0.00152444 | 2.53731e-05 | 5.48607e-06 | 320 | 870.648ms | 4557 |
| simdjson (ondemand) | 3(Loss) | true | 3142.36 | 1383 | 0.0651078 | 0.354986 | 3964.79 | 1.70125 | 6.47758 | 0.985517 | 0.000672912 | 3.40158e-05 | 1.36871e-05 | 4890 | 876.579ms | 4557 |
| Jsonifier (two-stage) | 4(Loss) | true | 3054.38 | 1422.84 | 0.0992457 | 0.0990968 | 2552.38 | 1.72939 | 7.24556 | 1.01536 | 0.000654899 | 3.44593e-05 | 1.26865e-05 | 1280 | 881.648ms | 4557 |

----
### Update Center Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 14272.1 | 316.931 | 0.511165 | 0.0138062 | 419.926 | 0.410324 | 1.2237 | 0.196711 | 0.000210837 | 5.53447e-05 | 3.55787e-05 | 160 | 749.05ms | 4743 |
| Glaze | 2(Loss) | true | 4979.87 | 908.312 | 0.171108 | 0.0804915 | 11811.9 | 1.08455 | 3.1556 | 0.517605 | 0.000582497 | 5.40243e-05 | 1.61254e-05 | 4890 | 809.419ms | 4743 |

----
### Update Center Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 17315.9 | 261.221 | 0.0721238 | 0.166713 | 90.8689 | 0.345527 | 1.08223 | 0.162766 | 0.000210837 | 2.86607e-05 | 1.37538e-05 | 2560 | 742.211ms | 4743 |
| Glaze | 2(Loss) | true | 6348.65 | 712.478 | 0.369302 | 0.191197 | 17723.4 | 0.864438 | 2.6536 | 0.401223 | 0.000425463 | 3.82966e-05 | 2.12484e-05 | 2560 | 790.635ms | 4743 |

----
### Update Center Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 3957.44 | 1280.1 | 0.167979 | 0.0572544 | 138.714 | 1.34694 | 5.17733 | 0.973645 | 0.000370231 | 2.51004e-05 | 6.2751e-06 | 30 | 849.23ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 3205.96 | 1580.16 | 0.0978981 | 0.178728 | 6126.16 | 1.65254 | 6.23569 | 0.980798 | 0.000552846 | 5.93438e-05 | 3.0444e-05 | 2560 | 880.433ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 2625.58 | 1929.44 | 0.176989 | 0.185589 | 7463.39 | 1.98787 | 8.13065 | 1.21122 | 0.000521814 | 4.02979e-05 | 1.47073e-05 | 640 | 915.707ms | 5312 |
| Glaze | 4(Loss) | true | 2540.25 | 1994.26 | 0.0549821 | 0.0441556 | 5879.14 | 2.06186 | 8.98475 | 1.67432 | 0.00133825 | 5.57445e-05 | 2.52159e-05 | 4890 | 920.924ms | 5312 |

----
### Update Center Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5404.09 | 937.423 | 0.176344 | 0.166569 | 3497.87 | 1.0006 | 4.04518 | 0.709337 | 0.000378418 | 1.69134e-05 | 1.05892e-05 | 1280 | 828.892ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 3511.71 | 1442.58 | 0.121176 | 0.0963058 | 977.825 | 1.5137 | 5.75383 | 0.854669 | 0.00059535 | 0.000150014 | 8.23607e-05 | 320 | 880.012ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 3284.57 | 1542.34 | 0.13547 | 0.114043 | 2793.99 | 1.63128 | 6.99962 | 0.945595 | 0.000547993 | 1.38248e-05 | 7.64778e-06 | 640 | 893.427ms | 5312 |
| Glaze | 4(Loss) | true | 3087.68 | 1640.69 | 0.075595 | 0.0148782 | 3938.01 | 1.71486 | 7.84432 | 1.40907 | 0.00128387 | 2.50024e-05 | 1.17658e-05 | 2560 | 900.401ms | 5312 |

----
### Update Center Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13039.1 | 428.962 | 0.173711 | 0.298115 | 88.8414 | 0.43553 | 1.26803 | 0.209548 | 0.000170503 | 2.02472e-05 | 5.32822e-06 | 160 | 758.559ms | 5865 |
| Glaze | 2(Loss) | true | 3885.9 | 1439.38 | 0.0966354 | 0.476052 | 9460.92 | 1.36332 | 3.50264 | 0.59983 | 0.000336229 | 5.38706e-05 | 2.05719e-05 | 4890 | 866.875ms | 5865 |

----
### Update Center Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 16558.6 | 337.788 | 0.0633487 | 0.00370041 | 3.66313 | 0.351805 | 1.14731 | 0.182609 | 0.000170503 | 1.06564e-05 | 0 | 80 | 753.977ms | 5865 |
| Glaze | 2(Loss) | true | 5503.61 | 1016.3 | 0.235171 | 0.793943 | 27932.9 | 0.981633 | 3.02506 | 0.488832 | 0.000257707 | 1.90029e-05 | 9.13533e-06 | 4890 | 821.668ms | 5865 |

----
### Update Center Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9934.48 | 437.455 | 0.207716 | 0.0360734 | 4037.54 | 0.568833 | 2.02238 | 0.343647 | 0.00033069 | 1.13985e-05 | 4.89146e-06 | 4890 | 759.021ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 7650.65 | 568.043 | 0.292599 | 0.507199 | 13508.7 | 0.721498 | 2.85429 | 0.334431 | 0.000377271 | 2.11814e-05 | 8.12252e-06 | 4890 | 774.441ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 7420.63 | 585.65 | 0.138868 | 0.0298724 | 52.9139 | 0.746977 | 2.9447 | 0.341014 | 0.000293504 | 2.74303e-06 | 0 | 80 | 776.306ms | 4557 |
| Glaze | 4(Loss) | true | 5638.71 | 770.725 | 0.466776 | 0.128905 | 63288.3 | 0.954318 | 3.82554 | 0.601712 | 0.000467426 | 1.14882e-05 | 4.98121e-06 | 4890 | 794.666ms | 4557 |

----
### Update Center Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10678.1 | 406.992 | 0.232946 | 0.325065 | 4395.34 | 0.53526 | 1.92232 | 0.319728 | 0.000333472 | 9.24441e-06 | 3.36568e-06 | 4890 | 757.725ms | 4557 |
| simdjson (ondemand) | 2(Loss) | true | 8063.63 | 538.95 | 0.265348 | 0.0938445 | 654.455 | 0.685226 | 2.754 | 0.310511 | 0.000382653 | 5.55464e-05 | 4.32028e-05 | 320 | 771.346ms | 4557 |
| Jsonifier (two-stage) | 3(Loss) | true | 7863.74 | 552.65 | 0.170008 | 0.0211149 | 35.3103 | 0.705607 | 2.84463 | 0.317095 | 0.000219443 | 0 | 0 | 40 | 775.94ms | 4557 |
| Glaze | 4(Loss) | true | 6038.51 | 719.697 | 0.159589 | 0.112334 | 422.137 | 0.903188 | 3.72504 | 0.577792 | 0.000429285 | 2.40015e-05 | 1.64582e-05 | 320 | 790.708ms | 4557 |

----
### Update Center Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 9419.12 | 537.833 | 0.144595 | 0.0433651 | 18.1437 | 0.580051 | 2.13385 | 0.364834 | 0.000194528 | 0 | 0 | 30 | 773.307ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 8578.06 | 590.567 | 0.376858 | 0.0676857 | 148.599 | 0.644308 | 2.64552 | 0.296122 | 0.000207078 | 1.25502e-05 | 0 | 30 | 777.997ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 7580.87 | 668.25 | 0.271179 | 0.207594 | 8406.76 | 0.72435 | 2.95463 | 0.314759 | 0.000189283 | 1.30159e-05 | 5.22108e-06 | 2560 | 787.611ms | 5312 |
| Glaze | 4(Loss) | true | 5606.99 | 903.5 | 0.141775 | 0.0184434 | 49.2241 | 0.962789 | 4.15343 | 0.687123 | 0.000188253 | 1.88253e-05 | 0 | 30 | 805.525ms | 5312 |

----
### Update Center Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Update%20Center%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Update%20Center%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 10133.9 | 499.9 | 0.0819198 | 0.0249988 | 26.8327 | 0.550891 | 2.048 | 0.344315 | 0.000196489 | 4.70633e-06 | 0 | 160 | 771.067ms | 5312 |
| simdjson (ondemand) | 2(Loss) | true | 8982.12 | 564 | 0.220199 | 0.22435 | 246.78 | 0.618035 | 2.55949 | 0.275602 | 0.000238846 | 1.88253e-05 | 2.35316e-06 | 160 | 779.208ms | 5312 |
| Jsonifier (two-stage) | 3(Loss) | true | 7834.95 | 646.58 | 0.23411 | 0.0573053 | 1466.44 | 0.692766 | 2.86879 | 0.29424 | 0.000191194 | 7.94192e-06 | 1.76487e-06 | 640 | 784.257ms | 5312 |
| Glaze | 4(Loss) | true | 5755.25 | 880.225 | 0.22654 | 0.00851982 | 159.051 | 0.936851 | 4.06721 | 0.666604 | 0.000188253 | 1.88253e-05 | 4.70633e-06 | 40 | 803.757ms | 5312 |

----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13172.2 | 33804.3 | 0.128249 | 0.0141973 | 150363 | 0.389694 | 1.87006 | 0.0979191 | 0.000137688 | 6.693e-06 | 1.95435e-06 | 80 | 4125.65ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 11228.5 | 39656 | 0.0410823 | 0.00298573 | 679464 | 0.453549 | 2.11189 | 0.0448699 | 0.000104627 | 3.66969e-05 | 2.34062e-05 | 2560 | 4686.9ms | 466906 |
| Glaze | 3(Loss) | true | 2714.87 | 164014 | 0.203063 | 0.0385864 | 8.87385e+06 | 1.88136 | 7.79021 | 1.47699 | 0.00266081 | 0.000108989 | 2.9824e-05 | 80 | 8834.66ms | 466906 |

----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 13071.9 | 34063.7 | 0.0364794 | 0.136618 | 755071 | 0.386141 | 1.86874 | 0.0976107 | 8.79593e-05 | 8.06072e-06 | 7.45542e-06 | 4890 | 4127.54ms | 466906 |
| simdjson (ondemand) | 2(Loss) | true | 11151.2 | 39930.7 | 0.0285442 | 0.0291309 | 332576 | 0.453915 | 2.11063 | 0.0445744 | 9.57475e-05 | 9.99808e-05 | 9.71154e-06 | 2560 | 4711.53ms | 466906 |
| Glaze | 3(Loss) | true | 2695.03 | 165221 | 0.108367 | 0.110881 | 4.10334e+07 | 1.89231 | 7.7889 | 1.47668 | 0.00266501 | 6.94666e-05 | 3.49257e-05 | 1280 | 8854.81ms | 466906 |

----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4490.75 | 148528 | 0.0639134 | 0.171683 | 2.30698e+07 | 1.1281 | 5.01442 | 0.721375 | 0.00246605 | 0.000201215 | 1.92664e-05 | 2560 | 7977.19ms | 699405 |
| Glaze | 2(Loss) | true | 3562.98 | 187204 | 0.0567123 | 0.0057479 | 7.21383e+06 | 1.42499 | 5.22164 | 1.16247 | 0.00231041 | 0.000879507 | 2.91878e-05 | 640 | 9964.1ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2556.44 | 286238 | 0.10825 | 0.119463 | 1.22892e+08 | 1.98336 | 7.55536 | 1.10824 | 0.00216287 | 0.100955 | 0.000163398 | 1280 | 7538.04ms | 767297 |

----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 4453.98 | 149755 | 0.131528 | 0.0292101 | 2.483e+07 | 1.13732 | 5.01355 | 0.721178 | 0.00248593 | 0.00017142 | 2.85421e-05 | 640 | 8041.75ms | 699405 |
| Glaze | 2(Loss) | true | 3562.38 | 187236 | 0.0450375 | 0.26112 | 9.10198e+06 | 1.43024 | 5.22077 | 1.16228 | 0.00234851 | 0.000766445 | 3.67623e-05 | 1280 | 9981.88ms | 699405 |
| simdjson (ondemand) | 3(Loss) | true | 2555.4 | 286354 | 0.0732614 | 0.265738 | 5.63337e+07 | 1.97661 | 7.55537 | 1.10825 | 0.00210612 | 0.101587 | 0.000136016 | 1280 | 7514.15ms | 767297 |

----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/dd404197818beff213a373d7c5c2083a461e451c/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Position | Converged | Throughput (MiB/s) | Latency / Run (ns) | RSE (%) | Mean Convergence (%) | Variance | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Window Samples | Total Run Time | File Size (Bytes) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Jsonifier | 1(Win) | true | 5108.22 | 117900 | 0.0467697 | 0.159549 | 3.89195e+06 | 0.988583 | 4.36597 | 0.321477 | 0.00044628 | 4.64162e-06 | 4.00451e-06 | 1280 | 6387.77ms | 631514 |
| Glaze | 2(Loss) | true | 2635.72 | 228499 | 0.0298584 | 0.0179649 | 5.95814e+06 | 1.92855 | 8.4476 | 1.51664 | 0.00217993 | 1.21001e-05 | 1.02494e-05 | 1280 | 5983.9ms | 631514 |
